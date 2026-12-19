/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_common.h
 *  Description: Shared web interface helpers
 *
 *  Copyright (c) 2026 fellpower
 *
 *  Licensed under the MIT License.
 *  See LICENSE file in the project root for full license information.
 *
 *  Project:
 *  https://github.com/fellpower/FlexiLight
 *
 * ================================================================
 */

#pragma once

#include <Arduino.h>

#include "app_settings.h"
#include "config.h"
#include "web_style.h"

inline const char *webLanguageCode(
    WebLanguage language)
{
    return language == WebLanguage::German
               ? "de"
               : "en";
}

inline String webHeroHtml()
{
    return R"rawliteral(

<header class="hero">
  <div class="brand-mark">
    <div class="logo-flexilight">FLEXILIGHT</div>
    <div class="brand-divider" aria-hidden="true"></div>
    <div class="brand-copy">
      <div class="product-description" data-i18n="productDescription">RGB MACHINE STATUS LIGHTING FOR grblHAL</div>
      <div class="brand-slogan" data-i18n="slogan">See what’s running.</div>
    </div>
    <div class="brand-led-art" aria-hidden="true"><i></i><i></i><i></i><i></i><i></i><i></i></div>
  </div>
</header>

)rawliteral";
}

inline String webNavigationHtml(const char *activePage)
{
    String html = "<nav class=\"flexi-navigation\" aria-label=\"";
    html += "Navigation\" data-i18n-aria=\"navigation\"><a href=\"/\"";
    if (strcmp(activePage, "dashboard") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"dashboard\">Dashboard</a><a href=\"/led\"";
    if (strcmp(activePage, "led") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"led\">LED</a><a href=\"/wifi\"";
    if (strcmp(activePage, "wifi") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"wifi\">WLAN</a><a href=\"/system\"";
    if (strcmp(activePage, "system") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"system\">System</a><a href=\"/diagnostics\"";
    if (strcmp(activePage, "diagnostics") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"diagnostics\">Diagnose</a><a href=\"/settings\"";
    if (strcmp(activePage, "settings") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"settings\">Einstellungen</a><a href=\"/cooling\"";
    if (strcmp(activePage, "cooling") == 0) html += " class=\"is-active\" aria-current=\"page\"";
    html += " data-i18n=\"fans\">Fans</a></nav>";
    return html;
}

inline String webFooterHtml()
{
    String html;

    html.reserve(
        700);

    html +=
        "<footer class=\"footer\"><div class=\"footer-meta\">&copy; ";

    html +=
        PROJECT_COPYRIGHT_YEAR;

    html +=
        " ";

    html +=
        PROJECT_AUTHOR;

    html +=
        " &nbsp;&middot;&nbsp; <a href=\"";

    html +=
        PROJECT_URL;

    html +=
        "\" target=\"_blank\" "
        "rel=\"noopener noreferrer\">"
        "GitHub</a>";

    html +=
        " &nbsp;&middot;&nbsp; <a href=\"";

    html +=
        DISCORD_URL;

    html +=
        "\" target=\"_blank\" "
        "rel=\"noopener noreferrer\">"
        "Discord</a>";

    html += "</div><div class=\"footer-language\" role=\"group\" "
            "aria-label=\"Language\" data-i18n-aria=\"language\">";

    const bool germanActive = settings.language == WebLanguage::German;
    html += "<button type=\"button\" class=\"language-chip";
    if (germanActive) html += " is-active\" aria-pressed=\"true\"";
    else html += "\" aria-pressed=\"false\"";
    html += " data-language=\"de\" onclick=\"changeLanguage('de')\">DE</button>";

    html += "<button type=\"button\" class=\"language-chip";
    if (!germanActive) html += " is-active\" aria-pressed=\"true\"";
    else html += "\" aria-pressed=\"false\"";
    html += " data-language=\"en\" onclick=\"changeLanguage('en')\">EN</button>";
    html += "</div><span id=\"footerLanguageMessage\" class=\"footer-language-message\" "
            "role=\"status\" aria-live=\"polite\"></span></footer>";

    return html;
}

inline String webDocumentStart(
    const char *title,
    const char *activePage = "")
{
    String html;

    html.reserve(
        2000);

    html +=
        "<!DOCTYPE html>\n";

    html +=
        "<html lang=\"";

    html +=
        webLanguageCode(
            settings.language);

    html +=
        "\">\n";

    html +=
        "<head>\n";

    html +=
        "<meta charset=\"UTF-8\">\n";

    html +=
        "<meta "
        "name=\"viewport\" "
        "content=\"width=device-width,"
        "initial-scale=1\">\n";

    const char *titleKey = nullptr;
    if (strcmp(activePage, "dashboard") == 0) titleKey = "pageTitleDashboard";
    else if (strcmp(activePage, "led") == 0) titleKey = "pageTitleLed";
    else if (strcmp(activePage, "wifi") == 0) titleKey = "pageTitleWifi";
    else if (strcmp(activePage, "system") == 0) titleKey = "pageTitleSystem";
    else if (strcmp(activePage, "diagnostics") == 0) titleKey = "pageTitleDiagnostics";
    else if (strcmp(activePage, "settings") == 0) titleKey = "pageTitleSettings";
    else if (strcmp(activePage, "cooling") == 0) titleKey = "pageTitleCooling";

    html += "<title";
    if (titleKey != nullptr)
    {
        html += " data-i18n=\"";
        html += titleKey;
        html += "\">";
    }
    else
    {
        html += ">";
    }
    html += title;
    html += "</title>\n";

    html +=
        "<link rel=\"stylesheet\" href=\"/assets/flexilight.css\">\n";

    html +=
        "\n</head>\n";

    html +=
        "<body>\n";

    html +=
        "<div class=\"container\">\n";

    html +=
        webHeroHtml();

    html += webNavigationHtml(activePage);

    return html;
}

inline String webDocumentEnd()
{
    String html;

    html.reserve(
        500);

    html +=
        webFooterHtml();

    html +=
        "\n</div>\n";

    html +=
        "</body>\n";

    html +=
        "</html>\n";

    return html;
}
