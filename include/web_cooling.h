#pragma once

#include "web_common.h"
#include "web_strings.h"

inline String buildCoolingPage()
{
    String html;
    html.reserve(12500);
    html += webDocumentStart("FlexiLight - Fans", "cooling");
    html += R"rawliteral(
<section class="card">
  <h2 class="card-title" data-i18n="coolingStatus">Cooling status</h2>
  <div class="info-grid cooling-summary">
    <div class="info-tile"><div class="info-label" data-i18n="fanOutput">Fan output</div><div class="info-value"><span id="coolingOutput">—</span>%</div></div>
    <div class="info-tile"><div class="info-label" data-i18n="coolingMode">Control mode</div><div class="info-value" id="coolingModeStatus">—</div></div>
    <div class="info-tile"><div class="info-label" data-i18n="sensorCount">Sensors</div><div class="info-value" id="coolingSensorCount">—</div></div>
  </div>
  <div id="coolingSensorAlert" class="cooling-empty is-error" role="status" aria-live="polite" hidden></div>
</section>

<section class="card">
  <h2 class="card-title" data-i18n="fanControl">Fan control</h2>
  <div class="global-grid cooling-grid">
    <label for="coolingMode" data-i18n="coolingMode">Control mode</label>
    <select id="coolingMode"><option value="auto" data-i18n="automaticMode">Automatic</option><option value="manual" data-i18n="manualMode">Manual</option></select>
    <label for="manualFanPercent" data-i18n="manualOutput">Manual PWM output</label>
    <div class="cooling-range"><input id="manualFanPercent" type="range" min="0" max="100" step="1" value="0" aria-label="Manual PWM output" data-i18n-aria="manualOutput"><output id="manualFanPercentValue" for="manualFanPercent">0%</output></div>
    <label for="minimumFanPercent" data-i18n="minimumFanPower">Minimum fan power</label>
    <div class="cooling-number"><input id="minimumFanPercent" type="number" min="0" max="100" step="1" value="25"><span>%</span></div>
  </div>
  <div class="actions cooling-actions"><button id="saveCoolingSettings" class="primary" type="button" data-i18n="saveCoolingSettings">Save cooling settings</button></div>
  <div id="coolingMessage" class="message" role="status" aria-live="polite"></div>
</section>

<section class="card">
  <div class="cooling-section-heading"><h2 class="card-title" data-i18n="configuredSensors">Configured sensors</h2><button id="scanCoolingSensors" type="button" data-i18n="scanSensors">Search sensors</button></div>
  <div id="configuredSensors" class="cooling-sensor-list"></div>
  <div class="cooling-discovered-heading" data-i18n="availableSensors">Available sensors</div>
  <div id="discoveredSensors" class="cooling-discovered-list"></div>
</section>

)rawliteral";
    html += "<script src=\"/assets/translations.js\"></script>";
    html += "<script>";
    html += R"rawliteral(

let coolingRefreshBusy = false;
let coolingSaveAwaitingSync = false;
const coolingDirtyFields = new Set();
const dirtySensorEdits = new Set();
const coolingFieldIds = ['coolingMode','manualFanPercent','minimumFanPercent'];
let lastDiscoveredSignature = '';
let latestCoolingData = null;

function updateCoolingModeControls()
{
    document.getElementById('manualFanPercent').disabled = document.getElementById('coolingMode').value !== 'manual';
    document.getElementById('manualFanPercentValue').textContent = document.getElementById('manualFanPercent').value + '%';
}
function trackCoolingInput(event)
{
    coolingDirtyFields.add(event.currentTarget.id);
    updateCoolingModeControls();
}
function syncCoolingField(id, value)
{
    const field = document.getElementById(id);
    if (coolingDirtyFields.has(id) || document.activeElement === field) return;
    const nextValue = String(value);
    if (field.value !== nextValue) field.value = nextValue;
}
function setCoolingText(id, value)
{
    const element = document.getElementById(id);
    const text = String(value);
    if (element.textContent !== text) element.textContent = text;
}
function makeCoolingSensorCard(sensor)
{
    const card = document.createElement('article');
    card.className = 'cooling-sensor-card';
    card.dataset.rom = sensor.rom;
    card.innerHTML = `<div class="cooling-sensor-top"><input class="cooling-sensor-name" data-field="name" maxlength="24"><span class="cooling-sensor-state" data-role="status"></span></div>
      <div class="cooling-sensor-reading"><div><span class="info-label" data-role="temperature-label"></span><strong data-role="temperature">—</strong></div><div><label class="info-label" data-role="target-label"></label><div class="cooling-number"><input data-field="target" type="number" min="0" max="115" step="1"><span>°C</span></div></div></div>
      <div class="cooling-sensor-rom"><span class="info-label" data-role="rom-label"></span><code>${sensor.rom}</code></div>
      <div class="cooling-sensor-bottom"><span data-role="request"></span><div><button type="button" data-action="save" class="primary"></button><button type="button" data-action="remove" class="danger-button"></button></div></div>`;
    card.querySelectorAll('[data-field]').forEach(field => field.addEventListener('input', () => dirtySensorEdits.add(sensor.rom)));
    return card;
}
function updateConfiguredSensors(data)
{
    const list = document.getElementById('configuredSensors');
    const maxRequest = Math.max(0, ...data.sensors.map(sensor => sensor.requestedPercent || 0));
    const current = new Map([...list.querySelectorAll('[data-rom]')].map(card => [card.dataset.rom, card]));
    data.sensors.forEach(sensor =>
    {
        let card = current.get(sensor.rom);
        if (!card) { card = makeCoolingSensorCard(sensor); list.appendChild(card); }
        current.delete(sensor.rom);
        card.querySelector('[data-role="status"]').textContent = tr(sensor.valid ? 'sensorReady' : 'sensorUnavailable');
        card.querySelector('[data-role="status"]').classList.toggle('is-error', !sensor.valid);
        const temperature = card.querySelector('[data-role="temperature"]');
        temperature.textContent = sensor.valid ? Number(sensor.temperatureC).toFixed(1) + ' °C' : tr('sensorUnavailable');
        temperature.classList.toggle('is-warm', sensor.valid && sensor.temperatureC >= sensor.targetTemperatureC);
        temperature.classList.toggle('is-hot', sensor.valid && sensor.temperatureC >= sensor.targetTemperatureC + 5);
        const name = card.querySelector('[data-field="name"]');
        const target = card.querySelector('[data-field="target"]');
        name.setAttribute('aria-label', tr('sensorName'));
        target.setAttribute('aria-label', tr('targetTemperature'));
        card.querySelector('[data-role="temperature-label"]').textContent = tr('temperature');
        card.querySelector('[data-role="target-label"]').textContent = tr('targetTemperature');
        card.querySelector('[data-role="rom-label"]').textContent = tr('ds18b20RomId');
        card.querySelector('[data-action="save"]').textContent = tr('saveSensor');
        card.querySelector('[data-action="remove"]').textContent = tr('removeSensor');
        if (!dirtySensorEdits.has(sensor.rom))
        {
            if (document.activeElement !== name && name.value !== sensor.name) name.value = sensor.name;
            if (document.activeElement !== target && target.value !== String(sensor.targetTemperatureC)) target.value = sensor.targetTemperatureC;
        }
        const drives = data.automatic && (data.failSafe ? !sensor.valid : sensor.requestedPercent === maxRequest);
        card.classList.toggle('is-driving', drives);
        card.querySelector('[data-role="request"]').textContent = drives ? tr('fanRequestWinner') : tr('fanRequest') + ': ' + sensor.requestedPercent + '%';
    });
    current.forEach(card => { if (!dirtySensorEdits.has(card.dataset.rom) && !card.contains(document.activeElement)) card.remove(); });
    let empty = list.querySelector('.cooling-empty');
    if (!data.sensors.length && !list.querySelector('[data-rom]'))
    {
        if (!empty)
        {
            empty = document.createElement('div');
            empty.className = 'cooling-empty';
            list.appendChild(empty);
        }
        empty.textContent = tr('noConfiguredSensors');
    }
    else if (empty)
        empty.remove();
}
function updateDiscoveredSensors(data)
{
    const available = data.discoveredSensors.filter(sensor => !sensor.configured);
    const signature = available.map(sensor => sensor.rom).join(',');
    const list = document.getElementById('discoveredSensors');
    if (signature === lastDiscoveredSignature) return;
    lastDiscoveredSignature = signature;
    list.replaceChildren();
    if (!available.length) { list.textContent = tr('noAvailableSensors'); return; }
    available.forEach(sensor =>
    {
        const row = document.createElement('div');
        row.className = 'cooling-discovered-row';
        const id = document.createElement('code'); id.textContent = sensor.rom;
        const add = document.createElement('button'); add.type = 'button'; add.dataset.rom = sensor.rom; add.dataset.action = 'add'; add.textContent = tr('addSensor');
        row.append(id, add); list.appendChild(row);
    });
}
function applyCoolingData(data)
{
    latestCoolingData = data;
    setLanguage(data.language || 'en');
    setCoolingText('coolingOutput', data.outputPercent);
    setCoolingText('coolingModeStatus', tr(data.automatic ? 'automaticMode' : 'manualMode'));
    setCoolingText('coolingSensorCount', `${data.configuredSensorCount} / ${data.reachableSensorCount} / ${data.discoveredSensorCount}`);
    const alert = document.getElementById('coolingSensorAlert');
    alert.hidden = !data.failSafe;
    if (data.failSafe) alert.textContent = tr('sensorUnavailable');
    syncCoolingField('coolingMode', data.automatic ? 'auto' : 'manual');
    syncCoolingField('manualFanPercent', data.manualPercent);
    syncCoolingField('minimumFanPercent', data.minimumPercent);
    updateCoolingModeControls();
    updateConfiguredSensors(data);
    updateDiscoveredSensors(data);
}
async function refreshCooling()
{
    if (coolingRefreshBusy) return;
    coolingRefreshBusy = true;
    try
    {
        const response = await fetch('/api/cooling/status', {cache:'no-store'});
        if (!response.ok) throw new Error('status_failed');
        applyCoolingData(await response.json());
    }
    catch (error) { setCoolingText('coolingSensorCount', '—'); }
    finally
    {
        coolingRefreshBusy = false;
        if (coolingSaveAwaitingSync) { coolingSaveAwaitingSync = false; coolingDirtyFields.clear(); refreshCooling(); }
    }
}
window.addEventListener('flexilight:languagechange', () => { lastDiscoveredSignature = ''; if (latestCoolingData) applyCoolingData(latestCoolingData); });
coolingFieldIds.forEach(id => { const field = document.getElementById(id); field.addEventListener('input', trackCoolingInput); field.addEventListener('change', trackCoolingInput); });
document.getElementById('saveCoolingSettings').addEventListener('click', async function()
{
    const message = document.getElementById('coolingMessage'); const button = this;
    message.textContent = ''; button.disabled = true;
    const body = new URLSearchParams(); body.set('mode', document.getElementById('coolingMode').value);
    body.set('manualPercent', document.getElementById('manualFanPercent').value); body.set('minimumPercent', document.getElementById('minimumFanPercent').value);
    try { const response = await fetch('/api/cooling/settings', {method:'POST', body}); const result = await response.json(); if (!response.ok) throw new Error(result.error || 'save_failed'); message.textContent = tr('coolingSaved'); coolingDirtyFields.clear(); refreshCooling(); }
    catch (error) { message.textContent = tr(error.message === 'invalid_cooling_settings' ? 'invalidCoolingSettings' : 'coolingSaveFailed'); }
    finally { button.disabled = false; }
});
document.getElementById('scanCoolingSensors').addEventListener('click', async function()
{
    const button = this;
    const message = document.getElementById('coolingMessage');
    const previouslyDiscovered = new Set((latestCoolingData?.discoveredSensors || []).map(sensor => sensor.rom));
    button.disabled = true;
    button.textContent = tr('sensorScanning');
    message.textContent = tr('sensorScanning');
    try
    {
        const response = await fetch('/api/cooling/scan', {method:'POST'});
        const result = await response.json();
        if (!response.ok || !result.ok) throw new Error('scan_failed');

        const deadline = Date.now() + 12000;
        let data = null;
        do
        {
            await new Promise(resolve => setTimeout(resolve, 300));
            const statusResponse = await fetch('/api/cooling/status', {cache:'no-store'});
            if (!statusResponse.ok) throw new Error('scan_failed');
            data = await statusResponse.json();
        }
        while (data.scanPending && Date.now() < deadline);

        if (data.scanPending) throw new Error('scan_timeout');
        applyCoolingData(data);
        const sensors = data.discoveredSensors || [];
        const newCount = sensors.filter(sensor => !previouslyDiscovered.has(sensor.rom)).length;
        const messageKey = newCount === 0 ? 'sensorScanNoNew' : 'sensorScanResults';
        message.textContent = tr(messageKey)
            .replace('{found}', String(sensors.length))
            .replace('{new}', String(newCount));
    }
    catch (error)
    {
        message.textContent = tr(error.message === 'scan_timeout' ? 'sensorScanTimeout' : 'sensorScanFailed');
    }
    finally
    {
        button.disabled = false;
        button.textContent = tr('scanSensors');
    }
});
async function submitSensor(action, rom, card)
{
    const body = new URLSearchParams(); body.set('rom', rom);
    let endpoint = '/api/cooling/sensors/' + action;
    if (action === 'add') { body.set('operation', 'add'); body.set('name', tr('defaultSensorName')); body.set('targetTemperatureC', latestCoolingData.legacyTargetTemperatureC); }
    if (action === 'save') { endpoint = '/api/cooling/sensors/update'; body.set('name', card.querySelector('[data-field="name"]').value); body.set('targetTemperatureC', card.querySelector('[data-field="target"]').value); }
    const response = await fetch(endpoint, {method:'POST', body}); const result = await response.json();
    if (!response.ok) throw new Error(result.error || 'sensor_change_failed');
    dirtySensorEdits.delete(rom); await refreshCooling();
}
document.getElementById('configuredSensors').addEventListener('click', async event =>
{
    const button = event.target.closest('[data-action]'); if (!button) return;
    const card = button.closest('[data-rom]'); const rom = card.dataset.rom; const action = button.dataset.action;
    const feedback = {
        save: ['sensorSaved', 'sensorSaveFailed'],
        remove: ['sensorRemoved', 'sensorRemoveFailed']
    }[action];
    if (!feedback) return;
    const message = document.getElementById('coolingMessage');
    message.textContent = ''; button.disabled = true;
    try { await submitSensor(action, rom, card); message.textContent = tr(feedback[0]); }
    catch (error) { message.textContent = tr(feedback[1]); }
    finally { button.disabled = false; }
});
document.getElementById('discoveredSensors').addEventListener('click', async event =>
{
    const button = event.target.closest('[data-action="add"]'); if (!button) return;
    const message = document.getElementById('coolingMessage');
    message.textContent = ''; button.disabled = true;
    try { await submitSensor('add', button.dataset.rom, null); message.textContent = tr('sensorAdded'); }
    catch (error) { message.textContent = tr('sensorAddFailed'); }
    finally { button.disabled = false; }
});
refreshCooling(); setInterval(refreshCooling, 1000);
</script>
)rawliteral";
    html += webDocumentEnd();
    return html;
}
