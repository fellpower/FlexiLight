/**
 * FlexiLight dashboard: machine state, strip preview and safe LED preview controls.
 */
#pragma once

#include <Arduino.h>
#include "web_common.h"
#include "web_strings.h"

inline String buildDashboardPage()
{
    String html;
    html.reserve(9500);
    html += webDocumentStart("FlexiLight", "dashboard");
    html += R"rawliteral(
<main>
  <h1 class="page-heading" data-i18n="dashboard">Dashboard</h1>
  <section class="status-hero" aria-live="polite">
    <div class="status-label" data-i18n="machineState">Machine state</div>
    <div class="status-main">
      <div id="statusOrb" class="status-orb" aria-hidden="true"><span></span></div>
      <div class="status-copy">
        <div id="machineState" class="status-value">UNKNOWN</div>
        <div id="stateDescription" class="status-description">Waiting for grblHAL status...</div>
      </div>
    </div>
    <div id="ledPreview" class="led-preview" aria-label="LED preview" data-i18n-aria="ledPreview"></div>
  </section>
  <section class="preview-section">
    <h2 class="card-title" data-i18n="quickPreview">Quick state preview</h2>
    <p class="section-note" data-i18n="previewHint">Preview a saved LED state for five seconds. The machine state is not changed.</p>
    <div id="quickStates" class="quick-states"></div>
    <div id="previewMessage" class="message" role="status"></div>
  </section>
</main>
)rawliteral";
    html += "<script src=\"/assets/translations.js\"></script>";
    html += "<script>";
    html += R"rawliteral(
const states=['idle','run','jog','home','hold','door','alarm','tool','check','sleep'];
const labels={idle:'stateIdle',run:'stateRun',jog:'stateJog',home:'stateHome',hold:'stateHold',door:'stateDoor',alarm:'stateAlarm',tool:'stateTool',check:'stateCheck',sleep:'stateSleep'};
let saved={}; let selected=''; let previewTimer=0; let liveColor='#343b43';
function stateKey(s){return s==='DISCONNECTED'?'dashboardDisconnected':(labels[s.toLowerCase()]||'stateUnknown');}
function renderStrip(color){const strip=document.getElementById('ledPreview');const nextColor=color||'#343b43';if(strip.dataset.renderedColor===nextColor&&strip.children.length===24)return;strip.style.setProperty('--preview-color',nextColor);strip.dataset.renderedColor=nextColor;strip.replaceChildren();for(let i=0;i<24;i++){const led=document.createElement('i');led.style.opacity=(.62+(i%4)*.1).toFixed(2);strip.appendChild(led);}}
function renderQuick(){const root=document.getElementById('quickStates');for(const state of states){const cfg=saved[state]||{color:'#667085'};let b=root.querySelector('[data-state="'+state+'"][data-quick-state]');if(!b){b=document.createElement('button');b.className='quick-state';b.type='button';b.dataset.state=state;b.dataset.quickState='true';const dot=document.createElement('span');dot.className='quick-state-dot';const label=document.createElement('span');label.dataset.i18n=labels[state];b.append(dot,label);b.addEventListener('click',()=>previewState(state));root.appendChild(b);}const selectedNow=selected===state;if(b.classList.contains('selected')!==selectedNow)b.classList.toggle('selected',selectedNow);const dot=b.querySelector('.quick-state-dot');const color=cfg.color||'#667085';if(dot.dataset.color!==color){dot.style.background=color;dot.style.setProperty('--state-color',color);dot.dataset.color=color;}const label=b.querySelector('[data-i18n]');const text=tr(labels[state]);if(label.textContent!==text)label.textContent=text;}}
async function previewState(state){const cfg=saved[state];const body=new URLSearchParams({color:cfg.color,effect:cfg.effect,speed:String(cfg.speed),blockLength:String(cfg.blockLength||8),tailLength:String(cfg.tailLength??3)});try{const r=await fetch('/api/settings/preview',{method:'POST',body});if(!r.ok)throw new Error();selected=state;document.documentElement.style.setProperty('--state-color',cfg.color);renderStrip(cfg.color);renderQuick();document.getElementById('previewMessage').textContent=tr('previewActive');clearTimeout(previewTimer);previewTimer=setTimeout(()=>{selected='';document.documentElement.style.setProperty('--state-color',liveColor);renderStrip(liveColor);renderQuick();document.getElementById('previewMessage').textContent='';},5000);}catch(e){document.getElementById('previewMessage').textContent=tr('requestFailed');}}
async function refresh(){try{const [sr,cr]=await Promise.all([fetch('/api/status',{cache:'no-store'}),fetch('/api/settings',{cache:'no-store'})]);const status=await sr.json();const settings=await cr.json();setLanguage(status.language||settings.language||'en');liveColor=status.stateColor||'#667085';if(!selected&&document.documentElement.style.getPropertyValue('--state-color')!==liveColor)document.documentElement.style.setProperty('--state-color',liveColor);const stateText=tr(stateKey(status.state||'UNKNOWN'));const description=tr((status.state==='IDLE'?'machineReady':status.state==='RUN'?'programRunning':status.state==='ALARM'?'alarmCondition':'waitingStatus'));const stateElement=document.getElementById('machineState');const descriptionElement=document.getElementById('stateDescription');if(stateElement.textContent!==stateText)stateElement.textContent=stateText;if(descriptionElement.textContent!==description)descriptionElement.textContent=description;saved=settings.states||{};if(!selected)renderStrip(liveColor);renderQuick();}catch(e){const descriptionElement=document.getElementById('stateDescription');const failedText=tr('requestFailed');if(descriptionElement.textContent!==failedText)descriptionElement.textContent=failedText;}}
window.addEventListener('flexilight:languagechange', refresh);
refresh();setInterval(refresh,2000);
</script>
)rawliteral";
    html += webDocumentEnd();
    return html;
}
