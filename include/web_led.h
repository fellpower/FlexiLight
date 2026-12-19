/** FlexiLight LED configuration and preview page. */
#pragma once
#include <Arduino.h>
#include "web_common.h"
#include "web_strings.h"

inline String buildLedPage()
{
    String html;
    html.reserve(12500);
    html += webDocumentStart("FlexiLight - LED", "led");
    html += R"rawliteral(
<style>[hidden]{display:none!important}</style>
<main>
  <h1 class="page-heading" data-i18n="ledConfiguration">LED configuration</h1>
  <section class="card">
    <h2 class="card-title" data-i18n="globalSettings">Global settings</h2>
    <div class="led-global-grid">
      <div class="field"><label for="ledCount" data-i18n="ledCount">LED count</label><input id="ledCount" type="number" min="1" max="144"></div>
      <div class="field"><label for="brightness" data-i18n="brightness">Brightness</label><input id="brightness" type="number" min="0" max="255"></div>
    </div>
  </section>
  <section class="card">
    <h2 class="card-title" data-i18n="ledStates">Machine states</h2>
    <div id="stateRows"></div>
    <div class="inline-actions"><button id="saveButton" class="primary" type="button" data-i18n="saveSettings">Save settings</button><button id="defaultsButton" type="button" data-i18n="restoreDefaults">Restore defaults</button><span id="dirty" class="unsaved-text" data-i18n="unsavedChanges"></span></div>
    <div id="message" class="message" role="status"></div>
  </section>
</main>
)rawliteral";
    html += "<script src=\"/assets/translations.js\"></script>";
    html += "<script>";
    html += R"rawliteral(
const states=['idle','run','jog','home','hold','door','alarm','tool','check','sleep'];let loaded={};let dirty=false;
function setDirty(v){dirty=v;document.getElementById('dirty').style.display=v?'inline':'none';}
function makeRows(){const root=document.getElementById('stateRows');for(const s of states){const row=document.createElement('div');row.className='led-state-card';row.innerHTML='<div class="state-name"><span class="state-color-dot" id="'+s+'_dot"></span><span data-state-label="'+s+'">'+s.toUpperCase()+'</span></div><div class="field"><label data-i18n="color">Color</label><input class="led-color" id="'+s+'_color" type="color"></div><div class="field"><label data-i18n="effect">Effect</label><select id="'+s+'_effect"><option value="solid" data-i18n="solid">Solid</option><option value="blink" data-i18n="blink">Blink</option><option value="pulse" data-i18n="pulse">Pulse</option><option value="chase" data-i18n="chase">Chase</option><option value="knightRider" data-i18n="knightRider"></option></select></div><div class="field" id="'+s+'_blockField" hidden><label data-i18n="blockLength"></label><input id="'+s+'_blockLength" type="number" min="1" value="8"></div><div class="field" id="'+s+'_tailField" hidden><label data-i18n="tailLength"></label><input id="'+s+'_tailLength" type="number" min="0" value="3"></div><div class="field"><label data-i18n="speedMs">Speed ms</label><input id="'+s+'_speed" type="number" min="1" max="5000"></div><div class="field"><label data-i18n="ledTest">Preview</label><button type="button" data-preview="'+s+'" data-i18n="preview">Preview</button></div>';root.appendChild(row);for(const input of row.querySelectorAll('input,select'))input.addEventListener('input',()=>{setDirty(true);refreshDot(s);refreshBlock(s);});row.querySelector('[data-preview]').addEventListener('click',()=>previewState(s));}}
function refreshBlock(s){const count=Math.max(1,Number(document.getElementById('ledCount').value)||1);const field=document.getElementById(s+'_blockLength');field.max=count;const tail=document.getElementById(s+'_tailLength');tail.max=Math.max(0,Number(field.value)-1);document.getElementById(s+'_tailField').hidden=document.getElementById(s+'_effect').value!=='knightRider';document.getElementById(s+'_blockField').hidden=document.getElementById(s+'_effect').value!=='knightRider';}
const stateLabels={idle:'stateIdle',run:'stateRun',jog:'stateJog',home:'stateHome',hold:'stateHold',door:'stateDoor',alarm:'stateAlarm',tool:'stateTool',check:'stateCheck',sleep:'stateSleep'};
function refreshDot(s){document.getElementById(s+'_dot').style.background=document.getElementById(s+'_color').value;}
function applySettings(d){loaded=d;document.getElementById('ledCount').value=d.ledCount;document.getElementById('ledCount').max=d.maxLedCount;document.getElementById('brightness').value=d.brightness;for(const s of states){const c=d.states[s];document.getElementById(s+'_color').value=c.color;document.getElementById(s+'_effect').value=c.effect;document.getElementById(s+'_speed').value=c.speed;document.getElementById(s+'_blockLength').value=c.blockLength||8;document.getElementById(s+'_tailLength').value=c.tailLength??3;refreshBlock(s);refreshDot(s);}for(const el of document.querySelectorAll('[data-state-label]'))el.textContent=tr(stateLabels[el.dataset.stateLabel]);setDirty(false);}
async function loadSettings(url='/api/settings'){const r=await fetch(url,{cache:'no-store'});if(!r.ok)throw new Error();applySettings(await r.json());}
function bodyFromForm(){const b=new URLSearchParams();b.set('ledCount',document.getElementById('ledCount').value);b.set('brightness',document.getElementById('brightness').value);for(const s of states){b.set(s+'_color',document.getElementById(s+'_color').value);b.set(s+'_effect',document.getElementById(s+'_effect').value);b.set(s+'_speed',document.getElementById(s+'_speed').value);b.set(s+'_blockLength',document.getElementById(s+'_blockLength').value);b.set(s+'_tailLength',document.getElementById(s+'_tailLength').value);}return b;}
async function save(){const r=await fetch('/api/settings/save',{method:'POST',body:bodyFromForm()});const msg=document.getElementById('message');if(!r.ok){msg.textContent=tr(r.status===400?'invalidPins':'saveFailed');return;}const result=await r.json();setDirty(false);msg.textContent=tr(result.restartRequired?'settingsSavedRestart':'settingsSaved');}
async function previewState(s){const b=new URLSearchParams({color:document.getElementById(s+'_color').value,effect:document.getElementById(s+'_effect').value,speed:document.getElementById(s+'_speed').value,blockLength:document.getElementById(s+'_blockLength').value,tailLength:document.getElementById(s+'_tailLength').value});const r=await fetch('/api/settings/preview',{method:'POST',body:b});document.getElementById('message').textContent=tr(r.ok?'previewActive':'requestFailed');}
document.getElementById('saveButton').addEventListener('click',save);document.getElementById('defaultsButton').addEventListener('click',async()=>{try{await loadSettings('/api/settings/defaults');setDirty(true);document.getElementById('message').textContent=tr('defaultsLoaded');}catch(e){document.getElementById('message').textContent=tr('requestFailed');}});
document.getElementById('ledCount').addEventListener('input',()=>{setDirty(true);states.forEach(refreshBlock);});document.getElementById('brightness').addEventListener('input',()=>setDirty(true));
window.addEventListener('beforeunload',e=>{if(dirty){e.preventDefault();e.returnValue='';}});
window.addEventListener('flexilight:languagechange',()=>{for(const el of document.querySelectorAll('[data-state-label]'))el.textContent=tr(stateLabels[el.dataset.stateLabel]);});
fetch('/api/status',{cache:'no-store'}).then(r=>r.json()).then(s=>setLanguage(s.language||'en')).catch(()=>{});makeRows();loadSettings().catch(()=>document.getElementById('message').textContent=tr('requestFailed'));
</script>
)rawliteral";
    html += webDocumentEnd();
    return html;
}
