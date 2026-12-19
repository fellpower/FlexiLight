/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_settings.h
 *  Description: Settings page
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

#include "web_common.h"
#include "web_strings.h"


inline String buildSettingsPage()
{
    String html;

    // Settings contains the complete translation table and script in addition
    // to the shared stylesheet. Reserve the full response up front so String
    // growth cannot fragment/rearrange this unusually large page response.
    html.reserve(
        90000);


    html +=
        webDocumentStart(
            "FlexiLight - Settings", "settings");

    html += "<style>.moved-to-section{display:none!important}</style>";


    html += R"rawliteral(

<div class="card">

    <div class="card-title">

        <span class="card-icon">
            ⚙
        </span>

        <span data-i18n="systemSettings">
            System Settings
        </span>

    </div>


    <div class="system-grid">

        <label
            for="language"
            data-i18n="language"
        >
            Language
        </label>


        <select id="language">

            <option
                value="en"
                data-i18n="english"
            >
                English
            </option>

            <option
                value="de"
                data-i18n="german"
            >
                German
            </option>

        </select>

    </div>

</div>

    <div class="inline-actions">
        <button id="saveLanguageButton" class="primary" type="button" data-i18n="saveLanguage">Save language</button>
    </div>
    <div id="languageMessage" class="message" role="status"></div>


<div class="card">
    <div class="card-title">
        <span class="card-icon">⌁</span>
        <span data-i18n="hardwareCommunication">Hardware &amp; Communication</span>
    </div>
    <div class="global-grid">
        <label for="ledDataPin" data-i18n="ledDataPin">LED data pin</label>
        <select id="ledDataPin">
            <option value="1">D0 / GPIO 1</option><option value="2">D1 / GPIO 2</option>
            <option value="3">D2 / GPIO 3</option><option value="4">D3 / GPIO 4</option><option value="5">D4 / GPIO 5</option>
            <option value="6">D5 / GPIO 6</option>
            <option value="43">D6 / GPIO 43</option><option value="44">D7 / GPIO 44</option>
            <option value="7">D8 / GPIO 7</option><option value="8">D9 / GPIO 8</option>
            <option value="9">D10 / GPIO 9</option>
        </select>
        <label for="grblRxPin" data-i18n="grblRxPin">grblHAL UART RX pin</label>
        <select id="grblRxPin">
            <option value="1">D0 / GPIO 1</option><option value="2">D1 / GPIO 2</option>
            <option value="3">D2 / GPIO 3</option><option value="4">D3 / GPIO 4</option><option value="5">D4 / GPIO 5</option>
            <option value="6">D5 / GPIO 6</option>
            <option value="43">D6 / GPIO 43</option><option value="44">D7 / GPIO 44</option>
            <option value="7">D8 / GPIO 7</option><option value="8">D9 / GPIO 8</option>
            <option value="9">D10 / GPIO 9</option>
        </select>
        <label for="fanPwmPin" data-i18n="fanPwmPin">Fan PWM pin</label>
        <select id="fanPwmPin">
            <option value="1">D0 / GPIO 1</option><option value="2">D1 / GPIO 2</option>
            <option value="3">D2 / GPIO 3</option><option value="4">D3 / GPIO 4</option><option value="5">D4 / GPIO 5</option>
            <option value="6">D5 / GPIO 6</option>
            <option value="43">D6 / GPIO 43</option><option value="44">D7 / GPIO 44</option>
            <option value="7">D8 / GPIO 7</option><option value="8">D9 / GPIO 8</option>
            <option value="9">D10 / GPIO 9</option>
        </select>
        <label for="ds18b20Pin" data-i18n="ds18b20Pin">DS18B20 data pin</label>
        <select id="ds18b20Pin">
            <option value="1">D0 / GPIO 1</option><option value="2">D1 / GPIO 2</option>
            <option value="3">D2 / GPIO 3</option><option value="4">D3 / GPIO 4</option>
            <option value="5">D4 / GPIO 5</option><option value="6">D5 / GPIO 6</option>
            <option value="43">D6 / GPIO 43</option><option value="44">D7 / GPIO 44</option>
            <option value="7">D8 / GPIO 7</option><option value="8">D9 / GPIO 8</option>
            <option value="9">D10 / GPIO 9</option>
        </select>
        <label for="grblBaud" data-i18n="baudRate">Baud rate</label>
        <select id="grblBaud">
            <option value="9600">9600</option><option value="19200">19200</option>
            <option value="38400">38400</option><option value="57600">57600</option>
            <option value="115200">115200</option><option value="230400">230400</option>
        </select>
        <div class="state-description" data-i18n="hardwareRestartHint">Pin and baud rate changes take effect after a restart. Both pins must be different.</div>
        <div></div>
    </div>
    <div class="actions" style="margin-top:16px">
        <button id="hardwareSaveButton" class="primary" type="button" data-i18n="saveSettings">Save settings</button>
    </div>
    <div id="hardwareMessage" class="message" role="status"></div>
</div>

<div class="card">

    <div class="card-title">

        <span class="card-icon">
            🔐
        </span>

        <span data-i18n="webSecurity">
            Web Interface Security
        </span>

    </div>


    <div
        class="state-description"
        data-i18n="webSecurityDescription"
        style="margin-bottom:18px"
    >
        Protect the web interface with a username and password.
    </div>


    <div class="row">

        <div
            class="label"
            data-i18n="protectionStatus"
        >
            Protection status
        </div>

        <div
            class="value"
            id="authStatus"
        >
            -
        </div>

    </div>


    <div
        class="system-grid"
        style="margin-top:18px"
    >

        <label
            for="authUsername"
            data-i18n="username"
        >
            Username
        </label>

        <input
            id="authUsername"
            type="text"
            maxlength="32"
            autocomplete="username"
        >


        <label
            for="authPassword"
            data-i18n="newPassword"
        >
            New password
        </label>

        <input
            id="authPassword"
            type="password"
            maxlength="64"
            autocomplete="new-password"
        >


        <label
            for="authPasswordConfirm"
            data-i18n="confirmPassword"
        >
            Confirm password
        </label>

        <input
            id="authPasswordConfirm"
            type="password"
            maxlength="64"
            autocomplete="new-password"
        >

    </div>


    <div
        class="state-description"
        data-i18n="passwordHint"
        style="margin-top:12px"
    >
        Leave the password fields empty to keep the current password.
    </div>


    <div
        class="actions"
        style="margin-top:18px"
    >

        <button
            id="authSetPasswordButton"
            class="primary"
            type="button"
            onclick="setAuthPassword()"
            data-i18n="setPassword"
        >
            Set / change password
        </button>


        <button
            id="authToggleButton"
            type="button"
            onclick="toggleAuthProtection()"
        >
            Enable protection
        </button>


        <button
            id="authRemoveButton"
            class="danger"
            type="button"
            onclick="removeAuthPassword()"
            data-i18n="removePassword"
        >
            Remove password
        </button>

    </div>


    <div
        id="authMessage"
        class="message"
    ></div>

</div>


<div class="card moved-to-section">

    <div class="card-title">

        <span class="card-icon">
            ◉
        </span>

        <span data-i18n="wifiConfiguration">
            WiFi Configuration
        </span>

    </div>


    <div
        class="state-description"
        data-i18n="wifiConfigurationDescription"
        style="margin-bottom:18px"
    >
        Manage the stored WiFi connection.
    </div>


    <div class="row">

        <div
            class="label"
            data-i18n="connectedNetwork"
        >
            Connected network
        </div>

        <div
            class="value"
            id="wifiSettingsSsid"
        >
            -
        </div>

    </div>


    <div class="row">

        <div
            class="label"
            data-i18n="ipAddress"
        >
            IP Address
        </div>

        <div
            class="value"
            id="wifiSettingsIp"
        >
            -
        </div>

    </div>


    <div
        id="wifiFixedCredentialsWarning"
        class="state-description"
        style="display:none;margin-top:16px"
        data-i18n="wifiFixedCredentialsWarning"
    >
        WiFi credentials are compiled into the firmware and cannot be removed from the web interface.
    </div>


    <div
        id="wifiForgetWarning"
        class="state-description"
        style="margin-top:16px"
        data-i18n="wifiForgetWarning"
    >
        The device will restart and open the WiFi configuration portal.
    </div>


    <div
        class="actions"
        style="margin-top:18px"
    >

        <button
            id="wifiForgetButton"
            class="danger"
            type="button"
            onclick="forgetWiFi()"
            data-i18n="forgetWifi"
        >
            Forget WiFi
        </button>

    </div>


    <div
        id="wifiMessage"
        class="message"
    ></div>

</div>


<div class="card moved-to-section">

    <div class="card-title">
        <span class="card-icon">↻</span>
        <span data-i18n="deviceRestart">Device restart</span>
    </div>

    <div class="state-description" data-i18n="deviceRestartDescription" style="margin-bottom:18px">
        Restart the controller manually. LED output is interrupted briefly during the restart.
    </div>

    <div class="actions">
        <button id="restartButton" class="danger" type="button" onclick="restartDevice()" data-i18n="restartDevice">
            Restart device
        </button>
    </div>

    <div id="restartMessage" class="message"></div>

</div>


<div class="card moved-to-section">

    <div class="card-title">

        <span class="card-icon">
            ⚙
        </span>

        <span data-i18n="globalSettings">
            Global Settings
        </span>

    </div>


    <div class="global-grid">

        <label
            for="ledCount"
            data-i18n="ledCount"
        >
            LED Count
        </label>

        <input
            id="ledCount"
            type="number"
            min="1"
        >


        <label
            for="brightness"
            data-i18n="brightness"
        >
            Brightness
        </label>

        <input
            id="brightness"
            type="number"
            min="0"
            max="255"
        >

    </div>

</div>


<div class="card moved-to-section">

    <div class="card-title">

        <span class="card-icon">
            ◉
        </span>

        <span data-i18n="ledStates">
            LED States
        </span>

    </div>


    <div class="settings-grid settings-head">

        <div data-i18n="state">
            State
        </div>

        <div data-i18n="color">
            Color
        </div>

        <div data-i18n="effect">
            Effect
        </div>

        <div data-i18n="speedMs">
            Speed ms
        </div>

        <div></div>

    </div>


    <div id="stateRows"></div>


    <div class="actions">

        <button
            id="saveButton"
            class="primary"
            onclick="saveWebSettings()"
        >
            Save settings
        </button>

        <button
            class="danger"
            onclick="loadDefaults()"
            data-i18n="restoreDefaults"
        >
            Restore defaults
        </button>

        <span
            id="unsaved"
            class="unsaved-text"
            data-i18n="unsavedChanges"
        >
            ⚠ Unsaved changes
        </span>

    </div>


    <div
        id="message"
        class="message"
    ></div>

</div>


)rawliteral";


    html +=
        "<script src=\"/assets/translations.js\"></script>";


    html += "<script>";

    html += R"rawliteral(


const states = [
    'idle',
    'run',
    'jog',
    'home',
    'hold',
    'door',
    'alarm',
    'tool',
    'check',
    'sleep'
];


let dirty =
    false;


let authEnabled =
    false;


let authHasPassword =
    false;


let wifiFixedCredentials =
    false;


function updateSaveButtonText()
{
    const button =
        document.getElementById(
            'saveButton'
        );


    button.textContent =
        tr('saveSettings') +
        (
            dirty
                ? ' *'
                : ''
        );
}


function setMainMessage(key)
{
    const message =
        document.getElementById(
            'message'
        );


    message.dataset.messageKey =
        key;


    message.textContent =
        tr(
            key
        );
}


function setAuthMessage(key)
{
    const message =
        document.getElementById(
            'authMessage'
        );


    message.dataset.messageKey =
        key;


    message.textContent =
        key
            ? tr(key)
            : '';
}


function setWifiMessage(key)
{
    const message =
        document.getElementById(
            'wifiMessage'
        );


    message.dataset.messageKey =
        key;


    message.textContent =
        key
            ? tr(key)
            : '';
}


function refreshMessages()
{
    const mainMessage =
        document.getElementById(
            'message'
        );


    if (
        mainMessage.dataset.messageKey)
    {
        mainMessage.textContent =
            tr(
                mainMessage.dataset.messageKey
            );
    }


    const authMessage =
        document.getElementById(
            'authMessage'
        );


    if (
        authMessage.dataset.messageKey)
    {
        authMessage.textContent =
            tr(
                authMessage.dataset.messageKey
            );
    }


    const wifiMessage =
        document.getElementById(
            'wifiMessage'
        );


    if (
        wifiMessage.dataset.messageKey)
    {
        wifiMessage.textContent =
            tr(
                wifiMessage.dataset.messageKey
            );
    }
}


function refreshAuthUi()
{
    const status =
        document.getElementById(
            'authStatus'
        );


    const toggleButton =
        document.getElementById(
            'authToggleButton'
        );


    status.textContent =
        authEnabled
            ? tr('protectionEnabled')
            : tr('protectionDisabled');


    status.style.color =
        authEnabled
            ? '#28e66b'
            : '#ffb638';


    toggleButton.textContent =
        authEnabled
            ? tr('disableProtection')
            : tr('enableProtection');


    document.getElementById(
        'authRemoveButton'
    ).disabled =
        !authHasPassword;
}


function refreshWifiUi()
{
    const fixedWarning =
        document.getElementById(
            'wifiFixedCredentialsWarning'
        );


    const forgetWarning =
        document.getElementById(
            'wifiForgetWarning'
        );


    const forgetButton =
        document.getElementById(
            'wifiForgetButton'
        );


    fixedWarning.style.display =
        wifiFixedCredentials
            ? 'block'
            : 'none';


    forgetWarning.style.display =
        wifiFixedCredentials
            ? 'none'
            : 'block';


    forgetButton.disabled =
        wifiFixedCredentials;
}


function applyPageLanguage(
    language)
{
    setLanguage(
        language
    );


    updateSaveButtonText();


    refreshAuthUi();


    refreshWifiUi();


    refreshMessages();
}


function setDirty(value)
{
    dirty =
        value;


    const unsaved =
        document.getElementById(
            'unsaved'
        );


    const button =
        document.getElementById(
            'saveButton'
        );


    unsaved.style.display =
        dirty
            ? 'inline'
            : 'none';


    button.classList.toggle(
        'unsaved',
        dirty
    );


    updateSaveButtonText();
}


window.addEventListener(
    'beforeunload',
    function(event)
    {
        if (!dirty)
        {
            return;
        }


        event.preventDefault();


        event.returnValue =
            '';
    }
);


function createRows()
{
    const container =
        document.getElementById(
            'stateRows'
        );


    for (
        const state
        of states)
    {
        const row =
            document.createElement(
                'div'
            );


        row.className =
            'settings-grid settings-row';


        row.innerHTML = `

        <div class="state-name">

            <span
                class="state-color-dot"
                id="${state}_dot"
            ></span>

            ${state.toUpperCase()}

        </div>


        <div>

            <span
                class="mobile-field-label"
                data-i18n="color"
            >
                Color
            </span>

            <input
                type="color"
                id="${state}_color"
            >

        </div>


        <div>

            <span
                class="mobile-field-label"
                data-i18n="effect"
            >
                Effect
            </span>

            <select
                id="${state}_effect"
            >

                <option
                    value="solid"
                    data-i18n="solid"
                >
                    Solid
                </option>

                <option
                    value="blink"
                    data-i18n="blink"
                >
                    Blink
                </option>

                <option
                    value="pulse"
                    data-i18n="pulse"
                >
                    Pulse
                </option>

                <option
                    value="chase"
                    data-i18n="chase"
                >
                    Chase
                </option>

                <option value="knightRider" data-i18n="knightRider"></option>

            </select>
            <input type="hidden" id="${state}_blockLength" value="8">
            <input type="hidden" id="${state}_tailLength" value="3">

        </div>


        <div class="speed-cell">

            <span
                class="mobile-field-label"
                data-i18n="speedMs"
            >
                Speed ms
            </span>

            <input
                type="number"
                id="${state}_speed"
                min="1"
                max="5000"
            >

        </div>


        <div class="preview-cell">

            <span
                class="mobile-field-label"
                data-i18n="ledTest"
            >
                LED test
            </span>

            <button
                onclick="preview('${state}')"
                data-i18n="preview"
            >
                Preview
            </button>

        </div>

        `;


        container.appendChild(
            row
        );
    }
}


function registerChangeHandlers()
{
    document
        .querySelectorAll(
            '#language,#ledCount,#brightness,' +
            '[id$="_color"],[id$="_effect"],[id$="_speed"]'
        )
        .forEach(
            element =>
            {
                element.addEventListener(
                    'input',
                    () =>
                    {
                        if (
                            element.id ===
                            'language')
                        {
                            applyPageLanguage(
                                element.value
                            );
                        }


                        setDirty(
                            true
                        );


                        refreshDots();
                    }
                );


                element.addEventListener(
                    'change',
                    () =>
                    {
                        if (
                            element.id ===
                            'language')
                        {
                            applyPageLanguage(
                                element.value
                            );
                        }


                        setDirty(
                            true
                        );


                        refreshDots();
                    }
                );
            }
        );
}


function refreshDots()
{
    for (
        const state
        of states)
    {
        document.getElementById(
            state + '_dot'
        ).style.background =
            document.getElementById(
                state + '_color'
            ).value;
    }
}


function applyData(data)
{
    const language =
        data.language ||
        'en';


    document.getElementById(
        'language'
    ).value =
        language;


    document.getElementById(
        'ledCount'
    ).max =
        data.maxLedCount;


    document.getElementById(
        'ledCount'
    ).value =
        data.ledCount;


    document.getElementById(
        'brightness'
    ).value =
        data.brightness;

    document.getElementById('ledDataPin').value = String(data.ledDataPin);
    document.getElementById('grblRxPin').value = String(data.grblRxPin);
    document.getElementById('fanPwmPin').value = String(data.fanPwmPin);
    document.getElementById('ds18b20Pin').value = String(data.ds18b20Pin);
    document.getElementById('grblBaud').value = String(data.grblBaud);


    authEnabled =
        data.authEnabled === true;


    authHasPassword =
        data.authHasPassword === true;


    document.getElementById(
        'authUsername'
    ).value =
        data.authUsername ||
        'admin';


    document.getElementById(
        'authPassword'
    ).value =
        '';


    document.getElementById(
        'authPasswordConfirm'
    ).value =
        '';


    wifiFixedCredentials =
        data.wifiFixedCredentials === true;


    document.getElementById(
        'wifiSettingsSsid'
    ).textContent =
        data.wifiSsid ||
        '-';


    document.getElementById(
        'wifiSettingsIp'
    ).textContent =
        data.wifiIp ||
        '-';


    for (
        const state
        of states)
    {
        const config =
            data.states[state];


        document.getElementById(
            state + '_color'
        ).value =
            config.color;


        document.getElementById(
            state + '_effect'
        ).value =
            config.effect;


        document.getElementById(
            state + '_speed'
        ).value =
            config.speed;
        document.getElementById(state + '_blockLength').value = config.blockLength || 8;
        document.getElementById(state + '_tailLength').value = config.tailLength ?? 3;
    }


    applyPageLanguage(
        language
    );


    refreshDots();
}


async function loadSettings()
{
    try
    {
        const response = await fetch('/api/settings', {cache:'no-store'});
        if (!response.ok) throw new Error('settings_load_failed');

        const data = await response.json();
        applyData(data);
        setDirty(false);
    }
    catch(error)
    {
        console.error('Could not load FlexiLight settings', error);
        setMainMessage('requestFailed');
    }
}


async function loadDefaults()
{
    const response =
        await fetch(
            '/api/settings/defaults',
            {
                cache:'no-store'
            }
        );


    const data =
        await response.json();


    applyData(
        data
    );


    setDirty(
        true
    );


    setMainMessage(
        'defaultsLoaded'
    );
}


function buildBody()
{
    const body =
        new URLSearchParams();


    body.set(
        'language',
        document.getElementById(
            'language'
        ).value
    );


    body.set(
        'ledCount',
        document.getElementById(
            'ledCount'
        ).value
    );


    body.set(
        'brightness',
        document.getElementById(
            'brightness'
        ).value
    );

    body.set('ledDataPin', document.getElementById('ledDataPin').value);
    body.set('grblRxPin', document.getElementById('grblRxPin').value);
    body.set('fanPwmPin', document.getElementById('fanPwmPin').value);
    body.set('ds18b20Pin', document.getElementById('ds18b20Pin').value);
    body.set('grblBaud', document.getElementById('grblBaud').value);


    for (
        const state
        of states)
    {
        body.set(
            state + '_color',
            document.getElementById(
                state + '_color'
            ).value
        );


        body.set(
            state + '_effect',
            document.getElementById(
                state + '_effect'
            ).value
        );


        body.set(state + '_blockLength', document.getElementById(state + '_blockLength').value);
        body.set(state + '_tailLength', document.getElementById(state + '_tailLength').value);
        body.set(
            state + '_speed',
            document.getElementById(
                state + '_speed'
            ).value
        );
    }


    return body;
}


async function saveWebSettings()
{
    if (!hardwarePinSelectionValid())
    {
        setMainMessage('invalidPins');
        return;
    }

    const response =
        await fetch(
            '/api/settings/save',
            {
                method:'POST',
                body:buildBody()
            }
        );


    if (
        response.ok)
    {
        setDirty(
            false
        );


        const result = await response.json();
        setMainMessage(result.restartRequired ? 'settingsSavedRestart' : 'settingsSaved');
    }
    else
    {
        let errorKey = 'saveFailed';
        if (response.status === 400)
        {
            const result = await response.json().catch(() => ({}));
            if (result.error === 'invalid_or_conflicting_pins') errorKey = 'invalidPins';
            if (result.error === 'invalid_grbl_baud') errorKey = 'invalidUartBaud';
        }
        setMainMessage(errorKey);
    }
}

async function saveHardwareSettings()
{
    const message = document.getElementById('hardwareMessage');
    if (!hardwarePinSelectionValid())
    {
        message.textContent = tr('invalidPins');
        return;
    }

    const body = new URLSearchParams();
    body.set('ledDataPin', document.getElementById('ledDataPin').value);
    body.set('grblRxPin', document.getElementById('grblRxPin').value);
    body.set('fanPwmPin', document.getElementById('fanPwmPin').value);
    body.set('ds18b20Pin', document.getElementById('ds18b20Pin').value);
    body.set('grblBaud', document.getElementById('grblBaud').value);
    const response = await fetch('/api/settings/save', {method:'POST', body});
    if (response.ok)
    {
        const result = await response.json();
        message.textContent = tr(result.restartRequired ? 'settingsSavedRestart' : 'settingsSaved');
        return;
    }
    let errorKey = 'saveFailed';
    if (response.status === 400)
    {
        const result = await response.json().catch(() => ({}));
        if (result.error === 'invalid_or_conflicting_pins') errorKey = 'invalidPins';
        if (result.error === 'invalid_grbl_baud') errorKey = 'invalidUartBaud';
    }
    message.textContent = tr(errorKey);
}

function hardwarePinSelectionValid()
{
    const selected = [
        document.getElementById('ledDataPin').value,
        document.getElementById('grblRxPin').value,
        document.getElementById('fanPwmPin').value,
        document.getElementById('ds18b20Pin').value
    ];
    return new Set(selected).size === selected.length;
}


async function reloadAuthState()
{
    const response =
        await fetch(
            '/api/settings',
            {
                cache:'no-store'
            }
        );


    if (
        !response.ok)
    {
        return;
    }


    const data =
        await response.json();


    authEnabled =
        data.authEnabled === true;


    authHasPassword =
        data.authHasPassword === true;


    document.getElementById(
        'authUsername'
    ).value =
        data.authUsername ||
        'admin';


    refreshAuthUi();
}


async function setAuthPassword()
{
    const username =
        document.getElementById(
            'authUsername'
        ).value.trim();


    const password =
        document.getElementById(
            'authPassword'
        ).value;


    const confirmation =
        document.getElementById(
            'authPasswordConfirm'
        ).value;


    if (
        username.length === 0)
    {
        setAuthMessage(
            'usernameRequired'
        );

        return;
    }


    if (
        password.length === 0)
    {
        setAuthMessage(
            'passwordRequired'
        );

        return;
    }


    if (
        password !==
        confirmation)
    {
        setAuthMessage(
            'passwordsDoNotMatch'
        );

        return;
    }


    const body =
        new URLSearchParams();


    body.set(
        'username',
        username
    );


    body.set(
        'password',
        password
    );


    const response =
        await fetch(
            '/api/auth/password',
            {
                method:'POST',
                body:body
            }
        );


    if (
        !response.ok)
    {
        setAuthMessage(
            'authSaveFailed'
        );

        return;
    }


    document.getElementById(
        'authPassword'
    ).value =
        '';


    document.getElementById(
        'authPasswordConfirm'
    ).value =
        '';


    await reloadAuthState();


    setAuthMessage(
        'passwordSaved'
    );
}


async function toggleAuthProtection()
{
    const endpoint =
        authEnabled
            ? '/api/auth/disable'
            : '/api/auth/enable';


    const response =
        await fetch(
            endpoint,
            {
                method:'POST'
            }
        );


    if (
        !response.ok)
    {
        if (
            !authEnabled &&
            !authHasPassword)
        {
            setAuthMessage(
                'passwordNotConfigured'
            );
        }
        else
        {
            setAuthMessage(
                'authSaveFailed'
            );
        }

        return;
    }


    const wasEnabled =
        authEnabled;


    await reloadAuthState();


    setAuthMessage(
        wasEnabled
            ? 'protectionDisabledMessage'
            : 'protectionEnabledMessage'
    );
}


async function removeAuthPassword()
{
    const message =
        currentLanguage === 'de'
            ? 'Passwort wirklich entfernen und den Webschutz deaktivieren?'
            : 'Really remove the password and disable web protection?';


    if (
        !confirm(message))
    {
        return;
    }


    const response =
        await fetch(
            '/api/auth/remove',
            {
                method:'POST'
            }
        );


    if (
        !response.ok)
    {
        setAuthMessage(
            'authSaveFailed'
        );

        return;
    }


    document.getElementById(
        'authPassword'
    ).value =
        '';


    document.getElementById(
        'authPasswordConfirm'
    ).value =
        '';


    await reloadAuthState();


    setAuthMessage(
        'passwordRemoved'
    );
}


async function forgetWiFi()
{
    if (
        wifiFixedCredentials)
    {
        setWifiMessage(
            'wifiFixedCredentialsWarning'
        );

        return;
    }


    const message =
        currentLanguage === 'de'
            ? 'WLAN-Einstellungen wirklich löschen? Das Gerät startet anschließend neu.'
            : 'Really forget the WiFi settings? The device will restart afterwards.';


    if (
        !confirm(message))
    {
        return;
    }


    const response =
        await fetch(
            '/api/wifi/forget',
            {
                method:'POST'
            }
        );


    if (
        !response.ok)
    {
        setWifiMessage(
            'wifiForgetFailed'
        );

        return;
    }


    setWifiMessage(
        'wifiForgetSuccess'
    );


    document.getElementById(
        'wifiForgetButton'
    ).disabled =
        true;
}


async function preview(state)
{
    const body =
        new URLSearchParams();


    body.set(
        'color',
        document.getElementById(
            state + '_color'
        ).value
    );


    body.set(
        'effect',
        document.getElementById(
            state + '_effect'
        ).value
    );


    body.set('blockLength', document.getElementById(state + '_blockLength').value);
    body.set('tailLength', document.getElementById(state + '_tailLength').value);
    body.set(
        'speed',
        document.getElementById(
            state + '_speed'
        ).value
    );


    await fetch(
        '/api/settings/preview',
        {
            method:'POST',
            body:body
        }
    );


    setMainMessage(
        'previewActive'
    );
}


async function restartDevice()
{
    const question =
        currentLanguage === 'de'
            ? 'Gerät wirklich neu starten? Die Beleuchtung wird während des Neustarts kurz unterbrochen.'
            : 'Really restart the device? Lighting will be interrupted briefly during the restart.';

    if (!confirm(question)) return;

    const button = document.getElementById('restartButton');
    const message = document.getElementById('restartMessage');
    button.disabled = true;
    message.textContent = tr('restartRequested');

    try
    {
        const response = await fetch('/api/system/restart', { method:'POST' });
        if (!response.ok) throw new Error('restart_failed');
        message.textContent = tr('deviceRestarting');
        setTimeout(() => window.location.reload(), 8000);
    }
    catch(error)
    {
        button.disabled = false;
        message.textContent = tr('restartFailed');
    }
}

document.getElementById('saveLanguageButton').addEventListener('click', async function()
{
    const body = new URLSearchParams();
    body.set('language', document.getElementById('language').value);
    const message = document.getElementById('languageMessage');
    try
    {
        const response = await fetch('/api/settings/save', { method:'POST', body:body });
        if (!response.ok) throw new Error('save_failed');
        setDirty(false);
        setLanguage(document.getElementById('language').value);
        message.textContent = tr('languageSaved');
    }
    catch(error)
    {
        message.textContent = tr('saveFailed');
    }
});


createRows();


registerChangeHandlers();

document.getElementById('hardwareSaveButton').addEventListener('click', saveHardwareSettings);


loadSettings();

</script>

)rawliteral";


    html +=
        webDocumentEnd();


    return html;
}
