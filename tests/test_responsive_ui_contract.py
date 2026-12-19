import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def read(relative_path):
    return (ROOT / relative_path).read_text(encoding="utf-8")


class ResponsiveUiRegressionTests(unittest.TestCase):
    def test_narrow_navigation_can_shrink_and_wrap_inside_container(self):
        style = read("include/web_style.h")
        self.assertIn("@media(max-width:560px){.container > .flexi-navigation{width:100%;min-width:0}", style)
        self.assertIn(".container > .flexi-navigation > a{min-width:0;text-align:center;white-space:normal;overflow-wrap:anywhere;line-height:1.2}", style)
        self.assertIn("grid-template-columns:repeat(3,minmax(0,1fr))", style)

    def test_small_header_uses_two_rows_without_horizontal_overflow(self):
        style = read("include/web_style.h")
        self.assertIn("width:calc(100% - 14px);", style)
        self.assertNotIn("width:min(100% - 14px,1300px)", style)
        self.assertIn("grid-template-columns:minmax(0,1fr) auto;grid-template-rows:auto auto", style)
        self.assertIn(".brand-divider{display:none}", style)
        self.assertIn(".brand-copy{grid-column:1/-1;grid-row:2}", style)
        self.assertIn("white-space:nowrap", style)
        final_mobile_block = style.rsplit("@media(max-width:430px)", 1)[1]
        self.assertNotIn(".brand-mark{grid-template-columns:minmax(0,1fr) 2px auto", final_mobile_block)
        self.assertNotIn(".brand-divider{height:36px", final_mobile_block)

    def test_web_assets_are_embedded_and_pages_disable_http_caching(self):
        common = read("include/web_common.h")
        style = read("include/web_style.h")
        server = read("src/web_interface.cpp")
        self.assertIn('/assets/flexilight.css', common)
        self.assertNotIn("<style>", style)
        self.assertIn('send_P(200, PSTR("text/css"), WEB_STYLE', server)
        self.assertIn('send_P(200, PSTR("application/javascript"), WEB_TRANSLATIONS_JS', server)
        self.assertIn('server.sendHeader("Cache-Control", "no-store")', server)
        self.assertIn('"Cache-Control"', server)
        self.assertIn('"no-store"', server)

    def test_shared_assets_are_external_and_not_inlined_into_page_responses(self):
        common = read("include/web_common.h")
        server = read("src/web_interface.cpp")
        for page in ("include/web_dashboard.h", "include/web_led.h", "include/web_sections.h",
                     "include/web_settings.h", "include/web_cooling.h"):
            content = read(page)
            self.assertIn('/assets/translations.js', content)
            self.assertNotIn('html += WEB_TRANSLATIONS_JS', content)
        self.assertIn('server.on("/assets/flexilight.css", HTTP_GET, handleWebStylesheet)', server)
        self.assertIn('server.on("/assets/translations.js", HTTP_GET, handleWebTranslations)', server)
        self.assertIn('href=\\"/assets/flexilight.css\\"', common)

    def test_all_page_routes_share_the_common_header_navigation_and_assets(self):
        common = read("include/web_common.h")
        server = read("src/web_interface.cpp")
        routes = {
            '"/",': "handleDashboard",
            '"/led",': "handleLedPage",
            '"/wifi",': "handleWifiPage",
            '"/system",': "handleSystemPage",
            '"/diagnostics",': "handleDiagnosticsPage",
            '"/settings",': "handleSettingsPage",
            '"/cooling"': "handleCoolingPage",
            '"/fan"': "handleCoolingPage",
        }
        for route, handler in routes.items():
            self.assertIn(route, server)
            self.assertIn(handler, server)
        for shared in ("webHeroHtml()", "webNavigationHtml(activePage)", "/assets/flexilight.css"):
            self.assertIn(shared, common)
        self.assertIn("sendPage(page);", server)
        for endpoint in ("/api/status", "/api/settings", "/api/cooling/status"):
            self.assertIn(endpoint, server)


if __name__ == "__main__":
    unittest.main()
