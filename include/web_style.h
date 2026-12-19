/**
 * ================================================================
 *  FlexiLight
 * ================================================================
 *
 *  File:        web_style.h
 *  Description: Shared responsive web interface styling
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

static const char WEB_STYLE[] PROGMEM = R"rawliteral(

:root{
    --bg:#101316;
    --bg2:#171b20;
    --panel:#1b2026;
    --panel2:#222931;
    --border:#303941;
    --text:#f1f4f7;
    --muted:#a0abb6;
    --blue:#62b5ff;
    --blue2:#328bd8;
    --green:#28e66b;
    --orange:#f6a622;
    --red:#ff5353;
    --state-color:#667085;
}

*{
    box-sizing:border-box
}

html{
    background:var(--bg)
}

body{
    margin:0;
    min-height:100vh;
    font-family:Arial,Helvetica,sans-serif;
    color:var(--text);
    background:linear-gradient(180deg,#171b20 0,#101316 54%,#0c0f12 100%)
}

.container{
    width:calc(100% - 32px);
    max-width:1300px;
    margin:0 auto;
    padding:0 0 30px
}


/* ================================================================
   HEADER
   ================================================================ */

.hero{padding:15px 20px;background:#121619;border:1px solid #29333c;border-top:2px solid #55aaff}

.hero::before{display:none}

.brand-mark{display:grid;grid-template-columns:auto 2px minmax(0,1fr) auto;align-items:center;gap:18px;max-width:1300px;margin:auto}

.logo-flexilight{
    font-size:clamp(27px,4vw,40px);font-weight:900;font-style:italic;line-height:1;text-transform:uppercase;
    color:#fff;
    letter-spacing:5px;
    background:linear-gradient(
        90deg,
        #008cff,
        #00eaff,
        #00ff77,
        #f5ff00,
        #ff8a00,
        #ff0044,
        #f000ff
    );
    -webkit-background-clip:text;
    background-clip:text;
    -webkit-text-fill-color:transparent;
    text-shadow:0 2px 8px rgba(0,0,0,.7)
}

.brand-divider{height:46px;background:linear-gradient(180deg,transparent,#62b5ff,transparent)}
.brand-copy{min-width:0}.product-description{font-size:clamp(11px,1.5vw,14px);font-weight:750;letter-spacing:.12em;color:#dce6ee}.brand-slogan{margin-top:4px;color:#8f9eaa;font-size:13px}

.brand-led-art{display:flex;gap:5px;padding:10px;border:1px solid #2b343c;border-radius:9px;background:#0d1012}.brand-led-art i{display:block;width:8px;height:26px;border-radius:4px;background:#438fd0;box-shadow:0 0 10px #438fd055}.brand-led-art i:nth-child(2){background:#db5e61}.brand-led-art i:nth-child(3){background:#d9b443}.brand-led-art i:nth-child(4){background:#70bd71}.brand-led-art i:nth-child(5){background:#438fd0}.brand-led-art i:nth-child(6){background:#a876d1}


/* ================================================================
   NAVIGATION
   ================================================================ */

.container > .flexi-navigation{
    display:flex;
    flex-flow:row nowrap;
    justify-content:center;
    align-items:center;
    gap:clamp(12px,3vw,42px);
    margin-bottom:12px;
    padding:0 6px;
    min-height:43px;
    background:#171b20;
    border:1px solid var(--border);
    border-top:none
}

.container > .flexi-navigation > a{
    position:relative;
    min-height:42px;
    justify-content:center;padding:10px 9px;
    display:flex;
    align-items:center;
    color:#90a5b8;
    text-decoration:none;
    font-weight:600
}

.container > .flexi-navigation > a:hover{
    color:#eaf6ff;
    background:#202a34
}

.container > .flexi-navigation > a.is-active{
    color:#78c5ff;
    background:linear-gradient(180deg,#1c2731,#192027)
}

.container > .flexi-navigation > a.is-active::after{
    content:"";
    position:absolute;
    left:0;
    right:0;
    bottom:0;
    height:2px;
    background:var(--blue);
    box-shadow:0 0 7px rgba(85,170,255,.35)
}


/* ================================================================
   COMMON
   ================================================================ */

.card{
    margin-bottom:11px;
    padding:15px;
    border:1px solid #2a333c;
    border-radius:9px;
    background:linear-gradient(145deg,#1d2329,#171b20);
    box-shadow:0 4px 14px rgba(0,0,0,.16)
}

.card-title{
    display:flex;
    align-items:center;
    gap:9px;
    margin-bottom:15px;
    font-size:18px;
    font-weight:700
}

.card-icon{
    color:#74d8ff;
    font-size:20px
}

.row{
    display:flex;
    justify-content:space-between;
    align-items:center;
    gap:20px;
    padding:10px 0;
    border-bottom:
        1px solid
        rgba(86,120,150,.18)
}

.row:last-child{
    border-bottom:0
}

.label{
    color:#a9bbca
}

.value{
    font-weight:700;
    text-align:right
}


/* ================================================================
   DASHBOARD
   ================================================================ */

.state-panel{
    display:grid;
    grid-template-columns:160px 1fr;
    align-items:center;
    gap:25px
}

.state-orb{
    width:135px;
    height:135px;
    margin:auto;
    display:flex;
    align-items:center;
    justify-content:center;
    border:
        4px solid
        var(--state-color);
    border-radius:50%;
    background:#07111d;
    box-shadow:
        0 0 8px
        var(--state-color),
        inset 0 0 22px
        rgba(0,0,0,.75)
}

.state-orb-inner{
    width:100%;
    padding:0 8px;
    text-align:center
}

.state-orb-symbol{
    font-size:28px
}

.state-orb-name{
    margin-top:8px;
    font-size:12px;
    font-weight:800;
    line-height:1.15;
    letter-spacing:-.2px;
    overflow-wrap:anywhere
}

.state-info{
    display:grid;
    grid-template-columns:22px 1fr;
    column-gap:12px;
    align-items:start
}

.state-dot{
    width:17px;
    height:17px;
    margin-top:7px;
    border-radius:50%;
    background:var(--state-color);
    box-shadow:
        0 0 13px
        var(--state-color)
}

.state-text{
    min-width:0
}

.state-big{
    font-size:28px;
    font-weight:800;
    line-height:1.15
}

.state-description{
    margin-top:8px;
    color:#9db2c5
}

.dashboard-grid{
    display:grid;
    grid-template-columns:
        repeat(2,minmax(0,1fr));
    gap:17px
}

.metric{
    margin-top:10px;
    padding:14px;
    border:1px solid #18334e;
    border-radius:9px;
    background:#06121f
}

.metric-label{
    color:#9aafc1;
    font-size:13px
}

.metric-value{
    margin-top:5px;
    font-size:21px;
    font-weight:800
}


/* ================================================================
   SETTINGS
   ================================================================ */

.settings-grid{
    display:grid;
    grid-template-columns:
        105px
        80px
        135px
        115px
        100px;
    gap:9px;
    align-items:center
}

.settings-head{
    padding-bottom:7px;
    color:#8297aa;
    font-size:12px
}

.settings-row{
    padding:9px 0;
    border-top:
        1px solid
        rgba(90,120,150,.18)
}

.state-name{
    display:flex;
    align-items:center;
    gap:8px;
    font-weight:700
}

.state-color-dot{
    width:11px;
    height:11px;
    flex:0 0 auto;
    border-radius:50%
}

.global-grid,
.system-grid{
    display:grid;
    grid-template-columns:1fr 160px;
    gap:12px;
    align-items:center
}

.mobile-field-label{
    display:none
}

input,
select,
button{
    font:inherit
}

input[type=number],
select{
    width:100%;
    min-height:38px;
    padding:8px;
    border:1px solid #2d4b66;
    border-radius:6px;
    background:#071521;
    color:#edf7ff
}

input[type=color]{
    width:55px;
    height:35px;
    padding:2px;
    border:1px solid #2d4b66;
    border-radius:6px;
    background:#071521
}

button{
    min-height:38px;
    padding:8px 13px;
    border:1px solid #335875;
    border-radius:7px;
    background:#112b42;
    color:#e8f7ff;
    cursor:pointer
}

button:hover{
    background:#173c5d
}

.primary{
    background:#007ccc;
    border-color:#14a8ff
}

.primary:hover{
    background:#0799ef
}

.primary.unsaved{
    background:#b66d00;
    border-color:#ffb23a
}

.danger{
    background:#422126;
    border-color:#814048
}

.actions{
    display:flex;
    align-items:center;
    flex-wrap:wrap;
    gap:10px;
    margin-top:20px
}

.unsaved-text{
    display:none;
    color:#ffb638;
    font-weight:700
}

.message{
    min-height:20px;
    margin-top:12px;
    color:#61dc89
}


/* ================================================================
   FOOTER
   ================================================================ */

.footer{
    display:flex;
    align-items:center;
    justify-content:space-between;
    flex-wrap:wrap;
    gap:10px 16px;
    margin-top:22px;
    padding:14px 12px;
    border:0;
    border-top:1px solid #303b45;
    border-radius:0 0 8px 8px;
    background:#14191e;
    color:#a5b2bd;
    font-size:12px
}

.footer-meta{display:flex;align-items:center;flex-wrap:wrap;gap:0 6px;line-height:1.8}

.footer a{
    color:#91bfe0;
    text-decoration:none
}

.footer a:hover{
    color:#66baff
}

.footer-language{display:flex;align-items:center;gap:4px;padding:3px;border:1px solid #34414c;border-radius:8px;background:#0e1216}
.footer-language .language-chip{min-height:30px;padding:4px 10px;border:1px solid transparent;border-radius:5px;background:transparent;color:#bdc9d2;font-size:11px;font-weight:750;letter-spacing:.04em;cursor:pointer}
.footer-language .language-chip:hover,.footer-language .language-chip:focus-visible{border-color:#426682;color:#e8f5ff;outline:none}
.footer-language .language-chip.is-active{border-color:#426986;background:#1a2b37;color:#8bcaff}
.footer-language-message{flex-basis:100%;color:#ffb7a8;text-align:right;font-size:11px}
.footer-language-message:empty{display:none}

.cooling-grid{align-items:center}
.cooling-range{display:flex;align-items:center;gap:12px;min-width:0}
.cooling-range input[type=range]{width:100%;accent-color:var(--blue)}
.cooling-range output{min-width:42px;color:var(--text);text-align:right;font-variant-numeric:tabular-nums}
.cooling-number{display:flex;align-items:center;gap:9px;max-width:210px}
.cooling-number input{width:100%;min-width:90px}
.cooling-number span{color:var(--muted)}
.cooling-actions{margin-top:16px}
.cooling-section-heading{display:flex;align-items:center;justify-content:space-between;gap:14px;margin-bottom:14px}
.cooling-section-heading .card-title{margin:0}
.cooling-sensor-list{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(100%,340px),1fr));gap:12px}
.cooling-sensor-card{min-width:0;padding:16px;border:1px solid var(--border);border-radius:12px;background:rgba(255,255,255,.025)}
.cooling-sensor-card.is-driving{border-color:var(--blue);box-shadow:inset 3px 0 0 var(--blue)}
.cooling-sensor-top,.cooling-sensor-bottom,.cooling-sensor-rom,.cooling-discovered-row{display:flex;align-items:center;justify-content:space-between;gap:10px}
.cooling-sensor-name{width:min(100%,230px);font-weight:600}
.cooling-sensor-state{font-size:.85rem;color:var(--muted);text-align:right}
.cooling-sensor-state.is-error{color:var(--red,#ff5a63)}
.cooling-sensor-reading{display:grid;grid-template-columns:1fr 1fr;gap:12px;margin:16px 0}
.cooling-sensor-reading>div{display:grid;gap:6px;align-content:start}
.cooling-sensor-reading strong{font-size:1.3rem;font-variant-numeric:tabular-nums}
.cooling-sensor-reading strong.is-warm{color:#f4a340}
.cooling-sensor-reading strong.is-hot{color:var(--red,#ff5a63)}
.cooling-sensor-rom{justify-content:flex-start;align-items:flex-start;flex-wrap:wrap;margin-bottom:14px}
.cooling-sensor-rom code{font-size:.82rem;overflow-wrap:anywhere;color:var(--text)}
.cooling-sensor-bottom{border-top:1px solid var(--border);padding-top:12px}
.cooling-sensor-bottom>span{font-size:.88rem;color:var(--muted)}
.cooling-sensor-bottom>div{display:flex;gap:8px;flex-wrap:wrap;justify-content:flex-end}
.cooling-sensor-bottom button,.cooling-discovered-row button{min-height:38px}
.danger-button{border-color:rgba(255,90,99,.4);color:var(--red,#ff7078)}
.cooling-discovered-heading{margin:20px 0 8px;font-weight:600;color:var(--muted)}
.cooling-discovered-list{display:grid;gap:8px}
.cooling-discovered-row{padding:9px 12px;border:1px solid var(--border);border-radius:9px}
.cooling-discovered-row code{overflow-wrap:anywhere}
.cooling-empty{padding:14px;border:1px dashed var(--border);border-radius:9px;color:var(--muted)}
.cooling-empty.is-error{color:var(--red,#ff5a63);border-color:rgba(255,90,99,.45)}
.firmware-update-form{display:grid;gap:12px;margin-top:14px}
.firmware-file-picker{display:flex;align-items:center;gap:12px;max-width:100%;padding:10px 12px;border:1px solid var(--border);border-radius:10px;background:var(--surface);color:var(--text);cursor:pointer}
.firmware-file-picker span:first-child{color:var(--blue);font-weight:600}
.firmware-file-picker span:last-of-type{min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;color:var(--muted)}
.firmware-file-picker input[type=file]{position:absolute;width:1px;height:1px;padding:0;overflow:hidden;clip:rect(0,0,0,0);white-space:nowrap;clip-path:inset(50%);border:0}
.firmware-file-picker:focus-within{outline:2px solid var(--blue);outline-offset:2px}
.firmware-update-form progress{width:100%;height:12px;accent-color:var(--blue)}
.firmware-confirm-dialog{width:min(480px,calc(100% - 28px));max-width:calc(100% - 28px);padding:0;border:1px solid #34414d;border-radius:12px;background:var(--panel);color:var(--text);box-shadow:0 18px 60px #0009}
.firmware-confirm-dialog::backdrop{background:rgba(5,8,11,.78);backdrop-filter:blur(3px)}
.firmware-confirm-card{padding:22px}
.firmware-confirm-card h3{margin:0 0 10px;font-size:19px}
.firmware-confirm-card .section-note{margin-bottom:20px;line-height:1.55}
.firmware-confirm-actions{display:flex;justify-content:flex-end;flex-wrap:wrap;gap:10px}


/* ================================================================
   TABLET / PHONE
   ================================================================ */

@media(max-width:760px){

    .container{
        width:calc(100% - 24px);
        max-width:1300px;
        padding-bottom:20px
    }

    .hero{padding:17px 14px}
    .brand-mark{gap:14px}

    .logo-flexilight{
        letter-spacing:
            clamp(2px,1.4vw,5px)
    }

    .product-description{font-size:11px;line-height:1.5;letter-spacing:.08em}
    .brand-slogan{font-size:13px}
    .brand-led-art{gap:3px;padding:7px}.brand-led-art i{width:6px;height:20px}
    .container > .flexi-navigation{gap:clamp(8px,2vw,18px)}
    .container > .flexi-navigation > a{padding:9px 5px;font-size:13px}

    .card{
        padding:16px
    }

    .state-panel{
        grid-template-columns:1fr;
        gap:18px;
        text-align:center
    }

    .state-orb{
        width:120px;
        height:120px
    }

    .state-info{
        grid-template-columns:
            20px
            minmax(0,auto);
        justify-content:center;
        text-align:left
    }

    .state-big{
        font-size:
            clamp(22px,7vw,28px);
        overflow-wrap:anywhere
    }

    .dashboard-grid{
        grid-template-columns:1fr
    }

    .row{
        gap:12px
    }

    .value{
        overflow-wrap:anywhere
    }

    .global-grid,
    .system-grid{
        grid-template-columns:1fr;
        gap:7px
    }

    .global-grid input,
    .system-grid select{
        min-height:46px;
        margin-bottom:8px
    }

    .settings-head{
        display:none
    }

    .settings-grid.settings-row{
        display:grid;
        grid-template-columns:1fr 1fr;
        gap:12px;
        margin:0 0 12px;
        padding:16px;
        border:1px solid #1f3852;
        border-radius:10px;
        background:#081827
    }

    .settings-row .state-name{
        grid-column:1/-1;
        padding-bottom:8px;
        border-bottom:
            1px solid
            rgba(90,120,150,.25);
        font-size:18px
    }

    .settings-row>div{
        min-width:0
    }

    .mobile-field-label{
        display:block;
        margin-bottom:5px;
        color:#8297aa;
        font-size:11px;
        font-weight:700;
        text-transform:uppercase;
        letter-spacing:.7px
    }

    input[type=number],
    select,
    button{
        min-height:46px;
        font-size:16px
    }

    input[type=color]{
        width:100%;
        height:46px
    }

    .preview-cell button{
        width:100%
    }

    .actions{
        display:grid;
        grid-template-columns:1fr 1fr;
        gap:10px
    }

    .actions button{
        width:100%
    }

    .unsaved-text{
        grid-column:1/-1;
        text-align:center
    }
}

@media(max-width:430px){

    .container{
        width:calc(100% - 14px);
        max-width:1300px
    }

    .hero{
        padding-left:10px;
        padding-right:10px
    }

    .brand-mark{grid-template-columns:minmax(0,1fr) auto;grid-template-rows:auto auto;gap:8px 10px}
    .brand-divider{display:none}
    .brand-led-art{display:flex;grid-column:2;grid-row:1;gap:3px;padding:6px}
    .brand-led-art i{width:5px;height:18px}
    .brand-copy{grid-column:1/-1;grid-row:2}
    .logo-flexilight{font-size:clamp(20px,6vw,24px);letter-spacing:clamp(0px,.25vw,1px);white-space:nowrap}
    .product-description{font-size:10px;letter-spacing:.06em;line-height:1.4}
    .brand-slogan{font-size:12px;margin-top:4px}

    .settings-grid.settings-row{
        grid-template-columns:1fr
    }

    .settings-row .state-name{
        grid-column:1
    }

    .actions{
        grid-template-columns:1fr
    }

    .unsaved-text{
        grid-column:1
    }

    .footer{
        justify-content:center;
        text-align:center;
        line-height:1.8
    }
    .footer-meta{justify-content:center}
    .footer-language-message{text-align:center}
}

.page-heading{margin:0 0 10px;font-size:18px;font-weight:750;letter-spacing:.01em;color:#e9f3fc}
.muted{color:var(--muted)}
.status-hero{padding:20px 24px;border:1px solid #303b45;border-left:2px solid var(--blue);border-radius:10px;background:linear-gradient(110deg,#1d242b,#171b20 70%);box-shadow:0 4px 14px #0003}
.status-label{color:#9bb4c9;font-size:11px;font-weight:700;letter-spacing:.13em;text-transform:uppercase}
.status-main{display:flex;align-items:center;gap:23px;margin:15px 4px 20px}
.status-orb{position:relative;display:grid;place-items:center;width:112px;height:112px;flex:0 0 112px;border:2px solid var(--state-color);border-radius:50%;background:radial-gradient(circle at 32% 27%,rgba(255,255,255,.18),transparent 39%),var(--state-color);box-shadow:0 0 14px color-mix(in srgb,var(--state-color) 28%,transparent),inset 0 -12px 22px rgba(0,0,0,.32)}
.status-orb span{width:71%;height:71%;border:1px solid rgba(255,255,255,.14);border-radius:50%;box-shadow:inset 0 2px 7px rgba(255,255,255,.12),0 3px 12px rgba(0,0,0,.15)}
.status-copy{min-width:0}
.status-value{color:var(--state-color);font-size:clamp(30px,3.2vw,40px);font-weight:800;line-height:1.08;overflow-wrap:anywhere}
.status-description{margin-top:7px;color:var(--muted);font-size:14px}
.led-preview{display:flex;gap:5px;width:100%;margin:0;padding:13px;border:1px solid #29333c;border-radius:9px;background:#0b0e11;box-shadow:inset 0 2px 8px rgba(0,0,0,.38)}
.led-preview i{height:17px;flex:1;min-width:0;border-radius:5px;background:var(--preview-color,#343b43);box-shadow:0 0 7px color-mix(in srgb,var(--preview-color,#343b43) 27%,transparent)}
.preview-section{margin-top:22px;padding:0 2px}
.preview-section .card-title{margin:0 0 8px;color:#dce6ee;font-size:17px}
.quick-states{display:flex;flex-wrap:wrap;gap:9px}
.quick-state{display:inline-flex;align-items:center;justify-content:center;min-height:38px;padding:6px 12px;border:1px solid #303a43;border-radius:999px;background:#191e23;color:#dce5ed;font-size:12px;font-weight:650;white-space:nowrap;cursor:pointer;transition:border-color .15s,background-color .15s,color .15s}
.quick-state:hover,.quick-state:focus-visible,.quick-state.selected{border-color:#4a9de1;background:#202a33;color:#fff;outline:none}
.quick-state-dot{display:inline-block;width:8px;height:8px;margin-right:8px;border-radius:50%;background:var(--state-color,#637180);box-shadow:0 0 6px color-mix(in srgb,var(--state-color,#637180) 32%,transparent)}
.info-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:10px}
.info-tile{padding:14px;border:1px solid #303941;border-radius:9px;background:#171b20;min-width:0}
.info-label{color:var(--muted);font-size:12px}.info-value{margin-top:6px;font-size:16px;font-weight:700;overflow-wrap:anywhere}
.led-state-card{display:grid;grid-template-columns:minmax(90px,1fr) minmax(105px,1fr) minmax(110px,1fr) minmax(90px,.8fr) minmax(92px,.8fr);align-items:center;gap:10px;padding:12px 0;border-top:1px solid #303941}
.led-state-card .state-name{font-size:14px}.led-global-grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px}
.field{display:grid;gap:7px;min-width:0}.field label{color:var(--muted);font-size:12px;font-weight:650}.field input,.field select{width:100%;min-width:0}
.led-color{width:100%;height:42px;padding:3px;border:1px solid #39444e;border-radius:7px;background:#121619}
.section-note{margin:0 0 15px;color:var(--muted);line-height:1.5}
.inline-actions{display:flex;flex-wrap:wrap;gap:10px;margin-top:16px}
.uart-console-option{display:inline-flex;align-items:center;gap:8px;color:var(--muted);font-size:13px}
.uart-console-option select{min-width:100px}
.uart-console-output{min-height:180px;max-height:420px;overflow:auto;margin:12px 0 0;padding:12px;border:1px solid #303941;border-radius:9px;background:#0b0e11;color:#b9d8ee;font:12px/1.5 ui-monospace,SFMono-Regular,Consolas,monospace;white-space:pre-wrap;overflow-wrap:anywhere}
@media(max-width:760px){.status-hero{padding:17px}.status-main{gap:18px;margin:13px 2px 16px}.status-orb{width:92px;height:92px;flex-basis:92px}.led-preview{padding:11px}.info-grid{grid-template-columns:1fr 1fr}.led-global-grid{grid-template-columns:1fr 1fr}.led-state-card{grid-template-columns:1fr 1fr;gap:11px;padding:15px;border:1px solid #303941;border-radius:10px;background:#171b20;margin-bottom:10px}.led-state-card .state-name{grid-column:1/-1;border-bottom:1px solid #303941;padding-bottom:8px}.led-state-card button{width:100%}}
@media(max-width:560px){.container > .flexi-navigation{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:0;padding:4px}.container > .flexi-navigation > a{min-height:42px;padding:8px 2px;font-size:12px}.status-main{gap:14px}.status-orb{width:78px;height:78px;flex-basis:78px}.status-value{font-size:clamp(25px,7vw,32px)}.status-description{font-size:12px}.led-preview{gap:4px;padding:9px}.led-preview i{height:14px}.quick-state{min-height:40px;padding-inline:10px}.quick-states{gap:7px}.inline-actions{display:grid;grid-template-columns:1fr}.inline-actions button{width:100%}}

@media(max-width:560px){.container > .flexi-navigation{width:100%;min-width:0}.container > .flexi-navigation > a{min-width:0;text-align:center;white-space:normal;overflow-wrap:anywhere;line-height:1.2}}

@media(max-width:560px){.firmware-confirm-card{padding:18px}.firmware-confirm-actions{display:grid;grid-template-columns:1fr}.firmware-confirm-actions button{width:100%}}

@media(max-width:560px){.cooling-grid{grid-template-columns:1fr;gap:8px}.cooling-grid label{margin-top:8px}.cooling-number{max-width:none}.cooling-actions button{width:100%}.cooling-section-heading{align-items:stretch;flex-direction:column}.cooling-section-heading button{width:100%}.cooling-sensor-bottom{align-items:stretch;flex-direction:column}.cooling-sensor-bottom>div button{flex:1}.cooling-sensor-state{text-align:left}}
@media(max-width:430px){.status-hero{padding:13px}.status-main{align-items:center;margin:12px 0 15px}.status-orb{width:70px;height:70px;flex-basis:70px}.status-value{font-size:clamp(23px,7vw,29px)}.led-preview{gap:3px;padding:8px}.led-preview i{height:12px}.quick-states{gap:7px}}


)rawliteral";
