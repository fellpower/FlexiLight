/** Informational FlexiLight pages backed by the existing status API. */
#pragma once
#include <Arduino.h>
#include "web_common.h"
#include "web_strings.h"

inline String webInfoPageStart(const char *title, const char *active, const char *headingKey, const char *heading)
{
    String html = webDocumentStart(title, active);
    html += "<main><h1 class=\"page-heading\" data-i18n=\"";
    html += headingKey;
    html += "\">";
    html += heading;
    html += "</h1>";
    return html;
}

inline String webStatusTilesScript()
{
    String html = "<script>";
    html += R"rawliteral(
async function updateStatus(){try{const r=await fetch('/api/status',{cache:'no-store'});if(!r.ok)throw new Error();const d=await r.json();setLanguage(d.language||'en');document.querySelectorAll('[data-status]').forEach(e=>{const k=e.dataset.status;let v=d[k];if(v===undefined||v===null||v==='')v='-';if(k==='wifiConnected')v=tr(v?'connected':'disconnected');if(k==='uartInitialized')v=tr(v?'yes':'no');if(['verified','failed','unknown','enabled','disabled','yes','no','high','low','pushPull','openDrain'].includes(v))v=tr(v);if(k==='uartBytesPerSecond')v=v+' B/s';if(k==='flashBytes')v=(v/1048576).toFixed(1)+' MB';if(k==='uptimeMs')v=formatUptime(v);if(k==='wifiSinceDisconnectMs')v=d.wifiHasDisconnected?formatUptime(v)+' '+tr('ago'):tr('never');if(k==='wifiSignalQuality')v=v+' %';if(k==='uartRxPin'&&v!=='-'){const pinLabels={1:'D0',2:'D1',3:'D2',4:'D3',5:'D4',6:'D5',43:'D6',44:'D7',7:'D8',8:'D9',9:'D10'};v=(pinLabels[v]||'GPIO '+v)+' / GPIO '+v;}if(k==='gpio4MatrixInputPin'&&Number(v)<0)v=tr('unknown');if(k==='lastStatusAgeMs')v=d.lastStatusReceived?formatUptime(v)+' '+tr('ago'):tr('never');if(k==='uartLastByteAgeMs')v=d.uartLastByteReceived?formatUptime(v)+' '+tr('ago'):tr('never');if(k==='uartLastValidStatusAgeMs')v=d.uartLastValidStatusReceived?formatUptime(v)+' '+tr('ago'):tr('never');v=String(v);if(e.textContent!==v)e.textContent=v;});const stateText=tr(stateKey(d.state||'UNKNOWN'));document.querySelectorAll('[data-state-value]').forEach(e=>{if(e.textContent!==stateText)e.textContent=stateText;});const led=document.getElementById('wifiLedState');if(led){const text=tr(d.portalActive?'setupApActive':'setupApInactive');if(led.textContent!==text)led.textContent=text;}}catch(e){document.querySelectorAll('[data-status]').forEach(x=>{if(x.textContent!=='—')x.textContent='—';});}}
function stateKey(s){return ({DISCONNECTED:'stateDisconnected',IDLE:'stateIdle',RUN:'stateRun',JOG:'stateJog',HOME:'stateHome',HOLD:'stateHold',DOOR:'stateDoor',ALARM:'stateAlarm',TOOL:'stateTool',CHECK:'stateCheck',SLEEP:'stateSleep'})[s]||'stateUnknown';}
function formatUptime(ms){let s=Math.floor(ms/1000),d=Math.floor(s/86400);s%=86400;const h=String(Math.floor(s/3600)).padStart(2,'0');s%=3600;const m=String(Math.floor(s/60)).padStart(2,'0');s%=60;return (d?d+'d ':'')+h+':'+m+':'+String(s).padStart(2,'0');}
updateStatus();setInterval(updateStatus,2500);
window.addEventListener('flexilight:languagechange', updateStatus);
</script>
)rawliteral";
    return html;
}

inline String buildWifiPage()
{
    String html=webInfoPageStart("FlexiLight - WLAN","wifi","wifi","WLAN");
    html += "<script src=\"/assets/translations.js\"></script>";
    html+=R"rawliteral(
<section class="card"><h2 class="card-title" data-i18n="wifiConnection">WiFi connection</h2><div class="info-grid">
<div class="info-tile"><div class="info-label" data-i18n="status">Status</div><div class="info-value" data-status="wifiConnected">—</div></div>
<div class="info-tile"><div class="info-label">SSID</div><div class="info-value" data-status="ssid">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="ipAddress">IP address</div><div class="info-value" data-status="ip">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="wifiSignal">Signal</div><div class="info-value"><span data-status="wifiRssi">—</span> · <span data-status="wifiSignalQuality">—</span></div></div>
<div class="info-tile"><div class="info-label" data-i18n="wifiReconnects">Reconnects</div><div class="info-value" data-status="wifiReconnects">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="lastDisconnect">Last disconnect</div><div class="info-value"><span data-status="wifiSinceDisconnectMs">—</span></div></div>
<div class="info-tile"><div class="info-label" data-i18n="setupAccessPoint">Setup access point</div><div class="info-value" id="wifiLedState">—</div></div>
</div></section>
<section class="card"><h2 class="card-title" data-i18n="wifiConfiguration">WiFi configuration</h2><p class="section-note" data-i18n="wifiConfigurationDescription">Manage the stored WiFi connection.</p><p class="section-note" data-i18n="wifiForgetWarning">The device will restart and open the WiFi configuration portal.</p><button id="forgetWifiButton" class="danger" type="button" data-i18n="forgetWifi">Forget WiFi</button><div id="wifiMessage" class="message" role="status"></div></section>
<script>document.getElementById('forgetWifiButton').addEventListener('click',async()=>{if(!confirm(tr('wifiForgetWarning')))return;const b=document.getElementById('forgetWifiButton');b.disabled=true;try{const r=await fetch('/api/wifi/forget',{method:'POST'});document.getElementById('wifiMessage').textContent=tr(r.ok?'wifiForgetSuccess':'wifiForgetFailed');}catch(e){document.getElementById('wifiMessage').textContent=tr('wifiForgetFailed');b.disabled=false;}});</script>
)rawliteral";
    html+=webStatusTilesScript();html+=webDocumentEnd();return html;
}

inline String buildSystemPage()
{
    String html=webInfoPageStart("FlexiLight - System","system","system","System");
    html += "<script src=\"/assets/translations.js\"></script>";
    html+=R"rawliteral(
<section class="card"><h2 class="card-title" data-i18n="deviceInformation">Device information</h2><div class="info-grid">
<div class="info-tile"><div class="info-label" data-i18n="firmware">Firmware</div><div class="info-value" data-status="firmware">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="buildId">Build ID</div><div class="info-value" data-status="buildId">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="otaPartition">Running OTA partition</div><div class="info-value" data-status="otaPartition">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="otaBootState">OTA boot state</div><div class="info-value" data-status="otaBootState">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="chip">Chip</div><div class="info-value" data-status="chip">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="cpu">CPU</div><div class="info-value"><span data-status="cpuMHz">—</span> MHz · <span data-status="cores">—</span> <span data-i18n="cores">cores</span></div></div>
<div class="info-tile"><div class="info-label" data-i18n="flash">Flash</div><div class="info-value" data-status="flashBytes">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="freeHeap">Free heap</div><div class="info-value"><span data-status="freeHeap">—</span> B</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uptime">Uptime</div><div class="info-value" data-status="uptimeMs">—</div></div>
</div></section>
<section class="card"><h2 class="card-title" data-i18n="firmwareUpdate">Firmware update</h2>
<p class="section-note" data-i18n="firmwareUpdateHelp">Upload the FlexiLight XIAO ESP32-S3 OTA image. First-flash images cannot be installed here. Saved settings are preserved.</p>
<form id="firmwareUpdateForm" class="firmware-update-form">
<label for="firmwareFile" data-i18n="firmwareFile">Firmware OTA image (.bin)</label>
<label class="firmware-file-picker" for="firmwareFile"><span data-i18n="firmwareChooseFile">Choose firmware file</span><span id="firmwareSelectedFile"></span><input id="firmwareFile" name="firmware" type="file" accept=".bin,application/octet-stream" required></label>
<div class="actions"><button id="firmwareInstallButton" class="primary" type="submit" data-i18n="firmwareInstall">Install firmware</button></div>
<label for="firmwareProgress" data-i18n="firmwareUpdateProgress">Upload progress</label>
<progress id="firmwareProgress" max="100" value="0"></progress>
<div id="firmwareProgressText" class="section-note" aria-live="polite"></div>
<div id="firmwareUpdateMessage" class="message" role="status" aria-live="polite"></div>
</form>
<dialog id="firmwareConfirmDialog" class="firmware-confirm-dialog" aria-labelledby="firmwareConfirmTitle">
<div class="firmware-confirm-card">
<h3 id="firmwareConfirmTitle" data-i18n="firmwareConfirmTitle">Install firmware?</h3>
<p class="section-note" data-i18n="firmwareConfirmMessage">FlexiLight will install the selected OTA image and restart after the update succeeds. Saved settings will be retained.</p>
<div class="firmware-confirm-actions">
<button id="firmwareCancelButton" type="button" data-i18n="cancel">Cancel</button>
<button id="firmwareConfirmButton" type="button" class="primary" data-i18n="firmwareInstall">Install firmware</button>
</div>
</div>
</dialog>
</section>
<section class="card"><h2 class="card-title" data-i18n="deviceRestart">Device restart</h2><p class="section-note" data-i18n="deviceRestartDescription">Restart the controller manually.</p><button id="restartButton" class="danger" type="button" data-i18n="restartDevice">Restart device</button><div id="restartMessage" class="message" role="status"></div></section>
<script>
document.getElementById('firmwareFile').addEventListener('change', function()
{
    document.getElementById('firmwareSelectedFile').textContent =
        this.files && this.files.length ? this.files[0].name : '';
});

document.getElementById('firmwareUpdateForm').addEventListener('submit',function(event)
{
    event.preventDefault();
    const fileInput = document.getElementById('firmwareFile');
    const message = document.getElementById('firmwareUpdateMessage');
    if (!fileInput.files || !fileInput.files.length)
    {
        message.textContent = tr('firmwareUploadRequired');
        return;
    }
    document.getElementById('firmwareConfirmDialog').showModal();
});

document.getElementById('firmwareCancelButton').addEventListener('click', function()
{
    document.getElementById('firmwareConfirmDialog').close('cancel');
});

document.getElementById('firmwareConfirmButton').addEventListener('click', function()
{
    document.getElementById('firmwareConfirmDialog').close('install');
    uploadFirmware();
});

function uploadFirmware()
{
    const fileInput = document.getElementById('firmwareFile');
    const message = document.getElementById('firmwareUpdateMessage');
    const progress = document.getElementById('firmwareProgress');
    const progressText = document.getElementById('firmwareProgressText');
    const button = document.getElementById('firmwareInstallButton');
    if (!fileInput.files || !fileInput.files.length)
    {
        message.textContent = tr('firmwareUploadRequired');
        return;
    }

    const formData = new FormData();
    formData.append('firmware', fileInput.files[0], fileInput.files[0].name);
    const request = new XMLHttpRequest();
    button.disabled = true;
    progress.value = 0;
    progressText.textContent = tr('firmwareUploading');
    message.textContent = '';

    request.upload.addEventListener('progress', function(event)
    {
        if (!event.lengthComputable) return;
        const percent = Math.round(event.loaded * 100 / event.total);
        progress.value = percent;
        progressText.textContent = tr('firmwareUpdateProgress') + ': ' + percent + '%';
    });
    request.addEventListener('load', function()
    {
        let result = {};
        try { result = JSON.parse(request.responseText); } catch (error) {}
        if (request.status >= 200 && request.status < 300 && result.ok)
        {
            message.textContent = tr('firmwareUpdateSuccess');
            setTimeout(function(){ location.reload(); }, 5000);
            return;
        }
        const errorKeys = {
            no_file:'firmwareUploadRequired', invalid_image:'firmwareImageInvalid',
            first_flash_image:'firmwareFirstFlashRejected', wrong_chip:'firmwareWrongChip',
            wrong_product:'firmwareWrongProduct', no_ota_partition:'firmwareNoOtaPartition',
            image_too_large:'firmwareImageTooLarge'
        };
        message.textContent = tr(errorKeys[result.error] || 'firmwareUpdateFailed');
        button.disabled = false;
    });
    request.addEventListener('error', function()
    {
        message.textContent = tr('firmwareUpdateFailed');
        button.disabled = false;
    });
    request.open('POST', '/api/system/update');
    request.send(formData);
}

document.getElementById('restartButton').addEventListener('click',async()=>{if(!confirm(tr('restartConfirm')))return;const b=document.getElementById('restartButton');b.disabled=true;document.getElementById('restartMessage').textContent=tr('restartRequested');try{await fetch('/api/system/restart',{method:'POST'});}catch(e){}setTimeout(()=>location.reload(),5000);});
</script>
)rawliteral";
    html+=webStatusTilesScript();html+=webDocumentEnd();return html;
}

inline String buildDiagnosticsPage()
{
    String html = webInfoPageStart("FlexiLight - Diagnose", "diagnostics", "diagnostics", "Diagnose");
    html += "<script src=\"/assets/translations.js\"></script>";
    html += R"rawliteral(
<section class="card"><h2 class="card-title" data-i18n="machineStatus">Machine status</h2><div class="info-grid">
<div class="info-tile"><div class="info-label" data-i18n="currentState">Current state</div><div class="info-value" data-state-value>—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="lastStatusReceived">Last status received</div><div class="info-value" data-status="lastStatusAgeMs">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="connectionStatus">Connection status</div><div class="info-value" data-status="wifiConnected">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="wifiReconnects">WiFi reconnects</div><div class="info-value" data-status="wifiReconnects">—</div></div>
</div></section>
<section class="card"><h2 class="card-title" data-i18n="uartDiagnostics">FlexiHAL UART</h2><div class="info-grid">
<div class="info-tile"><div class="info-label" data-i18n="uartInitialized">UART initialized</div><div class="info-value" data-status="uartInitialized">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartMode">Mode</div><div class="info-value" data-i18n="receiveOnly">Receive only</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartRxPin">UART RX pin</div><div class="info-value" data-status="uartRxPin">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="baudRate">Baud rate</div><div class="info-value"><span data-status="uartBaud">—</span> baud</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartBytesReceived">Bytes received</div><div class="info-value" data-status="uartBytesReceived">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartBytesPerSecond">Receive rate</div><div class="info-value" data-status="uartBytesPerSecond">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartValidStatuses">Valid status messages</div><div class="info-value" data-status="uartValidStatuses">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartInvalidStatuses">Invalid status messages</div><div class="info-value" data-status="uartInvalidStatuses">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartLastByte">Last byte received</div><div class="info-value" data-status="uartLastByteAgeMs">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartLastValidStatus">Last valid status</div><div class="info-value" data-status="uartLastValidStatusAgeMs">—</div></div>
</div><p class="section-note" style="margin-top:12px" data-i18n="uartDiagnosticsNote">UART input is captured passively before the status parser.</p></section>
<section class="card"><h2 class="card-title" data-i18n="gpio4HardwareDiagnostics">GPIO4 hardware state</h2><div class="info-grid">
<div class="info-tile"><div class="info-label" data-i18n="uartHardwareState">UART initialization check</div><div class="info-value" data-status="uartHardwareState">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4LogicLevel">GPIO4 sampled level</div><div class="info-value" data-status="gpio4LogicLevel">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4InputEnabled">Input enabled</div><div class="info-value" data-status="gpio4InputEnabled">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4GpioOutputEnable">GPIO output enable</div><div class="info-value" data-status="gpio4GpioOutputEnable">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4EffectiveOutputEnable">Effective output enable</div><div class="info-value" data-status="gpio4EffectiveOutputEnable">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4MayDriveLine">Can GPIO4 drive the line?</div><div class="info-value" data-status="gpio4MayDriveLine">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4OutputMode">Output mode</div><div class="info-value" data-status="gpio4OutputMode">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4PullUp">Pull-up</div><div class="info-value" data-status="gpio4PullUp">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4PullDown">Pull-down</div><div class="info-value" data-status="gpio4PullDown">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4IoMuxFunction">IO-MUX selection</div><div class="info-value" data-status="gpio4IoMuxFunction">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4MatrixInput">UART1 RX matrix input</div><div class="info-value"><span data-status="gpio4MatrixInputEnabled">—</span> · GPIO <span data-status="gpio4MatrixInputPin">—</span> · <span data-i18n="inverted">inverted</span> <span data-status="gpio4MatrixInputInverted">—</span> · <span data-status="gpio4UartRxRouted">—</span></div></div>
<div class="info-tile"><div class="info-label" data-i18n="gpio4MatrixOutput">GPIO4 output matrix</div><div class="info-value"><span data-i18n="signal">Signal</span> <span data-status="gpio4MatrixOutputSignal">—</span> · OEN SEL <span data-status="gpio4PeripheralOenSelected">—</span> · OEN INV <span data-status="gpio4OenInverted">—</span></div></div>
<div class="info-tile"><div class="info-label" data-i18n="uart55Bytes">0x55 bytes</div><div class="info-value" data-status="uart55Bytes">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uart55Runs">0x55 patterns (4+ consecutive)</div><div class="info-value" data-status="uart55Runs">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uart55LongestRun">Longest 0x55 run</div><div class="info-value" data-status="uart55LongestRun">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartBreakErrors">Break errors</div><div class="info-value" data-status="uartBreakErrors">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartBufferFullErrors">RX buffer full</div><div class="info-value" data-status="uartBufferFullErrors">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartFifoOverflowErrors">RX FIFO overflow</div><div class="info-value" data-status="uartFifoOverflowErrors">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartFrameErrors">Frame errors</div><div class="info-value" data-status="uartFrameErrors">—</div></div>
<div class="info-tile"><div class="info-label" data-i18n="uartParityErrors">Parity errors</div><div class="info-value" data-status="uartParityErrors">—</div></div>
</div><h3 data-i18n="rawRegisterValues">Raw register values</h3><div class="info-grid">
<div class="info-tile"><div class="info-label">IO_MUX_GPIO4_REG</div><div class="info-value" data-status="gpio4IoMuxRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_ENABLE_REG</div><div class="info-value" data-status="gpio4EnableRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_OUT_REG</div><div class="info-value" data-status="gpio4OutputRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_IN_REG</div><div class="info-value" data-status="gpio4InputRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_PIN4_REG</div><div class="info-value" data-status="gpio4PadRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_FUNC15_IN_SEL_CFG_REG</div><div class="info-value" data-status="gpio4MatrixInputRaw">—</div></div>
<div class="info-tile"><div class="info-label">GPIO_FUNC4_OUT_SEL_CFG_REG</div><div class="info-value" data-status="gpio4MatrixOutputRaw">—</div></div>
<div class="info-tile"><div class="info-label">UART1 CONF0</div><div class="info-value" data-status="uartConf0Raw">—</div></div>
<div class="info-tile"><div class="info-label">UART1 CLKDIV</div><div class="info-value" data-status="uartClockDividerRaw">—</div></div>
<div class="info-tile"><div class="info-label">UART1 INT_ST</div><div class="info-value" data-status="uartInterruptStatusRaw">—</div></div>
<div class="info-tile"><div class="info-label">UART1 STATUS</div><div class="info-value" data-status="uartStatusRaw">—</div></div>
</div><p class="section-note" data-i18n="gpio4DiagnosticNote">A peripheral-controlled output enable is reported as unknown and treated as potentially active.</p></section>
<section class="card"><h2 class="card-title" data-i18n="uartLiveConsole">UART live console</h2>
<div class="inline-actions"><button id="uartConsoleStart" type="button" data-i18n="uartConsoleStart">Start</button><button id="uartConsoleStop" type="button" disabled data-i18n="uartConsoleStop">Stop</button><button id="uartConsoleClear" type="button" data-i18n="uartConsoleClear">Clear</button><button id="uartConsoleCopy" type="button" data-i18n="uartConsoleCopy">Copy</button>
<label class="uart-console-option"><span data-i18n="uartConsoleDisplay">Display format</span><select id="uartConsoleFormat"><option value="ascii">ASCII</option><option value="hex">HEX</option></select></label><label class="uart-console-option"><input id="uartConsoleAutoscroll" type="checkbox" checked><span data-i18n="uartConsoleAutoscroll">Autoscroll</span></label></div>
<p id="uartConsoleMessage" class="section-note" data-i18n="uartConsoleStopped">Console stopped</p><pre id="uartConsoleOutput" class="uart-console-output" aria-live="polite"></pre></section>
<script>
(()=>{let active=false,busy=false,sequence=0,bytes=[],retryDelay=250;const output=document.getElementById('uartConsoleOutput'),message=document.getElementById('uartConsoleMessage'),start=document.getElementById('uartConsoleStart'),stop=document.getElementById('uartConsoleStop');function trKey(key){return typeof tr==='function'?tr(key):key;}function render(){const mode=document.getElementById('uartConsoleFormat').value;let text='';if(mode==='hex'){for(let i=0;i<bytes.length;i+=16)text+=bytes.slice(i,i+16).map(value=>value.toString(16).padStart(2,'0').toUpperCase()).join(' ')+'\n';}else{text=bytes.map(value=>value>=32&&value<=126?String.fromCharCode(value):'\\x'+value.toString(16).padStart(2,'0').toUpperCase()).join('');}output.textContent=text;if(document.getElementById('uartConsoleAutoscroll').checked)output.scrollTop=output.scrollHeight;}function setActive(value){active=value;start.disabled=value;stop.disabled=!value;message.textContent=trKey(value?'uartConsoleRunning':'uartConsoleStopped');}async function poll(){if(!active||busy)return;busy=true;let nextDelay=250;try{const response=await fetch('/api/diagnostics/uart/live?since='+sequence,{cache:'no-store'});if(!response.ok)throw new Error();const data=await response.json();sequence=Number(data.next)||sequence;retryDelay=250;message.textContent=trKey(data.dropped>0?'uartConsoleDropped':'uartConsoleRunning');const hex=String(data.hex||'');for(let i=0;i+1<hex.length;i+=2)bytes.push(parseInt(hex.slice(i,i+2),16));if(bytes.length>4096)bytes=bytes.slice(-4096);if(hex.length)render();}catch(error){message.textContent=trKey('requestFailedRetrying');nextDelay=retryDelay;retryDelay=Math.min(retryDelay*2,4000);}finally{busy=false;if(active)setTimeout(poll,nextDelay);}}start.addEventListener('click',()=>{retryDelay=250;setActive(true);poll();});stop.addEventListener('click',()=>setActive(false));document.getElementById('uartConsoleClear').addEventListener('click',()=>{bytes=[];output.textContent='';});document.getElementById('uartConsoleFormat').addEventListener('change',render);document.getElementById('uartConsoleAutoscroll').addEventListener('change',render);document.getElementById('uartConsoleCopy').addEventListener('click',async()=>{try{if(navigator.clipboard&&navigator.clipboard.writeText){await navigator.clipboard.writeText(output.textContent);}else{const helper=document.createElement('textarea');helper.value=output.textContent;helper.style.position='fixed';helper.style.opacity='0';document.body.appendChild(helper);helper.select();const copied=document.execCommand('copy');helper.remove();if(!copied)throw new Error();}message.textContent=trKey('uartConsoleCopied');}catch(error){message.textContent=trKey('uartConsoleCopyFailed');}});})();
</script>
)rawliteral";
    html += webStatusTilesScript();
    html += webDocumentEnd();
    return html;
}
