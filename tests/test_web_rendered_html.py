import ast
import re
import unittest
from html.parser import HTMLParser
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def source(relative_path):
    return (ROOT / relative_path).read_text(encoding="utf-8")


def _skip_quoted(text, start, quote):
    index = start + 1
    while index < len(text):
        if text[index] == "\\":
            index += 2
        elif text[index] == quote:
            return index + 1
        else:
            index += 1
    raise AssertionError("unterminated C++ quoted string")


def _skip_raw(text, start):
    opening = re.match(r'R"([A-Za-z0-9_]*)\(', text[start:])
    if not opening:
        return None
    terminator = ")" + opening.group(1) + '"'
    end = text.find(terminator, start + opening.end())
    if end < 0:
        raise AssertionError("unterminated C++ raw string")
    return end + len(terminator)


def _function_body(text, name):
    match = re.search(r"\b(?:inline\s+)?String\s+" + re.escape(name) + r"\s*\(", text)
    if not match:
        raise AssertionError(f"missing page builder {name}")
    opening = text.find("{", match.end())
    depth = 1
    index = opening + 1
    while index < len(text) and depth:
        raw_end = _skip_raw(text, index) if text.startswith('R"', index) else None
        if raw_end is not None:
            index = raw_end
            continue
        char = text[index]
        if char in ('"', "'"):
            index = _skip_quoted(text, index, char)
            continue
        if text.startswith("//", index):
            end = text.find("\n", index)
            index = len(text) if end < 0 else end + 1
            continue
        if text.startswith("/*", index):
            end = text.find("*/", index + 2)
            index = len(text) if end < 0 else end + 2
            continue
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
        index += 1
    if depth:
        raise AssertionError(f"unterminated builder {name}")
    return text[opening + 1:index - 1]


def _read_operand(body, start):
    index = start
    while index < len(body) and body[index].isspace():
        index += 1
    raw_end = _skip_raw(body, index) if body.startswith('R"', index) else None
    if raw_end is not None:
        raw = re.match(r'R"([A-Za-z0-9_]*)\(', body[index:])
        terminator = ")" + raw.group(1) + '"'
        content_start = index + raw.end()
        content_end = body.find(terminator, content_start)
        return ("literal", body[content_start:content_end]), raw_end
    if body[index] == '"':
        end = _skip_quoted(body, index, '"')
        return ("literal", ast.literal_eval(body[index:end])), end
    call = re.match(r"([A-Za-z_]\w*)\s*\(", body[index:])
    if call:
        name = call.group(1)
        open_paren = index + call.end() - 1
        depth = 1
        cursor = open_paren + 1
        while cursor < len(body) and depth:
            raw_end = _skip_raw(body, cursor) if body.startswith('R"', cursor) else None
            if raw_end is not None:
                cursor = raw_end
                continue
            if body[cursor] in ('"', "'"):
                cursor = _skip_quoted(body, cursor, body[cursor])
                continue
            if body[cursor] == "(":
                depth += 1
            elif body[cursor] == ")":
                depth -= 1
            cursor += 1
        while cursor < len(body) and body[cursor].isspace():
            cursor += 1
        if cursor < len(body) and body[cursor] == ";":
            cursor += 1
        return ("call", name), cursor
    raise AssertionError("unsupported page-builder append expression")


def _render_builder(text, name, file_cache=None):
    file_cache = file_cache or {}
    key = (text, name)
    body = _function_body(text, name)
    output = []
    index = 0
    while index < len(body):
        raw_end = _skip_raw(body, index) if body.startswith('R"', index) else None
        if raw_end is not None:
            index = raw_end
            continue
        if body.startswith("//", index):
            end = body.find("\n", index)
            index = len(body) if end < 0 else end + 1
            continue
        if body.startswith("/*", index):
            end = body.find("*/", index + 2)
            index = len(body) if end < 0 else end + 2
            continue

        assignment = re.match(r"(?:String\s+html|html)\s*(\+=|=)", body[index:])
        if assignment:
            operator = assignment.group(1)
            operand, end = _read_operand(body, index + assignment.end())
            kind, value = operand
            if kind == "literal":
                output.append(value)
            elif value in ("webDocumentStart", "webInfoPageStart"):
                output.append(
                    '<!doctype html><html><head><meta charset="utf-8">'
                    '<link rel="stylesheet" href="/assets/flexilight.css"></head>'
                    '<body><div class="container"><header></header><nav></nav>'
                )
                if value == "webInfoPageStart":
                    output.append("<main>")
            elif value == "webDocumentEnd":
                output.append("</main><footer></footer></div></body></html>")
            elif value == "webStatusTilesScript":
                sections = file_cache.get("include/web_sections.h")
                if sections is None:
                    sections = source("include/web_sections.h")
                    file_cache["include/web_sections.h"] = sections
                output.append(_render_builder(sections, "webStatusTilesScript", file_cache))
            else:
                raise AssertionError(f"unsupported page-builder call: {value} ({operator})")
            index = end
            continue

        if body[index] in ('"', "'"):
            index = _skip_quoted(body, index, body[index])
        else:
            index += 1
    rendered = "".join(output)
    if name == "webStatusTilesScript" and not rendered:
        raise AssertionError("status script renderer produced an empty response")
    return rendered


class MarkupAudit(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.script_depth = 0
        self.script_opens = 0
        self.script_closes = 0
        self.nested_scripts = []
        self.external_scripts = []
        self.stylesheets = []
        self.visible_javascript = []
        self.html_opens = 0
        self.html_closes = 0
        self.head_opens = 0
        self.head_closes = 0
        self.body_opens = 0
        self.body_closes = 0

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if tag == "script":
            if self.script_depth:
                self.nested_scripts.append(attrs)
            self.script_depth += 1
            self.script_opens += 1
            if attrs.get("src"):
                self.external_scripts.append(attrs["src"])
        elif tag == "link" and attrs.get("rel") == "stylesheet":
            self.stylesheets.append(attrs.get("href", ""))
        elif tag == "html": self.html_opens += 1
        elif tag == "head": self.head_opens += 1
        elif tag == "body": self.body_opens += 1

    def handle_endtag(self, tag):
        if tag == "script":
            self.script_closes += 1
            self.script_depth = max(0, self.script_depth - 1)
        elif tag == "html": self.html_closes += 1
        elif tag == "head": self.head_closes += 1
        elif tag == "body": self.body_closes += 1

    def handle_data(self, data):
        if self.script_depth:
            return
        if re.search(r"\b(?:async\s+function|function|const|let|var)\b|document\.getElementById|window\.addEventListener|fetch\(", data):
            self.visible_javascript.append(data[:120])


class RenderedWebResponseTests(unittest.TestCase):
    def test_all_seven_page_builder_responses_have_valid_script_and_document_structure(self):
        routes = {
            "/": ("include/web_dashboard.h", "buildDashboardPage"),
            "/led": ("include/web_led.h", "buildLedPage"),
            "/wifi": ("include/web_sections.h", "buildWifiPage"),
            "/system": ("include/web_sections.h", "buildSystemPage"),
            "/diagnostics": ("include/web_sections.h", "buildDiagnosticsPage"),
            "/settings": ("include/web_settings.h", "buildSettingsPage"),
            "/cooling": ("include/web_cooling.h", "buildCoolingPage"),
        }
        for route, (file, builder) in routes.items():
            with self.subTest(route=route):
                html = _render_builder(source(file), builder, {})
                audit = MarkupAudit()
                audit.feed(html)
                audit.close()
                self.assertEqual(audit.html_opens, 1, route)
                self.assertEqual(audit.html_closes, 1, route)
                self.assertEqual(audit.head_opens, 1, route)
                self.assertEqual(audit.head_closes, 1, route)
                self.assertEqual(audit.body_opens, 1, route)
                self.assertEqual(audit.body_closes, 1, route)
                self.assertGreater(audit.script_opens, 0, route)
                self.assertEqual(audit.script_opens, audit.script_closes, route)
                self.assertEqual(audit.nested_scripts, [], route)
                self.assertEqual(audit.visible_javascript, [], route)
                self.assertEqual(audit.external_scripts.count("/assets/translations.js"), 1, route)
                self.assertEqual(audit.stylesheets, ["/assets/flexilight.css"], route)
                translation_script = html.index('<script src="/assets/translations.js">')
                first_inline_script = html.find("<script>", translation_script)
                self.assertGreater(first_inline_script, translation_script, route)

    def test_asset_routes_have_the_expected_content_types_and_no_store_policy(self):
        server = source("src/web_interface.cpp")
        self.assertIn('server.send_P(200, PSTR("text/css"), WEB_STYLE', server)
        self.assertIn('server.send_P(200, PSTR("application/javascript"), WEB_TRANSLATIONS_JS', server)
        self.assertIn('server.on("/assets/flexilight.css", HTTP_GET, handleWebStylesheet)', server)
        self.assertIn('server.on("/assets/translations.js", HTTP_GET, handleWebTranslations)', server)
        self.assertIn('server.sendHeader("Cache-Control", "no-store")', server)


if __name__ == "__main__":
    unittest.main()
