#include "version.h"

const char html_stpro[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no, viewport-fit=cover">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="STPro )rawliteral" STPRO_VERSION R"rawliteral(">
<meta name="mobile-web-app-capable" content="yes">
<meta name="theme-color" content="#0a0a0a">
<title>SoundTouch Pro )rawliteral" STPRO_VERSION R"rawliteral(</title>
<link rel="apple-touch-icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Crect width='100' height='100' rx='20' fill='%23000000'/%3E%3Cpath d='M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z' fill='%23FFE600'/%3E%3C/svg%3E">
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Crect width='100' height='100' rx='20' fill='%23000000'/%3E%3Cpath d='M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z' fill='%23FFE600'/%3E%3C/svg%3E">
<style>
*{box-sizing:border-box;-webkit-touch-callout:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent;}
body{background:#0a0a0a;color:#888;font-family:monospace;margin:0;padding:20px;display:flex;flex-direction:column;align-items:center;overflow-x:hidden;-webkit-touch-callout:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent;}
input,textarea{-webkit-user-select:text;user-select:text;}
button,input,select,.preset-btn,.source-btn,.pb-btn,.zone-item{touch-action:manipulation;-webkit-touch-callout:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent;}
.header{width:100%;max-width:400px;display:flex;justify-content:space-between;align-items:center;margin-bottom:15px;}
.header h1{font-size:18px;color:#ff3344;letter-spacing:3px;text-shadow:0 0 7px rgba(255,51,68,0.4);font-weight:bold;}
.speaker-selector{width:100%;max-width:400px;padding:12px 40px 12px 40px;background-color:#000;color:#0f0;border:1px solid #222;border-radius:4px;text-align:center;text-align-last:center;margin-bottom:20px;text-transform:uppercase;outline:none;cursor:pointer;-webkit-appearance:none;-moz-appearance:none;appearance:none;background-image:url("data:image/svg+xml;utf8,<svg xmlns='http://www.w3.org/2000/svg' width='14' height='9' viewBox='0 0 14 9'><path d='M1 1l6 6 6-6' fill='none' stroke='%2300ff66' stroke-width='2'/></svg>");background-repeat:no-repeat;background-position:right 14px center;background-size:14px 9px;}
.speaker-selector:focus{border-color:#0f0;}
.grid-presets{display:grid;grid-template-columns:repeat(6,1fr);gap:5px;width:100%;max-width:400px;margin-bottom:20px;}
.preset-btn{background:#000;border:1px solid #222;color:#0f0;padding:10px 0;cursor:pointer;transition:0.1s;}
.preset-btn:active{background:#0f0;color:#000;}.preset-btn:disabled{opacity:0.2;cursor:not-allowed;border-color:#333;color:#555;}
.now-playing{width:100%;max-width:400px;background:#000;border:1px solid #222;padding:15px;display:flex;flex-direction:column;border-radius:4px;}
.np-top-row{display:flex;align-items:center;gap:15px;width:100%;}.np-art{width:55px;height:55px;border-radius:4px;display:none;border:1px solid #333;object-fit:cover;}
.np-station{color:#00aaff;font-size:10px;text-transform:uppercase;letter-spacing:1px;margin-bottom:2px;}
.np-track{color:#fff;font-weight:bold;font-size:14px;margin-bottom:4px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;}
.np-artist{color:#0f0;font-size:11px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;transition:0.3s;}
.np-extra{color:#ff8800;font-size:10px;margin-top:4px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-transform:uppercase;font-weight:bold;}
.playback-controls{display:flex;justify-content:center;align-items:center;gap:20px;width:100%;max-width:400px;margin:20px 0;}
.pb-btn{background:none;border:none;color:#555;font-size:24px;cursor:pointer;transition:color 0.25s,transform 0.2s,text-shadow 0.25s;}.pb-btn:active{color:#0f0;transform:scale(1.15);text-shadow:0 0 10px #0f0;}.pb-btn.pb-pressed{color:#00ff66!important;text-shadow:0 0 14px #00ff66,0 0 28px rgba(0,255,102,0.8)!important;transform:scale(1.22)!important;}.pb-btn:disabled{opacity:0.2;cursor:not-allowed;color:#555!important;}
.btn-shuffle{font-size:13px;border:1px solid #333;border-radius:4px;padding:6px 10px;transition:0.2s;color:#555;background:#000;font-weight:bold;}
.btn-shuffle.active{background:#0f0;color:#000;border-color:#0f0;}.btn-shuffle:disabled{opacity:0.2;cursor:not-allowed;}
.grid-sources{display:flex;justify-content:space-between;width:100%;max-width:400px;margin:25px 0;border-top:1px solid #222;border-bottom:1px solid #222;padding:15px 0;}
.source-btn{background:#000;border:1px solid #222;border-radius:4px;width:50px;height:50px;color:#888;font-size:16px;font-family:monospace;display:flex;justify-content:center;align-items:center;cursor:pointer;transition:0.2s;}
.source-btn:disabled{opacity:0.2;cursor:not-allowed;color:#555;}
.source-btn.active-spt{color:#1db954;border-color:#1db954;box-shadow:0 0 10px rgba(29,185,84,0.5);font-weight:bold;}
.source-btn.active-rad{color:#7fdbff;border-color:#7fdbff;box-shadow:0 0 10px rgba(127,219,255,0.55);font-weight:bold;}
.source-btn.active-bt{color:#4d6bff;border-color:#2b4fd8;background:#0a1240;box-shadow:0 0 10px rgba(43,79,216,0.7);font-weight:bold;}
.source-btn.active-aux{color:#ffaa00;border-color:#ffaa00;box-shadow:0 0 10px rgba(255,170,0,0.5);font-weight:bold;}
.multi-vol-container{width:100%;max-width:400px;margin-bottom:20px;}.vol-row{margin-bottom:15px;}
.vol-label{font-size:10px;color:#0f0;text-transform:uppercase;margin-bottom:5px;text-align:center;letter-spacing:1px;}
.vol-label-group{color:#fff;font-weight:bold;font-size:12px;}.vol-slider-wrap{display:flex;align-items:center;gap:8px;}
.vol-step-btn{background:#000;border:1px solid #222;color:#0f0;font-family:monospace;font-size:15px;font-weight:bold;width:30px;height:30px;border-radius:4px;cursor:display:flex;align-items:center;justify-content:center;user-select:none;flex-shrink:0;}
.vol-step-btn:active{background:#0f0;color:#000;border-color:#0f0;}
input[type=range]{-webkit-appearance:none;flex:1;height:2px;background:#222;outline:none;}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;height:16px;width:16px;background:#0f0;border-radius:0;}
input[type=range]:disabled::-webkit-slider-thumb{background:#555;}
.vol-row input[type=range].vol-armed::-webkit-slider-thumb{background:#fff;box-shadow:0 0 6px #0f0;}
#trackProgress{-webkit-appearance:none;flex:1;height:4px;background:#222;outline:none;cursor:pointer;border-radius:2px;}
#trackProgress::-webkit-slider-thumb{-webkit-appearance:none;width:14px;height:14px;background:#00ff66;border-radius:50%;cursor:pointer;box-shadow:0 0 8px #00ff66,0 0 14px rgba(0,255,102,0.6);transition:transform 0.1s ease;}
#trackProgress::-webkit-slider-thumb:hover,#trackProgress:active::-webkit-slider-thumb{transform:scale(1.25);background:#fff;box-shadow:0 0 12px #00ff66,0 0 20px #00ff66;}
#trackProgress::-moz-range-thumb{width:14px;height:14px;background:#00ff66;border-radius:50%;cursor:pointer;border:none;box-shadow:0 0 8px #00ff66,0 0 14px rgba(0,255,102,0.6);}
@keyframes pulseGear{0%{color:#ffaa00;text-shadow:0 0 5px #ffaa00;transform:scale(1);}50%{color:#ff3344;text-shadow:0 0 15px #ff3344;transform:scale(1.15);}100%{color:#ffaa00;text-shadow:0 0 5px #ffaa00;transform:scale(1);}}
.gear-alert{animation:pulseGear 1.2s infinite ease-in-out !important;}
@keyframes healthGearY{0%,100%{color:#ffcc00;text-shadow:0 0 4px #ffcc00;border-color:#ffcc00;}50%{color:#332200;text-shadow:none;border-color:#332200;}}
@keyframes healthGearR{0%,100%{color:#ff3344;text-shadow:0 0 6px #ff3344;border-color:#ff3344;}50%{color:#330008;text-shadow:none;border-color:#330008;}}
.gear-health-yellow{animation:healthGearY 1.1s infinite ease-in-out;}
.gear-health-red{animation:healthGearR 0.9s infinite ease-in-out;}
@keyframes healthFrameY{0%,100%{border-color:#ffcc00;box-shadow:0 0 10px rgba(255,204,0,0.6);}50%{border-color:#332200;box-shadow:none;}}
@keyframes healthFrameR{0%,100%{border-color:#ff3344;box-shadow:0 0 12px rgba(255,51,68,0.7);}50%{border-color:#330008;box-shadow:none;}}
.telem-blink-yellow{animation:healthFrameY 1.1s infinite ease-in-out;}
.telem-blink-red{animation:healthFrameR 0.9s infinite ease-in-out;}
@keyframes pulseManual{0%,100%{border-color:#ffcc00;box-shadow:0 0 8px rgba(255,204,0,0.3);}50%{border-color:#ff3344;box-shadow:0 0 16px rgba(255,51,68,0.7);}}
.btn-manual-alert{animation:pulseManual 2.2s infinite ease-in-out !important;}
#morrisSignature:hover,#morrisSignature:active,#morrisSignatureCfg:hover,#morrisSignatureCfg:active{color:#ffcc00!important;text-shadow:0 0 10px #ffcc00,0 0 20px #ffaa00;background:#1a1300!important;transform:scale(1.15);}
@keyframes goldShimmer{0%{background-position:0% 50%;}100%{background-position:200% 50%;}}
@keyframes royalPulse{0%,100%{box-shadow:0 0 10px rgba(255,204,0,0.3),0 0 20px rgba(170,102,255,0.2);border-color:#ffcc00;}50%{box-shadow:0 0 22px rgba(255,204,0,0.7),0 0 35px rgba(255,136,0,0.5);border-color:#ff8800;}}
.morris-card{background:linear-gradient(135deg,#1f1300,#2d1a03,#150524);border:1px solid #ffcc00;border-radius:6px;padding:12px;margin-bottom:10px;animation:royalPulse 3s infinite ease-in-out;}
.morris-title{font-size:15px;font-weight:bold;letter-spacing:2px;background:linear-gradient(90deg,#ffcc00,#ffffff,#ff9900,#ffcc00);background-size:200% auto;-webkit-background-clip:text;-webkit-text-fill-color:transparent;animation:goldShimmer 3s linear infinite;display:flex;align-items:center;gap:6px;}
.section-title{width:100%;max-width:400px;font-size:11px;color:#555;margin-bottom:10px;margin-top:20px;text-transform:uppercase;letter-spacing:2px;text-align:center;}
.zone-container{width:100%;max-width:400px;background:#050505;border:1px solid #222;border-radius:4px;padding:20px;margin-bottom:20px;}
.zone-item{width:100%;background:#000;border:1px solid #222;padding:12px;margin-bottom:8px;color:#666;cursor:pointer;display:flex;align-items:center;gap:10px;text-transform:uppercase;font-size:14px;-webkit-touch-callout:none;-webkit-user-select:none;user-select:none;transition:background 0.2s,border-color 0.2s;}
.zone-item.active{border-color:#0f0;color:#fff;}.zone-item span{color:#0f0;font-weight:bold;font-size:18px;}
@keyframes holdProgress{0%{background:#000;border-color:#222;}100%{background:#002611;border-color:#00ff66;box-shadow:0 0 12px rgba(0,255,102,0.5);}}
@keyframes holdUnlink{0%{background:#000;border-color:#0f0;}100%{background:#260505;border-color:#ff4444;box-shadow:0 0 12px rgba(255,68,68,0.5);}}
.zone-item.holding{animation:holdProgress 0.95s linear forwards !important;}
.zone-item.holding-unlink{animation:holdUnlink 0.95s linear forwards !important;}
.settings-modal{position:fixed;top:0;left:0;width:100%;height:100%;background:rgba(0,0,0,0.95);z-index:10000;display:none;flex-direction:column;align-items:center;justify-content:flex-start;padding:15px 10px;overflow-y:auto;overflow-x:hidden;-webkit-overflow-scrolling:touch;box-sizing:border-box;}
.radio-container{background:#0a0a0a;border:1px solid #222;padding:15px;border-radius:8px;width:100%;max-width:440px;display:flex;flex-direction:column;align-items:stretch;margin:auto 0;box-sizing:border-box;flex-shrink:0;}
.modal-hdr{display:flex;justify-content:space-between;align-items:center;width:100%;margin-bottom:12px;border-bottom:1px solid #222;padding-bottom:8px;flex-shrink:0;box-sizing:border-box;}
.radio-list{width:100%;overflow-y:auto;display:flex;flex-direction:column;gap:10px;padding-right:10px;margin-bottom:20px;}
.btn-sleep{width:100%;background:#111;color:#0f0;border:1px solid #0f0;padding:15px;margin-bottom:10px;font-family:monospace;font-size:14px;font-weight:bold;cursor:pointer;border-radius:4px;flex-shrink:0;box-sizing:border-box;}
.btn-sleep:active{background:#0f0;color:#000;}
.btn-set{font-size:14px;font-weight:bold;border:1px solid #333;padding:5px 10px;border-radius:4px;transition:0.3s;color:#555;-webkit-touch-callout:none;-webkit-user-select:none;user-select:none;}
.btn-set.active{color:#ff4444;border-color:#ff4444;text-shadow:0 0 10px #ff4444;box-shadow:0 0 10px rgba(255,68,68,0.3);}
.btn-set.delete{color:#ffcc00;border-color:#ffcc00;text-shadow:0 0 10px #ffcc00;box-shadow:0 0 10px rgba(255,204,0,0.35);}
.spt-wrapper{width:100%;max-width:400px;margin-bottom:25px;}
.spt-btn-tab{width:100%;background:#000;border:1px solid #0f0;color:#0f0;padding:12px;cursor:pointer;font-family:monospace;text-transform:uppercase;letter-spacing:1px;transition:0.1s;border-radius:4px;margin-bottom:10px;}
.spt-btn-tab.active{background:#0f0;color:#000;font-weight:bold;}.spt-btn-tab:disabled{opacity:0.2;cursor:not-allowed;border-color:#555;color:#555;}
.spt-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:12px;width:100%;box-sizing:border-box;}
.spt-card{background:#080808;border:1px solid #222;padding:10px;text-align:center;border-radius:6px;display:flex;flex-direction:column;align-items:center;justify-content:space-between;box-sizing:border-box;height:245px;overflow:hidden;}
.spt-card img, .spt-card .spt-placeholder{width:125px;height:125px;min-width:125px;min-height:125px;max-width:125px;max-height:125px;aspect-ratio:1/1;object-fit:cover;border-radius:4px;border:1px solid #2a2a2a;display:block;flex-shrink:0;margin:0 auto 8px auto;}
.spt-card .spt-placeholder{background:#181818;display:flex;align-items:center;justify-content:center;font-size:28px;color:#555;}
.spt-card p{font-size:11px;color:#fff;line-height:1.3;height:28px;max-height:28px;overflow:hidden;text-overflow:ellipsis;display:-webkit-box;-webkit-line-clamp:2;-webkit-box-orient:vertical;margin:0 0 4px 0;width:100%;word-break:break-word;}
.spt-card .spt-owner{font-size:9px;color:#88bbdd;display:block;height:14px;line-height:14px;margin-bottom:6px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;width:100%;}
.spt-card button{background:#111;color:#0f0;border:1px solid #333;width:100%;padding:7px 0;cursor:pointer;font-family:monospace;font-size:11px;font-weight:bold;border-radius:3px;margin-top:auto;}
.spt-card button:active{background:#0f0;color:#000;}
.search-modal{position:fixed;top:0;left:0;width:100%;height:100%;background:rgba(10,10,10,0.98);z-index:9999;display:none;flex-direction:column;align-items:center;padding:20px;overflow-y:auto;}
.search-header{width:100%;max-width:400px;display:flex;justify-content:space-between;align-items:center;margin-bottom:20px;}
.search-input-wrap{width:100%;max-width:400px;display:flex;gap:10px;margin-bottom:20px;}
.search-input{flex:1;background:#000;border:1px solid #0f0;color:#0f0;padding:12px;font-family:monospace;text-transform:uppercase;outline:none;border-radius:4px;}
.search-btn{background:#0f0;color:#000;border:none;padding:0 20px;font-family:monospace;font-weight:bold;cursor:pointer;border-radius:4px;font-size:16px;}
.search-results{width:100%;max-width:400px;display:flex;flex-direction:column;gap:8px;}
.search-item{background:#000;border:1px solid #222;padding:10px;display:flex;align-items:center;gap:12px;border-radius:4px;}
.search-item img{width:48px;height:48px;min-width:48px;min-height:48px;object-fit:cover;border-radius:4px;border:1px solid #333;flex-shrink:0;}.search-item-info{flex:1;overflow:hidden;}
.search-item-title{color:#fff;font-size:13px;font-weight:bold;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;margin-bottom:4px;}
.search-item-type{color:#0f0;font-size:10px;text-transform:uppercase;white-space:nowrap;overflow:hidden;text-overflow:ellipsis;}
.search-item-btn{background:#111;color:#0f0;border:1px solid #333;padding:12px 15px;cursor:pointer;font-family:monospace;font-size:12px;border-radius:4px;}
.search-item-btn:active{background:#0f0;color:#000;}
.accordion-item{width:100%;border-radius:6px;margin-bottom:8px;overflow:hidden;background:#050505;flex-shrink:0;box-sizing:border-box;}
.accordion-hdr{width:100%;display:flex;justify-content:space-between;align-items:center;padding:12px 14px;cursor:pointer;font-weight:bold;font-size:11px;letter-spacing:1px;user-select:none;background:#0c0c0c;border:none;font-family:monospace;box-sizing:border-box;flex-shrink:0;}
.accordion-hdr:active{filter:brightness(1.3);}.accordion-body{padding:12px;display:none;width:100%;box-sizing:border-box;flex-shrink:0;}.acc-arrow{font-size:10px;}
</style>
</head>
<body>
<div class="header">
<button id="btnGear" class="pb-btn" style="font-size:18px;" onclick="openSettings()" title="Settings">⚙</button>
<h1 style="margin:0;">S_TOUCH_PRO</h1>
<button class="pb-btn" id="btnPower" style="font-size:18px; transition: color 0.3s, text-shadow 0.3s; color:#555;" onclick="closeSptMenu(); togglePowerUI()" title="Power on / off">⏻</button>
</div>

<div id="sptConfirmModal" class="settings-modal" style="display:none; z-index:99999;">
<div class="radio-container" style="max-width:360px; text-align:center; padding:18px; border:1px solid #1db954; box-shadow:0 0 15px rgba(29,185,84,0.3);">
<div style="font-size:32px; margin-bottom:10px;">🟢</div>
<p id="sptConfirmMsg" style="font-size:12px; color:#ddd; line-height:1.5; margin-bottom:12px;">Spotify is playing on another speaker.<br>Transfer playback to this room?</p>
<div id="sptTakeoverHint" style="font-size:10px; color:#00ffcc; margin-bottom:14px; background:#002222; border:1px solid #00aaaa; border-radius:4px; padding:6px 8px; line-height:1.4;">💡 <b>Different accounts:</b> If the other room uses a different Spotify account, tap <b>TRANSFER</b> and both rooms will play simultaneously without pausing.</div>
<div style="display:flex; gap:10px; justify-content:center;">
<button type="button" id="btnSptCancel" class="btn-sleep" style="flex:1; border-color:#888; color:#aaa; margin:0; padding:10px 0; font-size:11px;" onclick="closeSptConfirmModal()">
✖ CANCELAR
</button>
<button type="button" class="btn-sleep" id="sptConfirmOkBtn" style="flex:1; border-color:#1db954; color:#fff; background:#1db954; margin:0; padding:10px 0; font-size:11px; font-weight:bold;" onclick="confirmSptTakeover()">
▶ TRANSFERIR
</button>
</div>
</div>
</div>

<div id="settingsModal" class="settings-modal" onclick="if(event.target===this)closeSettings();">
<div class="radio-container">
<div class="modal-hdr">
<h2 id="lbl_settings_hdr" style="color:#0f0; margin:0; font-size:16px; letter-spacing:2px;">SETTINGS</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="closeSettings()">✖</button>
</div>
<div style="width:100%; background:#07121a; border:1px solid #00aaff; border-radius:6px; padding:10px 12px; margin-bottom:12px; box-shadow:0 0 10px rgba(0,170,255,0.15);">
<div style="display:none; justify-content:space-between; align-items:center;">
<div style="text-align:left;">
<div id="lbl_lang_title" style="font-size:9px; color:#88bbdd; letter-spacing:1px; font-weight:bold; margin-bottom:2px;">🌐 LANGUAGE</div>
<div id="lbl_lang_desc" style="font-size:11px; color:#aaa;">User Interface:</div>
</div>
<select id="cfg_language" onchange="setLanguage(this.value)" style="background:#000; border:1px solid #00aaff; color:#00ffcc; font-family:monospace; font-size:11px; padding:6px 8px; border-radius:3px; outline:none; cursor:pointer;">

<option value="en">English (US)</option>
</select>
</div>
</div>
<div style="width:100%; background:#05140d; border:1px solid #00ff66; border-radius:6px; padding:10px 12px; margin-bottom:12px; box-shadow:0 0 10px rgba(0,255,102,0.15);">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px; padding-bottom:8px; border-bottom:1px solid #0f301b;">
<div style="overflow:hidden; text-align:left;">
<div id="lbl_ip_direct_title" style="font-size:9px; color:#88bbdd; letter-spacing:1px; font-weight:bold; margin-bottom:2px;">DIRECT IP ADDRESS (ESP32)</div>
<a id="espIpDisplayLink" href="#" target="_blank" style="color:#00ff66; font-size:13px; font-weight:bold; font-family:monospace; text-decoration:none; display:flex; align-items:center; gap:6px;">
<span id="espIpText">Loading IP...</span>
<span style="font-size:10px; color:#888;">↗</span>
</a>
</div>
<button id="btnCopyIp" type="button" class="btn-sleep" style="width:auto; padding:5px 9px; font-size:10px; border-color:#00ff66; color:#00ff66; margin:0; flex-shrink:0;" onclick="copyEspIp()" title="Copiar IP al portapapeles">📋 COPY</button>
</div>
<div style="display:flex; justify-content:space-between; align-items:center;">
<div style="overflow:hidden; text-align:left;">
<div id="lbl_mdns_title" style="font-size:9px; color:#88bbdd; letter-spacing:1px; font-weight:bold; margin-bottom:2px;">LOCAL DOMAIN (mDNS)</div>
<a id="mdnsHostLink" href="http://soundtouch.local" target="_blank" style="color:#00ffcc; font-size:13px; font-weight:bold; font-family:monospace; text-decoration:none; display:flex; align-items:center; gap:6px;">
<span id="mdnsHostText">http://soundtouch.local</span>
<span style="font-size:10px; color:#888;">↗</span>
</a>
</div>
<button id="btnChangeMdns" type="button" class="btn-sleep" style="width:auto; padding:5px 9px; font-size:10px; border-color:#00ffcc; color:#00ffcc; margin:0; flex-shrink:0;" onclick="changeMdnsHost()" title="Cambiar dominio local">✏️ EDIT</button>
</div>
</div>
<button class="btn-sleep btn-manual-alert" style="width:100%; height:44px; min-height:44px; max-height:44px; border-color:#ffcc00; color:#ffcc00; padding:0 8px; font-size:11px; margin-bottom:10px; font-weight:bold; background:#181202; letter-spacing:1px; display:flex; align-items:center; justify-content:center; box-sizing:border-box; overflow:hidden;" onclick="openGuideModal()">
<span id="btnManualText" style="transition: opacity 0.2s ease; white-space:nowrap; line-height:44px; display:inline-block;">📖 USER MANUAL &amp; GUIDE</span>
</button>
<div id="spotConfigBanner" style="display:none; width:100%; background:#200a0d; border:1px solid #ff3344; border-radius:6px; padding:10px; margin-bottom:10px; text-align:left; box-shadow:0 0 10px rgba(255,51,68,0.25);">
<div id="lbl_spot_banner_title" style="color:#ff3344; font-weight:bold; font-size:11px; margin-bottom:4px;">⚠️ SETUP PENDING</div>
<div id="lbl_spot_banner_desc" style="color:#ddd; font-size:10px; line-height:1.4;">To wake speakers with Spotify, complete Steps 1, 2, and 3 in <b>SPOTIFY OPTIONS</b>.</div>
</div>
<button class="btn-sleep" style="width:100%; border-color:#00ffcc; color:#00ffcc; padding:11px 0; font-size:11px; margin-bottom:12px; font-weight:bold; background:#001a1a; letter-spacing:1px; display:flex; align-items:center; justify-content:center; gap:6px;" onclick="openAddSpeakerModal()">
<span id="btnAddSpeakerText">➕ WIZARD: ADD NEW SPEAKER</span>
</button>
<div class="accordion-item" style="border: 1px solid #1db954;">
<button type="button" class="accordion-hdr" style="color:#1db954;" onclick="toggleAccordion('sec_spotify')">
<span id="lbl_sec_spotify_hdr">🎵 SPOTIFY OPTIONS</span>
<span id="sec_spotify_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_spotify" class="accordion-body">
<button type="button" class="btn-sleep btn-manual-alert" style="width:100%; height:40px; min-height:40px; border-color:#ffcc00; color:#ffcc00; padding:0 8px; font-size:10px; margin-bottom:12px; font-weight:bold; background:#181202; letter-spacing:0.8px; display:flex; align-items:center; justify-content:center; box-sizing:border-box; cursor:pointer;" onclick="openGuideModal()">
  <span id="lbl_guide_pulse_txt">📖 QUESTIONS? CHECK THE MANUAL &amp; SPOTIFY GUIDE</span>
</button>
<div style="font-size:10px; color:#888; margin-bottom:10px; display:flex; justify-content:space-between; align-items:center; background:#000; border:1px solid #222; border-radius:4px; padding:6px 10px;">
<div>USER: <span id="lbl_sniff" style="color:#1db954; font-weight:bold;">Searching...</span></div>
<div id="lbl_spot_status" style="font-size:10px; font-weight:bold; color:#ffaa00;">Checking...</div>
</div>
<button id="btnSpotUnlink" type="button" onclick="unlinkSpotifyAccount()" style="display:none; width:100%; margin-bottom:12px; background:#200505; color:#ff4444; border:1px solid #ff4444; border-radius:4px; font-weight:bold; font-size:11px; padding:9px 0; cursor:pointer; letter-spacing:1px; text-transform:uppercase; box-shadow:0 0 10px rgba(255,68,68,0.25);">
<span id="lbl_btn_unlink">🔴 UNLINK SPOTIFY ACCOUNT</span>
</button>

<div id="box_mode_1click" style="display:none; background:#04150b; border:1px solid #1db954; border-radius:6px; padding:12px 10px; margin-bottom:12px; text-align:center; box-shadow:0 0 10px rgba(29,185,84,0.2); transition:opacity 0.25s;">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">
  <span id="lbl_1click_title" style="font-size:11px; color:#fff; font-weight:bold; letter-spacing:0.8px;">OPTION A: 1-CLICK</span>
  <span id="lbl_1click_badge" style="font-size:8.5px; background:#182810; color:#00ff66; border:1px solid #00aa44; padding:1px 6px; border-radius:3px; font-weight:bold; letter-spacing:0.5px;">INVITED USERS</span>
</div>
<div id="lbl_1click_desc" style="font-size:9px; color:#88c999; margin-bottom:10px; line-height:1.35; text-align:left;">Uses the Spotify app built into this firmware. Spotify only lets the app owner invite up to 5 users; if yours is not on the list, use your own Spotify app below.</div>
<button id="btnSpotOneClick" type="button" onclick="startSpotify1ClickLogin()" style="width:100%; background:#1db954; color:#000; border:none; border-radius:4px; font-weight:bold; font-size:12px; padding:11px 0; cursor:pointer; letter-spacing:1px; display:flex; align-items:center; justify-content:center; gap:8px; box-shadow:0 0 12px rgba(29,185,84,0.4); text-transform:uppercase;">
<span style="font-size:15px;">🟢</span> <span id="lbl_btn_1click">CONNECT WITH SPOTIFY</span>
</button>
<div id="lock_1click_msg" style="display:none; font-size:9.5px; color:#ffaa00; margin-top:8px; font-weight:bold; background:#1a1000; border:1px solid #ffaa00; border-radius:3px; padding:6px; text-align:center;">🔒 LOCKED: your own app is in use. Unlink or clear the fields to use 1-Click.</div>
</div>

<div id="box_mode_dev" style="background:#080808; border:1px solid #333; border-radius:6px; padding:12px 10px; margin-bottom:4px; transition:opacity 0.25s;">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">
  <span id="lbl_adv_spot_hdr" style="font-size:11px; color:#ffaa00; font-weight:bold; letter-spacing:0.8px;">LINK SPOTIFY (YOUR OWN FREE SPOTIFY APP)</span>
  <span id="lbl_dev_badge" style="font-size:8.5px; background:#201800; color:#ffaa00; border:1px solid #885500; padding:1px 6px; border-radius:3px; font-weight:bold; letter-spacing:0.5px;">FREE</span>
</div>
<div id="lbl_dev_mode_desc" style="font-size:10px; color:#bbb; margin-bottom:10px; line-height:1.5; text-align:left;">First create your app at developer.spotify.com (see the steps in the manual).</div>
<div style="font-size:10px; color:#00ffcc; margin-bottom:3px; font-weight:bold;">REDIRECT URI (copy it into your Spotify app):</div>
<div style="display:flex; gap:6px; margin-bottom:10px;">
<input type="text" id="cfg_redirect_uri" readonly value="" style="flex:1; background:#000; border:1px solid #224; color:#00ffcc; padding:6px; font-family:monospace; font-size:10px; box-sizing:border-box; border-radius:3px;">
<button type="button" class="btn-sleep" style="width:auto; padding:0 10px; font-size:10px; border-color:#00ffcc; color:#00ffcc;" onclick="copyRedirectUri()">📋 COPY</button>
</div>
<div id="spotStep1" style="font-size:10px; color:#ffaa00; margin-bottom:3px; font-weight:bold;">STEP 1: SPOTIFY CLIENT ID</div>
<input type="text" id="cfg_client" oninput="handleDevInputChanged()" placeholder="Spotify Client ID" style="width:100%; margin-bottom:6px; background:#000; border:1px solid #333; color:#0f0; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<div id="spotStep2" style="font-size:10px; color:#ffaa00; margin-bottom:3px; font-weight:bold;">STEP 2: CLIENT SECRET (NOT NEEDED, LEAVE EMPTY)</div>
<input type="text" id="cfg_secret" oninput="handleDevInputChanged()" placeholder="Leave empty to use PKCE (no secret)" style="width:100%; margin-bottom:8px; background:#000; border:1px solid #333; color:#0f0; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<div id="spotStep3" style="font-size:10px; color:#00ffcc; margin-bottom:3px; font-weight:bold;">STEP 3: SAVE IN THE ESP32</div>
<div id="lbl_gateway_status" style="font-size:10px; color:#888; margin-bottom:6px;">⚪ Pending: save in the ESP32</div>
<button id="btnRegisterVault" type="button" class="btn-sleep" style="width:100%; border-color:#00ffcc; color:#00ffcc; padding:8px 0; font-size:11px; margin-bottom:10px;" onclick="registerGateway()">💾 SAVE CREDENTIALS IN THE ESP32</button>
<div id="spotStep4" style="font-size:10px; color:#ff3344; margin-bottom:3px; font-weight:bold;">STEP 4: AUTHORIZE</div>
<a href="/spotify_login" target="_blank" id="btnSpotLink" class="btn-sleep" style="width:100%; border-color:#555; color:#555; text-decoration:none; text-align:center; padding:8px 0; font-size:11px; margin-bottom:4px; display:flex; align-items:center; justify-content:center; box-sizing:border-box; pointer-events:none; opacity:0.5;">🔗 LINK SPOTIFY ACCOUNT</a>
<div id="lock_dev_msg" style="display:none; font-size:9.5px; color:#00ff66; margin-top:8px; font-weight:bold; background:#04150b; border:1px solid #00aa44; border-radius:3px; padding:6px; text-align:center;">🔒 LOCKED: 1-Click is active. Unlink to use your own app.</div>
</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #ff8800;">
<button type="button" class="accordion-hdr" style="color:#ff8800;" onclick="toggleAccordion('sec_doubletap')">
<span id="lbl_sec_doubletap_hdr">🎛️ EXTRA PRESETS (11–66, WEBAPP ONLY)</span>
<span id="sec_doubletap_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_doubletap" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px;">
<span id="lbl_enable_doubletap" style="font-size:11px; color:#aaa;">6 extra presets (11-66) GENERAL, all devices:</span>
<label style="font-size:11px; color:#aaa; cursor:pointer; display:flex; align-items:center; gap:4px;">
<input type="checkbox" id="chkDoubleTap" onchange="toggleDoubleTapSetting(this.checked)" style="accent-color:#ff8800;"> <span id="lbl_doubletap_active">Active</span>
</label>
</div>
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px;">
<span style="font-size:11px; color:#aaa;">Vista en ESTE dispositivo:</span>
<select id="selDoubleTapLocal" onchange="setDoubleTapLocal(this.value)" style="font-size:11px; background:#111; color:#ff8800; border:1px solid #553300; border-radius:4px; padding:2px 4px;">
<option value="">Same as general</option>
<option value="1">12 presets</option>
<option value="0">6 presets</option>
</select>
</div>
<div id="lbl_doubletap_desc" style="font-size:9px; color:#666; margin-bottom:4px;">Shows 6 additional presets (11 to 66) on the main screen. They are WebApp-only: the speaker buttons use only 1 to 6, like the original Bose.</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #00aaff;">
<button type="button" class="accordion-hdr" style="color:#00aaff;" onclick="toggleAccordion('sec_multiroom')">
<span id="lbl_sec_multiroom_hdr">📡 MULTIROOM & LINK NODE</span>
<span id="sec_multiroom_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_multiroom" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
<span id="lbl_link_node_panel" style="font-size:11px; color:#aaa;">Link Node Panel:</span>
<select id="cfg_link_node_mode" onchange="changeLinkNodeDisplayMode(this.value)" style="background:#000; border:1px solid #00aaff; color:#00aaff; font-family:monospace; font-size:11px; padding:6px 8px; border-radius:3px;">
<option value="auto">Automatic (hide if only 1)</option>
<option value="show">Always visible</option>
<option value="hide">Always hidden</option>
</select>
</div>
<div id="lbl_multiroom_desc" style="font-size:9px; color:#888; line-height:1.4;">In automatic mode, if only one SoundTouch speaker is present on your Wi-Fi, the Link Node panel automatically hides for a clean, minimal UI.</div>
</div>
</div>

<div class="accordion-item" style="border: 1px solid #b388ff;">
<button type="button" class="accordion-hdr" style="color:#b388ff;" onclick="toggleAccordion('sec_n7flags'); srvPanelSeenUI()">
<span id="lbl_sec_n7flags_hdr">⚙️ MODE &amp; SPEAKERS</span>
<span id="sec_n7flags_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_n7flags" class="accordion-body">
<div id="lbl_mode_desc" style="font-size:9.5px; color:#99a; line-height:1.4; margin-bottom:8px;"></div>

<label style="display:block; font-size:10.5px; color:#ddd; margin-bottom:2px; cursor:pointer;"><input type="checkbox" id="chkSrvMaster" onchange="setSrvMasterUI(this.checked)" style="accent-color:#b388ff;"> <span id="lbl_n9_auto_repoint">Speakers use the STPro as their server</span></label>
<div id="lbl_n9_auto_repoint_desc" style="font-size:9px; color:#777; margin-bottom:8px;">ON: the STPro points each speaker to itself (local s.t@IP), also if its IP changes; one at a time and only in standby. Never pairs or changes accounts. OFF: returns ALL speakers to the factory Bose cloud (streaming.bose.com).</div>
<label style="display:block; font-size:10.5px; color:#ddd; margin-bottom:2px; cursor:pointer;"><input type="checkbox" id="chkNetPolice" onchange="setNetPoliceUI(this.checked)" style="accent-color:#b388ff;"> <span id="lbl_n9_auto_upgrade">🚓 Network police</span></label>
<div id="lbl_n9_auto_upgrade_desc" style="font-size:9px; color:#777; margin-bottom:8px;">If the modem restarts or Wi-Fi drops, the STPro patiently waits for a stable network (~2.5 min) before acting and reconnects without hammering. Then: if its IP changed it re-points the speakers, re-primes idle sessions (with aid 5) and logs it (yellow light).</div>

  <div id="cloudSvcDesc" style="font-size:9px; color:#888; line-height:1.3; margin-bottom:6px; text-align:left;">Status of each speaker: 🟡 Native mode ready (points to the STPro in local form or by name + own Spotify) · 🔵 connected to STPro (by plain IP or without own Spotify) · 🟠 points to an old STPro IP · ⚪ Bose cloud (factory) · 🔒 keeps its original account (never changed automatically).</div>
  <div id="cloudSvcIpWarn" style="display:none; background:#2a1a00; border:1px solid #ff8800; color:#ffaa33; border-radius:4px; padding:6px; margin-bottom:6px; font-size:10px; line-height:1.35; text-align:left;"></div>
  <div id="cloudSvcList" style="background:#141000; border:1px solid #554400; border-radius:4px; padding:6px; margin-bottom:8px; font-family:monospace; font-size:10px; text-align:left;">--</div>
  <button id="btnCloudSvcToggle" type="button" class="btn-sleep" style="display:none; padding:8px 0; font-size:11px; margin-bottom:6px;" onclick="cloudSvcToggleAll()"></button>
  <div id="cloudSvcFactoryNote" style="font-size:9px; color:#ffaa33; line-height:1.35; margin-bottom:8px; text-align:left;"></div>

  <div style="border:1px solid #00e5ff; border-radius:4px; padding:6px; margin-bottom:8px; text-align:left;">
  <div id="lbl_spk_setup_title" style="font-size:10.5px; color:#00e5ff; font-weight:bold; margin-bottom:3px;">➕ NEW OR RESET SPEAKER</div>
  <div id="lbl_spk_setup_desc" style="font-size:9px; color:#88bbdd; line-height:1.35; margin-bottom:6px;">A freshly reset speaker opens its own setup Wi-Fi network. The STPro joins it, gives it a language and your Wi-Fi with its password, returns home, names it, pairs it with the account and points it to the STPro. <b>Meanwhile (~2 min) the STPro is off your network.</b></div>
  <button type="button" id="btnSpkSetupScan" class="btn-sleep" style="border-color:#00e5ff; color:#00e5ff; padding:7px 0; font-size:10.5px; margin-bottom:4px;" onclick="spkSetupScan()">🔍 SCAN FOR SPEAKERS IN SETUP MODE</button>
  <div id="spkSetupList" style="font-family:monospace; font-size:10px;"></div>
  <div id="spkSetupStatus" style="display:none; font-size:10px; color:#ffcc00; line-height:1.35; margin-top:4px;"></div>
  </div>
  <button id="btnCloudSvcFixAll" type="button" class="btn-sleep" style="display:none; border-color:#ff8800; color:#ff8800; padding:8px 0; font-size:11px; margin-bottom:6px;" onclick="cloudSvcFixAll()">☁️ RE-POINT THE ORANGE ONES</button>
  <button id="btnCloudSvcRefresh" type="button" class="btn-sleep" style="border-color:#ffcc00; color:#ffcc00; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="cloudSvcRefresh()">🔄 REFRESH STATUS</button>

<details id="modeAdvanced" style="margin-top:8px; border-top:1px solid #333; padding-top:6px;">
<summary id="lbl_mode_adv" style="font-size:10.5px; color:#b388ff; cursor:pointer;">Advanced</summary>

</details>
<div id="n7AdvancedRows" style="display:none;">
<div style="display:flex; justify-content:space-between; align-items:center; gap:8px; margin-bottom:2px;">
<span id="lbl_n7_long_press" style="font-size:11px; color:#ddd;">Save with a long press</span>
<input type="checkbox" id="chkN7_long_press" onchange="setN7FlagUI('long_press', this.checked)" style="accent-color:#b388ff;">
</div>
<div id="lbl_n7_long_press_desc" style="font-size:9px; color:#777; margin-bottom:8px;">While Spotify is playing, hold any preset for 3 s ("Action not available") and, within the next 10 s, tap the preset to save to. What was playing is saved there and keeps playing.</div>
<div style="display:flex; justify-content:space-between; align-items:center; gap:8px; margin-bottom:2px;">
<span id="lbl_n7_spotify_true" style="font-size:11px; color:#ffcc00;">Native mode (speaker's own Spotify)</span>
<input type="checkbox" id="chkN7_spotify_true" onchange="setN7FlagUI('spotify_true', this.checked)" style="accent-color:#ffcc00;">
</div>
<div id="lbl_n7_spotify_true_desc" style="font-size:9px; color:#777; margin-bottom:4px;">Spotify as the speaker's own source.</div>
</div>
</div>
</div>

<div class="accordion-item" style="border: 1px solid #00aaff;">
<button type="button" class="accordion-hdr" style="color:#00aaff;" onclick="toggleAccordion('sec_tools')">
<span id="lbl_sec_tools_hdr">🛠️ TOOLS &amp; RECOVERY</span>
<span id="sec_tools_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_tools" class="accordion-body">
<style>@keyframes rsBlink{0%,100%{opacity:1}50%{opacity:.3}} .rs-blink{animation:rsBlink 1s infinite; color:#ffcc00 !important;}</style>
<div style="background:#001020; border:1px solid #005588; border-radius:5px; padding:10px; margin-bottom:10px;">
<div id="lbl_selected_speaker" style="font-size:10px; color:#88bbdd; font-weight:bold; letter-spacing:1px; margin-bottom:6px;">SELECTED SPEAKER</div>
<div id="toolSpeakerName" style="color:#fff; font-size:12px; font-weight:bold; margin-bottom:8px;">Bose Speaker</div>
<button id="btnRenameSpeaker" class="btn-sleep" style="border-color:#ff00cc; color:#ff00cc; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="renameSpeakerUI()">✏️ RENAME SPEAKER</button>
</div>
<div style="background:#0a0e18; border:1px solid #0077aa; border-radius:5px; padding:10px; margin-bottom:0;">
<div id="lbl_actions_presets" style="font-size:10px; color:#88bbdd; font-weight:bold; letter-spacing:1px; margin-bottom:8px;">ACTIONS &amp; PRESETS</div>

<div style="margin-bottom:8px; padding-bottom:8px; border-bottom:1px solid #142233; text-align:left;">
<label style="display:block; font-size:10.5px; color:#ddd; margin:0 0 2px 0; cursor:pointer;"><input type="checkbox" id="chkN7_yellow_autoclear" onchange="setN7FlagUI('yellow_autoclear', this.checked)" style="accent-color:#ffcc00;"> <span id="lbl_n9_yellow_autoclear">Clear the yellow alert automatically after 6 h</span></label>
<div id="lbl_n9_yellow_autoclear_desc" style="font-size:9px; color:#777;">The yellow alert (an aid acted or a problem recovered by itself) is cleared automatically if it does not repeat for 6 h. The red one stays until you clear it.</div>
</div>
<div id="zombieAidsBox" style="margin-bottom:8px; padding-bottom:8px; border-bottom:1px solid #142233;">

<div style="font-size:10px; color:#00ffcc; font-weight:bold; letter-spacing:0.5px; margin-bottom:6px; text-align:left;"><span id="lbl_zombie_box_title">🧟 MODO ZOMBI</span></div>

<div style="display:flex; justify-content:space-between; align-items:center;">
<div>
<div id="lbl_rs_revive" style="font-size:11px; color:#b388ff; font-weight:bold;">🛟 Revivir preset mudo (zombi):</div>
<div id="lbl_rs_revive_desc" style="font-size:9px; color:#88bbdd; line-height:1.35; margin-top:2px;">If you press a Spotify preset and it is still silent after <b>~14 s</b> (typical after a power cut or router reboot), the STPro gives the session back and plays it. Turn it on if a preset stays silent.</div>
<div id="rsWhyRevive" style="display:none; font-size:9px; color:#ffcc00; margin-top:2px;"></div>
</div>
<label style="font-size:11px; color:#b388ff; cursor:pointer; display:flex; align-items:center; gap:4px; margin-left:10px; flex-shrink:0;">
<input type="checkbox" id="chkRsRevive" onchange="rsSet('revive', this.checked)" style="accent-color:#b388ff;"> <span id="lbl_rs_revive_active">Active</span>
</label>
</div>
</div>

<div id="powerMgmtBox" style="margin:8px 0; padding:8px; border:1px solid #224433; border-radius:5px; background:#020d08;">
  <div id="lbl_pwr_title" style="font-size:11px; color:#00ff99; font-weight:bold;">⏻ SPEAKER POWER</div>
  <div style="display:flex; justify-content:space-between; align-items:center; gap:6px; margin-top:6px;">
    <span id="lbl_pwr_autooff" style="font-size:10px; color:#aaa; text-align:left;">STPro auto-off (on but not playing):</span>
    <select id="selAutoOff" onchange="saveAutoOffUI(this.value)" style="background:#000; color:#0f0; border:1px solid #224433; font-size:11px; padding:3px; flex-shrink:0;">
      <option value="0">OFF</option><option value="30">30 min</option><option value="60">60 min</option><option value="120">120 min</option>
    </select>
  </div>
  <div id="lbl_pwr_ps" style="font-size:10px; color:#aaa; margin-top:8px; text-align:left;">Bose power saving (as in the Bose app):</div>
  <div id="pwrSpeakerList" style="font-size:10px; margin-top:4px; text-align:left;">—</div>
  <div id="lbl_pwr_note" style="font-size:9px; color:#88bbdd; margin-top:6px; line-height:1.35; text-align:left;">In multiroom, the slave speaker gets Bose power saving turned off automatically while the zone lasts and restored afterwards, so it does not cut the music.</div>
</div>

<button id="btnRebootSpeaker" class="btn-sleep" style="border-color:#ff4444; color:#ff4444; padding:8px; font-size:11px; margin-bottom:0;" onclick="rebootSpeakerUI()">🔄 REBOOT SPEAKER</button>
</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #00ffaa; margin-bottom:8px;">
<button type="button" class="accordion-hdr" style="color:#00ffaa;" onclick="toggleAccordion('sec_speakers_data')">
<span id="lbl_sec_spkdata_hdr">📡 NETWORK SPEAKERS DATA</span>
<span id="sec_speakers_data_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_speakers_data" class="accordion-body">
  <div style="background:#001810; border:1px solid #00aa66; border-radius:4px; padding:8px; margin-bottom:8px; text-align:left; font-size:11px;">
    <div id="lbl_spkdata_active_title" style="font-size:9px; color:#88d9aa; font-weight:bold; margin-bottom:3px;">ACTIVE SPEAKER SELECTED:</div>
    <div id="cfgCurrentSpkDetail" style="color:#fff; font-family:monospace; line-height:1.4;">--</div>
  </div>
  <div id="lbl_spkdata_live_title" style="font-size:10px; color:#88d9aa; font-weight:bold; margin-bottom:4px; text-align:left;">LIVE NETWORK LIST:</div>
  <div id="cfgSpeakersLiveList" style="max-height:160px; overflow-y:auto; background:#000d08; border:1px solid #005533; border-radius:4px; padding:6px; margin-bottom:8px; font-family:monospace; font-size:10px; text-align:left;">
    Loading list...
  </div>
  <button id="btnRescanNetwork" type="button" class="btn-sleep" style="border-color:#00ffaa; color:#00ffaa; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="rescanNetworkFromSettingsUI()">🔄 RESCAN NETWORK (SSDP)</button>
</div>
</div>
<div class="accordion-item" id="accTelemetry" style="border: 1px solid #00e5ff;">
<button type="button" class="accordion-hdr" style="color:#00e5ff;" onclick="toggleAccordion('sec_telemetry')">
<span id="lbl_sec_telemetry_hdr">📊 LIVE ESP32 TELEMETRY</span>
<span id="sec_telemetry_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_telemetry" class="accordion-body">
<div id="healthSemaphoreBar" onclick="location.href='/logs'" style="cursor:pointer; padding:8px 10px; border-radius:6px; margin-bottom:10px; font-size:11px; font-weight:bold; text-align:center; border:1px solid #00ff66; background:#042211; color:#00ff66; transition:0.3s;" title="Tap to open the system logs">
  🟢 STATUS: OPTIMAL (SYSTEM 100% STABLE) — 📋 VIEW LOGS
</div>
<div id="healthAlertBox" style="display:none; margin:-4px 0 10px 0; padding:8px 10px; border-radius:6px; border:1px dashed #ffcc00; background:#0d0a00; font-size:10.5px; line-height:1.45; text-align:left;">
  <div id="healthAlertRed" style="color:#ff5566; display:none;"></div>
  <div id="healthAlertYellow" style="color:#ffcc00; display:none;"></div>
  <div style="display:flex; gap:6px; margin-top:8px;">
    <button type="button" id="btnHealthLogs" class="btn-sleep" style="flex:1; margin:0; padding:7px 0; font-size:11px; border-color:#00e5ff; color:#00e5ff;" onclick="location.href='/logs'">📋 VER LOG</button>
    <button type="button" id="btnHealthReset" class="btn-sleep" style="flex:1; margin:0; padding:7px 0; font-size:11px; border-color:#ff8844; color:#ff8844;" onclick="resetHealthUI()">🧹 CLEAR ALERT</button>
  </div>
</div>
<div style="display:grid; grid-template-columns: 1fr 1fr; gap:6px; margin-bottom:8px;">
  <div style="background:#001018; border:1px solid #004466; border-radius:4px; padding:6px 8px;">
    <div id="lbl_telem_free_ram" style="font-size:9px; color:#888;">FREE RAM MEMORY</div>
    <div id="telem_ram" style="font-size:12px; color:#00ffcc; font-weight:bold; font-family:monospace;">-- KB</div>
  </div>
  <div style="background:#001018; border:1px solid #004466; border-radius:4px; padding:6px 8px;">
    <div id="lbl_telem_min_ram" style="font-size:9px; color:#888;">ALL-TIME MIN RAM</div>
    <div id="telem_min_ram" style="font-size:12px; color:#00aaff; font-weight:bold; font-family:monospace;">-- KB</div>
  </div>
  <div style="background:#001018; border:1px solid #004466; border-radius:4px; padding:6px 8px;">
    <div id="lbl_telem_wifi" style="font-size:9px; color:#888;">WI-FI SIGNAL (RSSI)</div>
    <div id="telem_wifi" style="font-size:12px; color:#ffea00; font-weight:bold; font-family:monospace;">-- dBm (0%)</div>
  </div>
  <div style="background:#001018; border:1px solid #004466; border-radius:4px; padding:6px 8px;">
    <div id="lbl_telem_temp" style="font-size:9px; color:#888;">SILICON TEMPERATURE</div>
    <div id="telem_temp" style="font-size:12px; color:#ff8844; font-weight:bold; font-family:monospace;">-- °C</div>
  </div>
</div>
<div style="background:#040d14; border:1px solid #002b40; border-radius:4px; padding:6px 8px; margin-bottom:8px; font-size:10px; font-family:monospace; color:#aaa; line-height:1.4;">
  <div style="display:flex; justify-content:space-between; align-items:center; border-bottom:1px solid #002b40; padding-bottom:4px; margin-bottom:4px;">
    <span style="color:#888;">FIRMWARE:</span>
    <b id="telem_version" style="color:#00e5ff; font-weight:bold; background:#002233; padding:1px 6px; border-radius:3px; border:1px solid #00e5ff;">S_TOUCH_PRO )rawliteral" STPRO_VERSION R"rawliteral(</b>
  </div>
  <div><span id="lbl_telem_cpu_usage">CPU USAGE</span>: <b id="telem_cpu_usage" style="color:#00ff66;">--%</b> (<span id="telem_cpu">160 MHz</span>) | FLASH: <b id="telem_flash" style="color:#fff;">-- MB</b></div>
  <div><span id="lbl_telem_net">NET</span>: <b id="telem_ssid" style="color:#00ffcc;">--</b> (CH: <span id="telem_ch">--</span>)</div>
  <div>UPTIME: <b id="telem_uptime" style="color:#ffcc00;">--</b></div>
</div>
<div style="display:flex; gap:6px; margin-top:6px;">
  <button id="btnTelemRefresh" class="btn-sleep" style="flex:1; border-color:#00e5ff; color:#00e5ff; padding:6px 0; font-size:10px; margin-bottom:0;" onclick="fetchSysinfo()">🔄 REFRESH</button>
  <a id="btnTelemLogs" href="/api/logs" target="_blank" class="btn-sleep" style="flex:1; text-decoration:none; text-align:center; display:flex; align-items:center; justify-content:center; border-color:#00ffcc; color:#00ffcc; padding:6px 0; font-size:10px; margin-bottom:0;">📋 VIEW LOGS</a>
</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #ff00aa;">
<button type="button" class="accordion-hdr" style="color:#ff00aa;" onclick="toggleAccordion('sec_ota')">
<span id="lbl_sec_ota_hdr">⚡ OTA FIRMWARE UPDATER</span>
<span id="sec_ota_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_ota" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; background:#160010; border:1px solid #ff00aa; border-radius:4px; padding:6px 10px; margin-bottom:8px;">
  <span id="lbl_ota_cur_ver" style="font-size:10px; color:#ff88dd; font-weight:bold;">CURRENT ESP32 VERSION:</span>
  <b id="ota_current_ver" style="color:#00ffff; font-family:monospace; font-size:12px; background:#002233; padding:2px 8px; border-radius:3px; border:1px solid #00ffff; letter-spacing:1px;">)rawliteral" STPRO_VERSION R"rawliteral(</b>
</div>
<div id="lbl_ota_desc" style="font-size:9px; color:#aaa; margin-bottom:8px; line-height:1.4;">Wirelessly update the ESP32 over Wi-Fi by selecting the compiled binary file (<b>.bin</b>).</div>
<input type="file" id="otaFileInput" accept=".bin" style="width:100%; margin-bottom:8px; background:#000; border:1px solid #440033; color:#ff88dd; padding:6px; font-size:10px; border-radius:3px; box-sizing:border-box;">
<div id="otaProgressContainer" style="display:none; width:100%; background:#1a0014; border:1px solid #ff00aa; border-radius:4px; height:18px; margin-bottom:8px; position:relative; overflow:hidden;">
  <div id="otaProgressBar" style="width:0%; background:#ff00aa; height:100%; transition:width 0.2s;"></div>
  <div id="otaProgressText" style="position:absolute; top:0; left:0; width:100%; height:100%; display:flex; align-items:center; justify-content:center; font-size:9px; font-weight:bold; color:#fff; font-family:monospace;">0%</div>
</div>
<div id="otaStatusMsg" style="display:none; font-size:10px; font-weight:bold; text-align:center; margin-bottom:8px;"></div>
<button id="btnStartOta" class="btn-sleep" style="border-color:#ff00aa; color:#ff00aa; background:#200015; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="startOtaUploadUI()">🚀 INSTALL FIRMWARE (.BIN)</button>
<div id="lbl_ota_emergency" style="font-size:9px; color:#888; text-align:center; margin-top:8px; border-top:1px dashed #330022; padding-top:6px;">💡 Direct emergency fallback: <a href="/update" style="color:#00ffff; text-decoration:underline;">/update</a> (or <code style="color:#ff88dd;">http://soundtouch.local/update</code>)</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #ffcc00;">
<button type="button" class="accordion-hdr" style="color:#ffcc00;" onclick="toggleAccordion('sec_wifi')">
<span id="lbl_sec_wifi_hdr">📶 WI-FI NETWORK</span>
<span id="sec_wifi_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_wifi" class="accordion-body">
<div id="lbl_wifi_step1" style="font-size:10px; color:#88bbdd; margin-bottom:3px; font-weight:bold;">1. WI-FI NETWORK (SSID / PASSWORD)</div>
<input type="text" id="cfg_ssid" placeholder="WiFi SSID (empty = no change)" style="width:100%; margin-bottom:6px; background:#000; border:1px solid #333; color:#ffcc00; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<input type="password" id="cfg_pass" placeholder="WiFi Password" style="width:100%; margin-bottom:6px; background:#000; border:1px solid #333; color:#ffcc00; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<div id="lbl_wifi_step2" style="font-size:10px; color:#88bbdd; margin-bottom:3px; font-weight:bold;">2. LOCAL mDNS DOMAIN (.local)</div>
<input type="text" id="cfg_mdns" placeholder="soundtouch" style="width:100%; margin-bottom:8px; background:#000; border:1px solid #333; color:#00ffcc; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<button id="btnSaveWifi" class="btn-sleep" style="border-color:#ffcc00; color:#ffcc00; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="saveConfigLive()">💾 SAVE NETWORK & mDNS</button>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #ff4444; background:#150505;">
<button type="button" class="accordion-hdr" style="color:#ff4444; background:#200505;" onclick="toggleAccordion('sec_reset')">
<span id="lbl_sec_reset_hdr">⚠️ FACTORY RESET ESP32</span>
<span id="sec_reset_arrow" class="acc-arrow">▶</span>
</button>
<div id="sec_reset" class="accordion-body">
<div style="background:#0a1820; border:1px solid #005080; border-radius:4px; padding:8px; margin-bottom:10px;">
  <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:4px;">
    <span id="lbl_wk_reboot_title" style="font-size:11px; color:#00ffff; font-weight:bold;">🔄 PREVENTIVE WEEKLY REBOOT:</span>
    <label style="font-size:11px; color:#00ffff; cursor:pointer; display:flex; align-items:center; gap:4px;">
      <input type="checkbox" id="chkWkReboot" onchange="toggleWeeklyRebootUI(this.checked)" style="accent-color:#00e5ff;">
      <span id="lbl_wk_reboot_state">Active</span>
    </label>
  </div>
  <div id="lbl_wk_reboot_desc" style="font-size:9px; color:#88a0b8; line-height:1.4;">Clears network buffers and RAM every Sunday at 04:00 AM (or after 7 continuous days). <b>100% safe:</b> If music is playing, reboot is automatically postponed.</div>
</div>
<div id="lbl_reset_desc" style="font-size:9px; color:#888; margin-bottom:8px;">Erases Wi-Fi credentials, presets, and Spotify. Reboots into Setup mode (192.168.4.1):</div>
<button id="btnRebootEsp" type="button" class="btn-sleep" style="border-color:#00ffcc; color:#00ffcc; padding:8px 0; font-size:11px; margin-bottom:8px;" onclick="rebootEspNowUI()">🔄 REBOOT ESP32 (PRESERVE MEMORY)</button>
<button id="btnResetFactory" class="btn-sleep" style="border-color:#ff4444; color:#ff4444; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="factoryResetESP()">🔥 FACTORY RESET ESP32</button>
</div>
</div>
<button class="btn-sleep" style="width:100%; border-color:#aa66ff; color:#aa66ff; padding:10px 0; font-size:11px; margin-top:10px; margin-bottom:6px; font-weight:bold; background:#120520; display:flex; align-items:center; justify-content:center; gap:6px;" onclick="openCreditsModal()">
<span id="lbl_credits_btn">⭐ PROJECT CREDITS</span>
</button>
<button id="btnSettingsClose" class="pb-btn" style="color:#888; font-size:12px; width:100%; margin-top:4px;" onclick="closeSettings()">✖ CLOSE</button>
<div style="display:flex; justify-content:center; align-items:center; margin-top:10px;">
<span id="morrisSignatureCfg" onclick="flashSignature()" ontouchstart="flashSignature()" title="Developer & Hardware Lead" style="font-size:9px; letter-spacing:2px; color:#242424; cursor:pointer; user-select:none; transition: all 0.25s cubic-bezier(0.175, 0.885, 0.32, 1.275); font-weight:bold; padding:2px 8px; border-radius:3px; display:flex; align-items:center; gap:6px;">
  <svg width="13" height="13" viewBox="0 0 100 100" style="vertical-align:middle; flex-shrink:0; border-radius:2px;"><rect width="100" height="100" fill="#000000"/><path d="M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z" fill="#FFE600"/></svg>
  <span>morris-v</span>
</span>
</div>
</div>
</div>
<div id="optModal" class="settings-modal" onclick="if(event.target===this)closeOptModal()">
<div class="radio-container" style="border:1px solid #00e5ff; box-shadow:0 0 20px rgba(0,229,255,0.22); background:#06111a;">
<div class="modal-hdr">
<h2 id="lbl_opt_hdr" style="color:#00e5ff; margin:0; font-size:15px; letter-spacing:1px; text-shadow:0 0 10px rgba(0,229,255,0.4);">🎛️ OPTIONS &amp; COMFORT</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="closeOptModal()">✖</button>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_handoff')">
<span id="lbl_sec_handoff_hdr">🔀 ROOM HANDOFF (FOLLOW ME)</span>
<span id="sec_handoff_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_handoff" class="accordion-body">

<div id="lbl_handoff_hint" style="font-size:9px; color:#88a0b8; margin-bottom:6px; text-align:center;">Tap FROM to change speaker; tap TO to choose where the music goes.</div>
<div style="display:flex; align-items:stretch; gap:6px; margin-bottom:8px;">
<button type="button" id="btnHandoffOrigin" onclick="cycleHandoffOrigin()" style="flex:1; min-width:0; background:#001826; border:2px solid #00ff66; border-radius:6px; padding:10px 6px; color:#e0f2fe; font-family:monospace; cursor:pointer; text-align:center;">
<div id="lbl_handoff_origin_title" style="font-size:9px; color:#88a0b8; font-weight:bold; letter-spacing:1px;">FROM</div>
<div id="handoffOriginName" style="font-size:13px; color:#00ff66; font-weight:bold; margin:4px 0; overflow:hidden; text-overflow:ellipsis; white-space:nowrap;">Nothing is playing</div>
<div id="handoffOriginInfo" style="font-size:9px; color:#7dd3fc; overflow:hidden; text-overflow:ellipsis; white-space:nowrap;">Play music on a speaker first</div>
</button>
<div style="display:flex; align-items:center; font-size:20px; color:#00e5ff;">➜</div>
<button type="button" id="btnHandoffTarget" onclick="openHandoffTargetPicker()" style="flex:1; min-width:0; background:#001826; border:2px solid #00e5ff; border-radius:6px; padding:10px 6px; color:#e0f2fe; font-family:monospace; cursor:pointer; text-align:center;">
<div id="lbl_handoff_target_title" style="font-size:9px; color:#88a0b8; font-weight:bold; letter-spacing:1px;">TO</div>
<div id="handoffTargetName" style="font-size:13px; color:#00e5ff; font-weight:bold; margin:4px 0; overflow:hidden; text-overflow:ellipsis; white-space:nowrap;">--</div>
<div id="handoffTargetInfo" style="font-size:9px; color:#7dd3fc; overflow:hidden; text-overflow:ellipsis; white-space:nowrap;">No other speakers available</div>
</button>
</div>

<div id="handoffTargetPicker" style="display:none; background:#000d16; border:1px solid #0077b6; border-radius:6px; padding:6px; margin-bottom:8px; max-height:40vh; overflow-y:auto;"></div>
<div id="handoffConfirmBox" style="display:none; background:#001826; border:1px solid #00ff66; border-radius:6px; padding:8px; margin-bottom:8px; text-align:center;">
<div id="handoffConfirmText" style="font-size:11px; color:#e0f2fe; margin-bottom:8px;"></div>
<div style="display:flex; gap:8px;">
<button type="button" id="btnHandoffConfirm" class="pb-btn" style="flex:1; border-color:#00ff66; color:#00ff66; padding:9px 0; font-size:12px;" onclick="confirmHandoffTransfer()">✔ CONFIRMAR</button>
<button type="button" id="btnHandoffCancel" class="pb-btn" style="flex:1; border-color:#ff4444; color:#ff4444; padding:9px 0; font-size:12px;" onclick="cancelHandoffTransfer()">✖ CANCELAR</button>
</div>
</div>
<div id="lbl_handoff_notice" style="background:#02121d; border:1px solid #004466; border-radius:4px; padding:6px 8px; font-size:9px; color:#7dd3fc; line-height:1.4; margin-bottom:10px;">🛡️ <b>Seamless:</b> Music instantly moves to the new room, and the source speaker gently powers off into Standby showing its clock.</div>
<button id="btnExecuteHandoff" class="btn-sleep" style="display:none; border-color:#00e5ff; color:#00e5ff; background:#002436; padding:10px 0; font-size:12px; margin-bottom:0;" onclick="executeRoomHandoffUI()">⚡ TRANSFER MUSIC NOW</button>
<div id="handoffStatusMsg" style="display:none; margin-top:8px; font-size:11px; text-align:center; font-weight:bold;"></div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_sleep')">
<span id="lbl_sec_sleep_hdr">⏱️ SLEEP TIMER</span>
<span id="sec_sleep_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_sleep" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_sleep_ctrl_speaker" style="font-size:11px; color:#88a0b8;">ACTIVE SPEAKER:</span>
<span id="sleepCurrentSpeakerLabel" style="font-size:11px; color:#00e5ff; font-weight:bold;">--</span>
</div>
<div id="sleepStatusBanner" style="display:none; background:#001826; border:1px solid #005080; border-radius:4px; padding:6px 8px; margin-bottom:8px; font-size:11px; color:#00ffcc; text-align:center; font-weight:bold;">
⏱️ Apagado automático en: <span id="sleepTimerValue">--</span>
</div>
<div style="display:grid; grid-template-columns: repeat(3, 1fr); gap:6px; margin-bottom:6px;">
<button class="btn-sleep" id="btnSleep15" style="border-color:#0077b6; color:#f0f6fc; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="setSleep(15)">15 MIN</button>
<button class="btn-sleep" id="btnSleep30" style="border-color:#0077b6; color:#f0f6fc; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="setSleep(30)">30 MIN</button>
<button class="btn-sleep" id="btnSleep60" style="border-color:#0077b6; color:#f0f6fc; padding:8px 0; font-size:11px; margin-bottom:0;" onclick="setSleep(60)">60 MIN</button>
</div>
<button id="btnSleepOff" class="btn-sleep" style="border-color:#ff4444; color:#ff4444; padding:6px 0; font-size:11px; margin-bottom:0;" onclick="setSleep(0)">✖ CANCEL TIMER</button>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_clock')">
<span id="lbl_sec_clock_hdr">🕒 STANDBY OLED CLOCK</span>
<span id="sec_clock_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_clock" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_clock_ctrl_speaker" style="font-size:11px; color:#88a0b8;">ACTIVE SPEAKER:</span>
<span id="clockCurrentSpeakerLabel" style="font-size:11px; color:#00e5ff; font-weight:bold;">--</span>
</div>
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
<span id="lbl_clock_display_enable" style="font-size:11px; color:#88a0b8;">Show time on display:</span>
<label style="font-size:11px; color:#00e5ff; cursor:pointer; display:flex; align-items:center; gap:4px;">
<input type="checkbox" id="chkClockDisplay" onchange="toggleClockDisplaySetting(this.checked)" style="accent-color:#00e5ff;"> <span id="lbl_clock_display_active">Active</span>
</label>
</div>
<div id="clockStatusNotice" style="font-size:9px; color:#88a0b8; line-height:1.4;">Controls internet time display on the front OLED screen when in Standby (compatible with ST20, ST30, and Wave).</div>
<div style="margin-top:10px; padding-top:8px; border-top:1px solid #00385c;">
<div style="font-size:11px; color:#88a0b8; margin-bottom:4px;">🌍 TIME ZONE (alarms, logs and clock):</div>
<select id="cfg_timezone" onchange="saveTimeZone(this.value)" style="width:100%; font-size:11px; background:#000; color:#00e5ff; border:1px solid #00385c; border-radius:4px; padding:5px;">
<option value="UTC0">UTC</option>
<option value="HST10">Hawaii (UTC-10)</option>
<option value="AKST9AKDT,M3.2.0,M11.1.0">Alaska</option>
<option value="PST8PDT,M3.2.0,M11.1.0">US/Canada Pacific</option>
<option value="MST7">Arizona (UTC-7)</option>
<option value="MST7MDT,M3.2.0,M11.1.0">US/Canada Mountain</option>
<option value="CST6CDT,M3.2.0,M11.1.0">US/Canada Central</option>
<option value="CST6">Mexico City / Central America (UTC-6)</option>
<option value="EST5EDT,M3.2.0,M11.1.0">US/Canada Eastern</option>
<option value="<-05>5">Bogota / Lima (UTC-5)</option>
<option value="AST4">Caribbean (UTC-4)</option>
<option value="<-04>4<-03>,M9.1.6/24,M4.1.6/24">Santiago</option>
<option value="<-03>3">Buenos Aires / Sao Paulo (UTC-3)</option>
<option value="GMT0BST,M3.5.0/1,M10.5.0">London / Dublin / Lisbon</option>
<option value="CET-1CEST,M3.5.0,M10.5.0/3">Central Europe (Madrid, Paris, Berlin, Rome)</option>
<option value="EET-2EEST,M3.5.0/3,M10.5.0/4">Eastern Europe (Athens, Helsinki)</option>
<option value="<+03>-3">Moscow / Istanbul / Riyadh (UTC+3)</option>
<option value="<+04>-4">Dubai (UTC+4)</option>
<option value="IST-5:30">India (UTC+5:30)</option>
<option value="<+07>-7">Bangkok / Jakarta (UTC+7)</option>
<option value="CST-8">China / Singapore / Perth (UTC+8)</option>
<option value="JST-9">Japan / Korea (UTC+9)</option>
<option value="AEST-10AEDT,M10.1.0,M4.1.0/3">Sydney / Melbourne</option>
<option value="NZST-12NZDT,M9.5.0,M4.1.0/3">New Zealand</option>
<option value="custom">Custom (POSIX TZ string)...</option>
</select>
</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_alarm')">
<span id="lbl_sec_alarm_hdr">⏰ AUTONOMOUS ALARM (ESP32)</span>
<span id="sec_alarm_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_alarm" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_alarm_ctrl_speaker" style="font-size:11px; color:#88a0b8;">ACTIVE SPEAKER:</span>
<span id="alarmCurrentSpeakerLabel" style="font-size:11px; color:#00e5ff; font-weight:bold;">--</span>
</div>
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_alarm_status_title" style="font-size:11px; color:#ddd; font-weight:bold;">ALARM STATUS:</span>
<span id="alarmStatusBadge" style="font-size:10px; font-weight:bold; padding:3px 10px; border-radius:3px; border:1px solid #005080; background:#001826; color:#00e5ff; letter-spacing:1px;">OFF</span>
</div>
<div id="alarmInfoNotice" style="font-size:9px; color:#00e5ff; margin-bottom:8px; line-height:1.4; display:none;"></div>
<div id="lbl_alarm_time_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">WAKE-UP TIME (HH:MM):</div>
<input type="time" id="cfg_alarm_time" value="07:00" style="width:100%; margin-bottom:8px; background:#000d16; border:1px solid #0077b6; color:#fff; padding:8px; font-family:monospace; font-size:13px; box-sizing:border-box; border-radius:3px;">
<div style="display:flex; justify-content:space-between; gap:8px; margin-bottom:8px;">
<div style="flex:1;">
<div id="lbl_alarm_preset_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">PRESET:</div>
<select id="cfg_alarm_preset" style="width:100%; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<option value="1">Preset 1</option>
<option value="2">Preset 2</option>
<option value="3">Preset 3</option>
<option value="4">Preset 4</option>
<option value="5">Preset 5</option>
<option value="6">Preset 6</option>
</select>
</div>
<div style="flex:1;">
<div id="lbl_alarm_vol_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">TARGET VOLUME:</div>
<select id="cfg_alarm_vol" style="width:100%; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<option value="25">25% (Seguro)</option>
<option value="30">30% (Suave)</option>
<option value="35">35% (Medium)</option>
<option value="45">45% (Fuerte)</option>
<option value="60">60% (Max)</option>
</select>
</div>
</div>
<div style="margin-bottom:8px;">
<div id="lbl_alarm_mode_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">RECURRENCE / MODE:</div>
<select id="cfg_alarm_mode" style="width:100%; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<option value="3">Every day (Daily)</option>
<option value="2">Monday to Friday (Weekdays)</option>
<option value="1">Once (auto-disable)</option>
</select>
</div>
<div style="margin-bottom:8px;">
<div id="lbl_alarm_autooff_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">AUTO-OFF IF NOBODY ATTENDS IT:</div>
<select id="cfg_alarm_autooff" style="width:100%; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<option value="15">After 15 minutes</option>
<option value="30" selected>After 30 minutes (recommended)</option>
<option value="60">After 60 minutes</option>
<option value="0">Never</option>
</select>
</div>
<div id="lbl_alarm_ramp_notice" style="background:#02121d; border:1px solid #004466; border-radius:4px; padding:6px 8px; margin-bottom:10px; font-size:9px; color:#7dd3fc; line-height:1.4;">🛡️ <b>Safe Ramp:</b> Starts at 25% to prevent startling, gradually rising to target volume.</div>
<div style="display:flex; gap:8px;">
<button id="btnAlarmConfirm" class="btn-sleep" style="flex:2; border-color:#00e5ff; color:#00e5ff; background:#002436; padding:9px 0; font-size:11px; margin-bottom:0;" onclick="saveAlarmSettingsUI(1)">🔔 SAVE &amp; ACTIVATE</button>
<button id="btnAlarmOff" class="btn-sleep" style="flex:1; border-color:#ff4444; color:#ff4444; background:#1a0505; padding:9px 0; font-size:11px; margin-bottom:0; display:none;" onclick="saveAlarmSettingsUI(0)">✖ TURN OFF</button>
</div>
<button id="btnAlarmDelete" class="btn-sleep" style="width:100%; border-color:#884444; color:#ff8888; background:#140606; padding:7px 0; font-size:10px; margin:8px 0 0 0; display:none;" onclick="deleteAlarmUI()">🗑️ DELETE ALARM</button>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_comfort')">
<span id="lbl_sec_comfort_hdr">🛡️ ACOUSTIC COMFORT (SAFE VOLUME)</span>
<span id="sec_comfort_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_comfort" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:8px;">
<span id="lbl_comfort_enable" style="font-size:11px; color:#88a0b8;">Turn-on protection:</span>
<label style="font-size:11px; color:#00e5ff; cursor:pointer; display:flex; align-items:center; gap:4px;">
<input type="checkbox" id="chkSafeVolEnable" style="accent-color:#00e5ff;"> <span id="lbl_comfort_active">Active</span>
</label>
</div>
<div style="margin-bottom:8px;">
<div id="lbl_comfort_limit_title" style="font-size:10px; color:#00e5ff; margin-bottom:3px; font-weight:bold;">MAX SAFE VOLUME:</div>
<select id="cfg_safe_vol_lvl" style="width:100%; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:8px; font-family:monospace; font-size:11px; box-sizing:border-box; border-radius:3px;">
<option value="20">20% (Very Gentle)</option>
<option value="25">25% (Gentle)</option>
<option value="30">30% (Recommended)</option>
<option value="35">35% (Medium)</option>
<option value="40">40% (High)</option>
</select>
</div>
<div id="lbl_comfort_notice" style="background:#02121d; border:1px solid #004466; border-radius:4px; padding:6px 8px; margin-bottom:10px; font-size:9px; color:#7dd3fc; line-height:1.4;">🛡️ <b>Hearing Protection:</b> If a speaker wakes up from Standby with excessive volume (e.g. previous party at 80%), the ESP32 instantly clamps the volume to the safe configured limit.</div>
<button id="btnSaveSafeVol" class="btn-sleep" style="width:100%; border-color:#00e5ff; color:#00e5ff; background:#002436; padding:9px 0; font-size:11px; margin-bottom:0;" onclick="saveSafeVolumeUI()">💾 SAVE SETTING</button>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_bass')">
<span id="lbl_sec_bass_hdr">🔊 BASS CONTROL &amp; NIGHT MODE</span>
<span id="sec_bass_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_bass" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_bass_ctrl_speaker" style="font-size:11px; color:#88a0b8;">ACTIVE SPEAKER:</span>
<span id="bassCurrentSpeakerLabel" style="font-size:11px; color:#00e5ff; font-weight:bold;">--</span>
</div>
<div id="bassNoCaps" style="display:none; background:#1a1200; border:1px solid #665200; border-radius:4px; padding:8px; font-size:10px; color:#ffd966; line-height:1.4; margin-bottom:6px;"></div>
<div id="bassControls">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px;">
<span id="lbl_bass_level_title" style="font-size:10px; color:#00e5ff; font-weight:bold;">DSP BASS LEVEL:</span>
<span id="bassValLabel" style="font-size:11px; color:#00ffcc; font-weight:bold;">0 dB (Normal)</span>
</div>
<div style="display:flex; align-items:center; gap:8px; margin-bottom:10px;">
<span style="font-size:10px; color:#888;">-9dB</span>
<input type="range" id="bassSlider" min="-9" max="0" step="1" value="0" oninput="previewBassUI(this.value)" onchange="setSpeakerBassUI(this.value)" style="flex:1; accent-color:#00e5ff;">
<span style="font-size:10px; color:#888;">0dB</span>
</div>
<div style="display:grid; grid-template-columns: repeat(3, 1fr); gap:6px; margin-bottom:8px;">
<button type="button" id="btnBassNormal" class="btn-sleep" style="border-color:#00ff66; color:#00ff66; background:#001a09; padding:8px 0; font-size:10px; margin-bottom:0;" onclick="setSpeakerBassUI(0)">🔊 NORMAL (0dB)</button>
<button type="button" id="btnBassNight" class="btn-sleep" style="border-color:#00e5ff; color:#00e5ff; background:#001c2a; padding:8px 0; font-size:10px; margin-bottom:0;" onclick="setSpeakerBassUI(-6)">🌙 NIGHT (-6dB)</button>
<button type="button" id="btnBassMin" class="btn-sleep" style="border-color:#ffaa00; color:#ffaa00; background:#1c1200; padding:8px 0; font-size:10px; margin-bottom:0;" onclick="setSpeakerBassUI(-9)">🔇 MIN (-9dB)</button>
</div>
<div id="lbl_bass_notice" style="background:#02121d; border:1px solid #004466; border-radius:4px; padding:6px 8px; font-size:9px; color:#7dd3fc; line-height:1.4;">🌙 <b>DSP Night Mode:</b> Attenuates sub-bass resonance directly inside the Bose amplifier (port 8090 /bass) for late-night listening without disturbing adjacent rooms.</div>
</div>
</div>
</div>
<div class="accordion-item" style="border: 1px solid #0077b6; border-radius:4px; margin-bottom:8px; background:#081622;">
<button type="button" class="accordion-hdr" style="color:#f0f6fc; display:flex; justify-content:space-between; align-items:center;" onclick="toggleAccordion('sec_bt')">
<span id="lbl_sec_bt_hdr">🔵 BLUETOOTH</span>
<span id="sec_bt_arrow" class="acc-arrow" style="color:#00e5ff;">▶</span>
</button>
<div id="sec_bt" class="accordion-body">
<div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:6px; padding-bottom:6px; border-bottom:1px solid #00385c;">
<span id="lbl_bt_ctrl_speaker" style="font-size:11px; color:#88a0b8;">SPEAKER IN CONTROL:</span>
<span id="btCurrentSpeakerLabel" style="font-size:11px; color:#00e5ff; font-weight:bold;">--</span>
</div>
<div style="display:grid; grid-template-columns: 1fr 1fr; gap:6px; margin-bottom:8px;">
<button type="button" id="btnBtPair" class="btn-sleep" style="border-color:#3b82f6; color:#93c5fd; background:#0b1630; padding:9px 0; font-size:10px; margin-bottom:0;" onclick="btPairUI()">📲 PAIR</button>
<button type="button" id="btnBtClear" class="btn-sleep" style="border-color:#ff6666; color:#ff9999; background:#200a0a; padding:9px 0; font-size:10px; margin-bottom:0;" onclick="btClearUI()">🗑️ CLEAR PAIRED</button>
</div>
<div id="btStatus" style="font-size:10px; color:#7dd3fc; min-height:12px; margin-bottom:6px;"></div>
<div id="lbl_bt_notice" style="background:#02121d; border:1px solid #004466; border-radius:4px; padding:6px 8px; font-size:9px; color:#7dd3fc; line-height:1.4;">
<b>Pair</b> puts the speaker in pairing mode (blinking blue light) so your phone can find it, without touching its button. <b>Clear paired</b> forgets all phones stored in that speaker.
</div>
</div>
</div>
<button id="btnOptClose" class="pb-btn" style="color:#00e5ff; border-color:#0077b6; font-size:12px; width:100%; margin-top:8px; background:#001b2a;" onclick="closeOptModal()">✖ CLOSE</button>
</div>
</div>
</div>
</div>
<div id="radioModal" class="settings-modal">
<div class="radio-container">
<div class="modal-hdr">
<h2 id="lbl_radio_hdr" style="color:#00aaff; margin:0; font-size:15px; letter-spacing:1px;">📻 GLOBAL RADIO (12 SLOTS)</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="closeRadioModal()">✖</button>
</div>
<div style="display:flex; gap:6px; width:100%; margin-bottom:8px;">
<select id="radioRegionSelect" class="speaker-selector" style="margin:0; flex:1; font-size:11px; padding:8px;" onchange="loadRegionalStations(this.value)">
<option value="MX">🇲🇽 Mexico (Top 12)</option>
<option value="US">🇺🇸 United States</option>
<option value="ES">🇪🇸 Spain</option>
<option value="CO">🇨🇴 Colombia</option>
<option value="AR">🇦🇷 Argentina</option>
<option value="TOP">🌎 Global Top</option>
</select>
</div>
<div style="display:flex; gap:6px; width:100%; margin-bottom:10px;">
<input type="text" id="radioSearchInput" placeholder="SEARCH (e.g. Reactor, Pop, Jazz)..." style="flex:1; background:#000; border:1px solid #333; color:#00aaff; padding:8px; font-family:monospace; font-size:11px; border-radius:3px; outline:none;" onkeypress="if(event.key==='Enter') searchRadioStations()">
<button class="pb-btn" style="border-color:#00aaff; color:#00aaff; font-size:11px; padding:0 12px;" onclick="searchRadioStations()">🔎</button>
</div>
<div id="radioStationsList" style="width:100%; display:flex; flex-direction:column; gap:6px; max-height:48vh; overflow-y:auto; margin-bottom:10px;">
</div>

<div style="width:100%; border:1px solid #004466; border-radius:4px; background:#02121d; margin-bottom:10px; box-sizing:border-box;">
<button type="button" id="btnRadioUrlToggle" class="pb-btn" style="width:100%; border:none; color:#00aaff; font-size:11px; text-align:left;" onclick="let b=document.getElementById('radioUrlBox'); b.style.display=(b.style.display==='block')?'none':'block';">➕ RADIO POR URL (PRESET PROPIO)</button>
<div id="radioUrlBox" style="display:none; padding:8px;">
<input type="text" id="radioUrlName" placeholder="Name (e.g. My radio)" style="width:100%; box-sizing:border-box; background:#000; border:1px solid #333; color:#00aaff; padding:7px; font-family:monospace; font-size:11px; border-radius:3px; margin-bottom:5px;">
<input type="text" id="radioUrlStream" placeholder="http://server/stream.mp3" style="width:100%; box-sizing:border-box; background:#000; border:1px solid #333; color:#00aaff; padding:7px; font-family:monospace; font-size:11px; border-radius:3px; margin-bottom:5px;">
<input type="text" id="radioUrlImage" placeholder="Image (optional): http://.../logo.png" style="width:100%; box-sizing:border-box; background:#000; border:1px solid #333; color:#00aaff; padding:7px; font-family:monospace; font-size:11px; border-radius:3px; margin-bottom:5px;">
<div style="display:flex; gap:6px;">
<select id="radioUrlSlot" style="flex:1; background:#000d16; border:1px solid #005080; color:#00e5ff; padding:7px; font-family:monospace; font-size:11px; border-radius:3px;">
<option value="1">Preset 1</option><option value="2">Preset 2</option><option value="3">Preset 3</option>
<option value="4">Preset 4</option><option value="5">Preset 5</option><option value="6">Preset 6</option>
</select>
<button type="button" id="btnRadioUrlSave" class="pb-btn" style="flex:1; border-color:#ff8800; color:#ff8800; font-size:11px;" onclick="saveCustomRadioUrl()">💾 SAVE</button>
</div>
<div id="lbl_radio_url_note" style="font-size:9px; color:#7dd3fc; margin-top:6px; line-height:1.4;">Use <b>http://</b> streams (MP3/AAC). The speaker is old and may fail with https. The speaker plays the radio directly (native radio) and it can be saved again by holding the preset 3 s.</div>
</div>
</div>
<button id="btnRadioClose" class="pb-btn" style="color:#888; font-size:12px; width:100%;" onclick="closeRadioModal()">✖ CLOSE</button>
</div>
</div>
<div id="guideModal" class="settings-modal">
<div class="radio-container" style="max-height:85vh; display:flex; flex-direction:column;">
<div class="modal-hdr">
<h2 id="lbl_guide_hdr" style="color:#ffcc00; margin:0; font-size:15px; letter-spacing:1px;">📖 MANUAL &amp; SETUP</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="document.getElementById('guideModal').style.display='none'">✖</button>
</div>
<div style="font-size:11px; color:#ddd; line-height:1.5; text-align:left; overflow-y:auto; padding-right:4px;">
<div id="guideContentEN">
<div style="background:#05141a; border:1px solid #00aaff; padding:9px 10px; margin-bottom:8px; border-radius:5px; box-shadow:0 0 10px rgba(0,170,255,0.25); text-align:center;">
<span style="color:#00ffff; font-size:12px; font-weight:bold; letter-spacing:1px;">☁️ YOUR 100% LOCAL BOSE CLOUD (24/7)</span><br>
<span style="color:#eee; font-size:10px; line-height:1.4; display:block; margin-top:3px;">
By configuring these simple steps, it is exactly like having the original Bose Cloud servers running 24 hours a day inside your own home: <b>100% autonomous, private, and forever</b>, with zero reliance on cloud outages or discontinued services.
</span>
</div>
<div style="background:#1a1400; border:1px solid #ffcc00; padding:8px 10px; margin-bottom:8px; border-radius:5px; font-size:10px; color:#eee; line-height:1.45;">
<b style="color:#ffcc00;">🟡 NATIVE MODE (gear &gt; Mode &amp; speakers)</b><br>
The STPro does what the Bose cloud used to do: each speaker has its own Spotify and its presets are stored NATIVELY on the speaker, which plays them by itself. Presets are shared by the whole house (per account): save what is playing by holding a preset 3 s (beep) or from this WebApp and the STPro copies it to the others. A speaker that was off gets them back when it returns.<br>
Automatic Bose account: if any speaker keeps its original Bose account, the STPro adopts it and passes it to the others (one by one, in standby; each restarts ~1 min). If there is none, it uses the STPro one. A speaker with an account (🔵) can also be <b>Re-pointed</b> by hand in <b>Mode &amp; speakers</b>.<br>
<span style="color:#ffcc00;">Note:</span> this mode is <b>100% local</b>: the speaker reaches the STPro by its IP, with no internet needed for names. sslip.io / nip.io names remain only as a fallback under <b>Advanced</b>.
</div>
<div style="background:#0a180d; border:1px solid #1db954; padding:9px 10px; margin-bottom:8px; border-radius:5px; box-shadow:0 0 8px rgba(29,185,84,0.2);">
<b style="color:#1db954; font-size:12px;">1. LINK SPOTIFY</b><br>
Linking your account lets the physical buttons 1 to 6 of your speakers play your Spotify playlists <b>on their own, with no phone and no app open</b>.<br>
<div style="background:#002211; border:1px solid #00ff66; border-radius:4px; padding:6px 8px; margin:6px 0; color:#00ffcc; font-size:10px; line-height:1.4;">
<b>🛡️ NO SPEAKER FIRMWARE CHANGES:</b> the speakers keep their factory firmware. The STPro only uses the speakers' own local interfaces.
</div>
<div style="margin-top:8px; font-size:10.5px; color:#ffaa00; font-weight:bold;">⚙️ YOUR OWN SPOTIFY APP (recommended):</div>
• Go to <b style="color:#fff;">developer.spotify.com/dashboard</b> and sign in with your Spotify account (it must be <b>Premium</b>).<br>
• Click <b>Create app</b> and fill in:<br>
&nbsp;&nbsp;1. <b>App name:</b> any name, for example <code>S_TOUCH_PRO</code><br>
&nbsp;&nbsp;2. <b>Redirect URI:</b> <code style="color:#00ffcc;">https://morris-v.github.io/S_TOUCH_PRO/callback.html</code> exactly (also shown, with a copy button, in ⚙ ➔ <b>SPOTIFY OPTIONS</b>)<br>
&nbsp;&nbsp;3. <b>APIs used:</b> tick <b>Web API</b>.<br>
• Accept the terms and click <b>Save</b>.<br>
• <b style="color:#ff6666;">Required:</b> open the <b>User Management</b> tab of your app and add <b>your own name and the email of your Spotify account</b> (and of anyone else who will link, up to 5). Without this Spotify answers <b>403</b> and nothing plays.<br>
• In <b>Basic Information</b> copy the <b>Client ID</b>.<br>
• In ⚙ ➔ <b>SPOTIFY OPTIONS</b>: paste the <b>Client ID</b>. The <b>Client Secret</b> is not needed (leave it empty). Click <b>SAVE</b>, then <b>LINK</b>, and accept every permission on the Spotify page.<br>
• The sign-in page only forwards the one-time code back to your STPro on your home network. Tokens are stored only in your ESP32.<br>
<div style="margin-top:8px; font-size:10.5px; color:#fff; font-weight:bold;">🟢 1-CLICK (only if this build has a public Client ID):</div>
• If the green <b>[ 🟢 CONNECT WITH SPOTIFY ]</b> button is shown, it uses a shared app. Spotify limits apps in development mode to 5 listed users, so your own app is the reliable option.
</div>
<div style="background:#181000; border:1px solid #ffaa00; padding:8px 10px; margin-bottom:8px; border-radius:5px; box-shadow:0 0 8px rgba(255,170,0,0.2);">
<b style="color:#ffaa00; font-size:11px;">2. PAIR NEW OR RESET SPEAKERS</b><br>
• Factory-reset the speaker, then in ⚙ ➔ <b>MODE &amp; SPEAKERS</b> ➔ <b>➕ NEW OR RESET SPEAKER</b> click <b>SCAN</b> and <b>SET UP</b>: the STPro joins the speaker setup network and gives it your Wi-Fi, a name, the account and the server address. The STPro is off your network for about 2 minutes meanwhile.<br>
• <b>💡 If it doesn't respond in Spotify:</b> Unplug for 15s, reconnect, and cast any track from the official Spotify app for 2s to wake the chipset.
</div>
<div style="background:#15051a; border:1px solid #cc44ff; padding:7px 10px; margin-bottom:8px; border-radius:5px;">
<b style="color:#cc44ff; font-size:11px;">3. PHYSICAL PRESETS & SET BUTTON</b><br>
• <b>Physical Buttons (1–6):</b> Fully operational. Press them on your speaker to play immediately.<br>
• <b>Extra presets (11–66):</b> 6 more presets, WebApp only (the speaker does not have them). Stored in the STPro.<br>
• <b>Save with official BEEP:</b> Hold <b>SET</b> for 1 sec in the WebApp until it turns red and tap the preset where you want to save. The speaker will sound the <b>original BEEP</b> confirming it has been saved.<br>
• <b>Save from the speaker (Native mode):</b> with something playing (Spotify or a radio, including one from the <b>RAD</b> search), hold a physical preset for <b>3 s</b> until the beep. It is saved there and the STPro copies it to the other speakers with the same account. A short press only plays what it already has.
</div>
<div style="background:#180505; border:1px solid #ff4444; padding:7px 10px; margin-bottom:0; border-radius:5px;">
<b style="color:#ff4444; font-size:11px;">4. FACTORY RESET:</b> ST10/20/30: <b>1</b> and <b>Vol(-)</b> for 10s. Portable: <b>AUX</b> and <b>Vol(-)</b>. Wave/ST300: <b>Vol(-)</b> and <b>Mute</b>.
</div>
</div>
</div>
<button id="btnGuideClose" class="pb-btn" style="color:#888; font-size:12px; width:100%; margin-top:8px;" onclick="document.getElementById('guideModal').style.display='none'">✖ CLOSE MANUAL</button>
</div>
</div>
<div id="creditsModal" class="settings-modal">
<div class="radio-container">
<div class="modal-hdr">
<h2 id="lbl_credits_hdr" style="color:#aa66ff; margin:0; font-size:15px; letter-spacing:1px;">⭐ PROJECT CREDITS</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="document.getElementById('creditsModal').style.display='none'">✖</button>
</div>
<div style="font-size:11px; color:#ddd; line-height:1.5; text-align:left;">
<div id="creditsContentEN">
<div class="morris-card" style="display:flex; align-items:center; gap:12px;">
<svg width="48" height="48" viewBox="0 0 100 100" style="flex-shrink:0; border-radius:8px; background:#000; border:1px solid #ffcc00; box-shadow:0 0 10px rgba(255,204,0,0.3);">
  <rect width="100" height="100" fill="#000000"/>
  <path d="M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z" fill="#FFE600"/>
</svg>
<div style="flex:1;">
<div class="morris-title">
<span>morris-v</span>
<span style="font-size:9px; background:#ffcc00; color:#000; padding:2px 6px; border-radius:3px; font-weight:bold; letter-spacing:1px; -webkit-text-fill-color:#000;">ARCHITECT</span>
</div>
<div style="color:#ffdd88; font-size:10px; margin-top:3px; font-weight:bold;">Developer · github.com/morris-v</div>
<div style="color:#bbb; font-size:9.5px; margin-top:3px; line-height:1.35;">Idea and architecture of the project, testing on real SoundTouch speakers, physical preset verification, audio checks and project direction.</div>
</div>
</div>
<div style="background:#05101a; border:1px solid #00aaff; border-radius:5px; padding:10px; margin-bottom:8px;">
<div style="color:#00ffcc; font-weight:bold; font-size:13px; margin-bottom:2px;">⚡ ANTIGRAVITY AI (Google DeepMind)</div>
<div style="color:#bbb; font-size:10px;"><b>Advanced Agentic Coding & Systems Engineering</b></div>
<div style="color:#888; font-size:10px; margin-top:3px;">Reverse engineering of Bose protocols (Gabbo WS 8080, UPnP AVTransport with DIDL-Lite injection, Marge server emulation, and BMX catalog), autonomous Spotify ZeroConf injector (Port 8200), Hi-Fi Zero-RAM Web UI, and 160MHz thermal optimization.</div>
</div>
<div style="background:#100a05; border:1px solid #d97757; border-radius:5px; padding:10px; margin-bottom:8px;">
<div style="color:#d97757; font-weight:bold; font-size:13px; margin-bottom:2px;">✳️ CLAUDE (Anthropic)</div>
<div style="color:#bbb; font-size:10px;"><b>Code review, real-network debugging and native Native mode</b></div>
<div style="color:#888; font-size:10px; margin-top:3px;">Forensic review of the firmware and speaker logs, 100% local native Spotify (token through Marge without DNS), native presets shared per account like the original cloud, automatic Bose account, save anti-echo, preset restore after a power cut and testing on real speakers.</div>
</div>
<div style="background:#180d00; border:1px solid #ff8800; border-radius:5px; padding:10px; margin-bottom:8px; box-shadow:0 0 10px rgba(255,136,0,0.25);">
<div style="color:#ff8800; font-weight:bold; font-size:12px; margin-bottom:2px;">🛡️ SoundTouch Global Reverse Engineering Community</div>
<div style="color:#aaa; font-size:10px;">Community research on TCP sockets, NVRAM parameters, safety checks, and hardware preservation.</div>
</div>
<div style="background:#001424; border:1px solid #00aaff; border-radius:5px; padding:10px; margin-bottom:8px; box-shadow:0 0 10px rgba(0,170,255,0.25);">
<div style="color:#00aaff; font-weight:bold; font-size:12px; margin-bottom:2px;">📻 Radio-Browser.info Community</div>
<div style="color:#aaa; font-size:10px;">Open-source radio platform providing access to thousands of worldwide audio streams.</div>
</div>
<div style="background:#181200; border:1px solid #ffcc00; border-radius:5px; padding:10px; box-shadow:0 0 10px rgba(255,204,0,0.25);">
<div style="color:#ffcc00; font-weight:bold; font-size:12px; margin-bottom:2px; display:flex; align-items:center; gap:6px;">
  <svg width="18" height="18" viewBox="0 0 100 100" style="vertical-align:middle; flex-shrink:0;"><circle cx="50" cy="50" r="48" fill="#000000" stroke="#ff5500" stroke-width="2.5"/><path d="M 23.50,23.33 L 24.86,24.69 L 40.49,49.83 L 48.98,63.76 L 51.36,68.86 L 51.70,73.61 L 50.34,77.69 L 47.28,81.43 L 41.85,84.14 L 36.75,84.48 L 32.33,83.12 L 27.58,79.05 L 25.54,74.63 L 25.54,69.19 L 28.26,63.76 L 30.98,61.38 L 33.69,60.02 L 36.07,59.34 L 40.15,59.34 L 40.49,58.66 L 20.10,25.37 L 23.50,23.33 Z M 37.43,63.76 L 41.17,64.10 L 43.21,65.12 L 45.92,67.84 L 46.94,70.55 L 46.94,72.93 L 45.58,76.33 L 43.55,78.37 L 40.83,79.73 L 36.41,79.73 L 34.03,78.71 L 31.99,77.01 L 30.30,73.95 L 30.30,69.87 L 31.65,67.16 L 34.37,64.78 L 37.43,63.76 Z M 52.72,15.52 L 61.55,15.86 L 68.35,16.88 L 77.52,19.59 L 79.90,20.95 L 77.86,24.35 L 69.70,21.63 L 60.19,19.93 L 46.94,20.27 L 40.83,21.29 L 30.98,24.35 L 28.94,20.95 L 29.96,20.27 L 41.17,16.88 L 52.72,15.52 Z M 51.02,43.38 L 58.49,43.38 L 62.91,44.05 L 65.29,45.07 L 62.91,48.81 L 57.13,47.79 L 52.04,47.79 L 45.92,48.81 L 43.88,44.73 L 51.02,43.38 Z M 49.66,29.45 L 62.23,29.79 L 72.76,32.84 L 70.38,36.58 L 58.15,33.86 L 48.30,34.20 L 38.45,36.58 L 36.07,32.84 L 40.83,31.14 L 49.66,29.45 Z" fill="#ffffff" fill-rule="evenodd"/></svg>
  <span>TRIBUTE TO BOSE CORPORATION & SOUNDTOUCH</span>
</div>
<div style="color:#aaa; font-size:10px; line-height:1.4;">
In tribute and recognition to the acoustic engineers and hardware designers at <b>Bose Corporation</b>. They crafted a legendary audio ecosystem with timeless acoustic fidelity that deserves to endure forever. This project was conceived to keep their masterpiece alive.<br><br><i>S_TOUCH_PRO is an independent, non-commercial project. Bose does not in any way endorse, approve of, or sponsor it. Bose and SoundTouch are trademarks of Bose Corporation.</i>
</div>
</div>
</div>
</div>
<button id="btnCreditsClose" class="pb-btn" style="color:#888; font-size:12px; width:100%; margin-top:8px;" onclick="document.getElementById('creditsModal').style.display='none'">✖ CLOSE CREDITS</button>
</div>
</div>
<div id="addSpeakerModal" class="settings-modal">
<div class="radio-container">
<div class="modal-hdr">
<h2 id="lbl_add_speaker_hdr" style="color:#00ffcc; margin:0; font-size:15px; letter-spacing:1px;">➕ ADD BOSE SPEAKER</h2>
<button class="pb-btn" style="color:#888; font-size:14px; padding:2px 8px;" onclick="document.getElementById('addSpeakerModal').style.display='none'">✖</button>
</div>
<div style="font-size:11px; color:#ddd; line-height:1.4; text-align:left;">
<div style="background:#05101a; border:1px solid #00aaff; border-radius:5px; padding:8px; margin-bottom:8px;">
<div id="lbl_addspk_step1_title" style="color:#00aaff; font-weight:bold; font-size:11px;">1️⃣ SETUP MODE (AMBER)</div>
<div id="lbl_addspk_step1_desc" style="color:#aaa; font-size:10px;">• <b>ST 10/20/30:</b> Hold <b>2</b> and <b>Vol (-)</b> for 5s.<br>• <b>Portable/Wave:</b> Press <b>Setup/Wi-Fi</b> until the amber icon appears.</div>
</div>
<div style="background:#0a0515; border:1px solid #aa66ff; border-radius:5px; padding:8px; margin-bottom:8px;">
<div id="lbl_addspk_step2_title" style="color:#aa66ff; font-weight:bold; font-size:11px;">2️⃣ CONNECT PHONE TO BOSE WI-FI</div>
<div id="lbl_addspk_step2_desc" style="color:#aaa; font-size:10px;">Connect to the Wi-Fi network broadcast by the speaker (<i>Bose SoundTouch Wi-Fi...</i>).</div>
</div>
<div style="background:#001a11; border:1px solid #00ff66; border-radius:5px; padding:8px; margin-bottom:8px;">
<div id="lbl_addspk_step3_title" style="color:#00ff66; font-weight:bold; font-size:11px;">3️⃣ ASSIGN WI-FI NETWORK</div>
<a id="linkWizardSetup" href="http://192.168.1.1" target="_blank" class="btn-sleep" style="border-color:#00ff66; color:#00ff66; text-decoration:none; text-align:center; padding:8px; font-weight:bold; font-size:11px; display:block; margin:4px 0; background:#002211;">🌐 OPEN SETUP (192.168.1.1)</a>
<div id="lbl_addspk_step3_desc" style="color:#888; font-size:9px;">Select your Wi-Fi and enter the password.</div>
</div>
<div style="background:#001818; border:1px solid #00ffcc; border-radius:5px; padding:8px; margin-bottom:8px;">
<div id="lbl_addspk_step4_title" style="color:#00ffcc; font-weight:bold; font-size:11px;">4️⃣ AUTOMATIC PAIRING</div>
<button id="btnWizardFinish" class="btn-sleep" style="border-color:#00ffcc; color:#00ffcc; background:#002424; padding:9px 0; font-size:11px; font-weight:bold; width:100%; margin:4px 0 0 0;" onclick="finishAddSpeakerWizard()">⚡ SCAN &amp; PAIR SPEAKER</button>
</div>
</div>
<button id="btnWizardClose" class="pb-btn" style="color:#888; font-size:12px; width:100%; margin-top:8px;" onclick="document.getElementById('addSpeakerModal').style.display='none'">✖ CLOSE WIZARD</button>
</div>
</div>
<select id="speakerSelect" class="speaker-selector">
<option value="">SCANNING...</option>
</select>
<div style="width:100%; max-width:400px; margin-top:15px; margin-bottom:8px;">
<div class="section-title" id="lbl_presets_title" style="margin:0; text-align:left;">PHYSICAL PRESETS (1–6)</div>
</div>
<div class="grid-presets" id="primaryPresetsGrid" style="display:grid; grid-template-columns: repeat(6, 1fr); gap:5px; width:100%; max-width:400px; margin-bottom:12px;">
<script>for(let i=1;i<=6;i++) document.write(`<button class="preset-btn control-ui" id="pbtn_${i}" onclick="handlePresetClick(${i})" style="border:1px solid #007730; color:#00ff66; font-size:18px; font-weight:bold; height:48px; padding:0; display:flex; align-items:center; justify-content:center; border-radius:4px;">${i}</button>`)</script>
</div>
<div id="doubleTapContainer" style="width:100%; max-width:400px; margin-top:0px; margin-bottom:15px; display:none;">
<div id="lbl_doubletap_title" class="section-title" style="margin:0 0 6px 0; text-align:left; font-size:10px; color:#ff8800; letter-spacing:1px;">PRESETS EXTRA (11–66)</div>
<div class="grid-presets" id="doubleTapPresetsGrid" style="display:grid; grid-template-columns: repeat(6, 1fr); gap:5px; width:100%; max-width:400px; margin-bottom:0;">
<script>[11,22,33,44,55,66].forEach(n => document.write(`<button class="preset-btn control-ui" id="pbtn_${n}" onclick="handlePresetClick(${n})" style="border:1px solid #884400; color:#ff8800; font-size:18px; font-weight:bold; height:48px; padding:0; display:flex; align-items:center; justify-content:center; border-radius:4px;">${n}</button>`))</script>
</div>
</div>
<div class="now-playing" style="position:relative;">

<div id="npAlarmBadge" ontouchstart="alarmBadgeTouchStart(event)" ontouchend="alarmBadgeTouchEnd(event)" ontouchcancel="alarmBadgeCancel()" ontouchmove="alarmBadgeTouchMove(event)" oncontextmenu="event.preventDefault(); return false;" onclick="alarmBadgeClick(event)" style="display:none; position:absolute; top:6px; right:6px; font-size:16px; padding:4px 6px; z-index:10; cursor:pointer; user-select:none; -webkit-user-select:none; -webkit-touch-callout:none; border-radius:6px; transition:opacity 0.2s, filter 0.2s, transform 0.95s, box-shadow 0.2s;" title="Alarm">⏰</div>
<div id="npAlarmHint" style="display:none; position:absolute; top:36px; right:6px; z-index:11; font-size:9px; font-weight:bold; letter-spacing:1px; color:#ffaa00; background:#000; border:1px solid #443300; border-radius:4px; padding:2px 5px; pointer-events:none; white-space:nowrap;"></div>
<div class="np-top-row">
<img id="npArt" class="np-art">
<div style="overflow:hidden; flex: 1;">
<div id="npStation" class="np-station"></div>
<div id="npTrack" class="np-track">AWAITING...</div>
<div id="npArtist" class="np-artist">---</div>
<div id="npExtra" class="np-extra"></div>
<div id="npSleepBadge" style="display:none; color:#00ffcc; font-size:10px; font-weight:bold; letter-spacing:1px; margin-top:6px; background:#001a1a; border:1px solid #00ffcc; padding:3px 8px; border-radius:4px; width:fit-content;">⏱️ SLEEP: <span id="sleepTimerClock">--:--</span></div>
</div>
</div>
<div id="timeContainer" style="display: none; margin-top: 15px; align-items: center; gap: 10px;">
<span id="timeCurrent" style="font-size:10px; color:#0f0; min-width:32px;">0:00</span>
<input type="range" id="trackProgress" min="0" max="100" value="0" oninput="handleSeekInput(this.value)" onchange="commitSeek(this.value)" ontouchstart="isSeeking=true" ontouchend="commitSeek(this.value)" onmousedown="isSeeking=true" onmouseup="commitSeek(this.value)">
<span id="timeTotal" style="font-size:10px; color:#555; min-width:32px;">0:00</span>
</div>
</div>
<div class="playback-controls">
<button id="btnSet" class="pb-btn btn-set control-ui" onmousedown="startSetMode()" onmouseup="cancelSetMode()" ontouchstart="startSetMode()" ontouchend="cancelSetMode()" onclick="toggleSetMode()" oncontextmenu="return false;">SET</button>
<button id="btnPrev" class="pb-btn control-ui" onclick="controlPlayback('previous')">◁</button>
<button id="btnPlayPause" class="pb-btn control-ui" style="font-size:36px; color:#555; transition: color 0.2s, text-shadow 0.2s;" onclick="controlPlayback('toggle')">▷||</button>
<button id="btnNext" class="pb-btn control-ui" onclick="controlPlayback('next')">▷</button>
<button id="btnShuffle" class="btn-shuffle control-ui" onclick="toggleShuffle()">SF</button>
<button id="btnRepeat" class="btn-shuffle control-ui" onclick="toggleRepeat()">RPT</button>
</div>
<div class="grid-sources">
<button id="src_spt" class="source-btn control-ui" onclick="toggleSptMenu()">SPT</button>
<button id="src_rad" class="source-btn control-ui" onclick="openRadioModal()">RAD</button>
<button id="src_bt" class="source-btn control-ui" onclick="onBtClick()">BT</button>
<button id="src_aux" class="source-btn control-ui" onclick="onAuxClick()">AUX</button>
<button id="src_opt" class="source-btn control-ui" onclick="openOptModal()" title="Opciones & Confort">OPT</button>
</div>
<div id="spt-menu" class="spt-wrapper" style="display: none; gap: 10px; margin-bottom: 15px;">
<button id="btn-mis-listas" class="spt-btn-tab control-ui" style="flex: 1; margin: 0;" onclick="toggleMyPlaylists()">MIS_LISTAS</button>
<button id="btn-buscar" class="spt-btn-tab control-ui" style="flex: 1; margin: 0;" onclick="openSearchModal()">🔎 SEARCH</button>
</div>
<div class="spt-wrapper" id="spt-section" style="display: none;">
<div id="spt-container" class="spt-grid"></div>
<div style="display: flex; gap: 10px; margin-top: 10px;">
<button class="spt-btn-tab" style="flex: 1; margin: 0;" onclick="loadMyPlaylists(-2)">◀ PREV</button>
<button class="spt-btn-tab" style="flex: 1; margin: 0;" onclick="loadMyPlaylists(2)">NEXT ▶</button>
</div>
</div>
<div id="volumeContainer" class="multi-vol-container"></div>
<div class="zone-container" id="zoneContainer">
<div id="lbl_link_node_title" class="section-title" style="margin-top:0;">LINK_NODE_</div>
<div id="zoneList"></div>
</div>
<div style="display:flex; justify-content:center; align-items:center; margin-top:8px; margin-bottom:12px;">
<span id="morrisSignature" onclick="flashSignature()" ontouchstart="flashSignature()" title="Developer & Hardware Lead" style="font-size:9px; letter-spacing:2px; color:#444; cursor:pointer; user-select:none; transition: all 0.25s cubic-bezier(0.175, 0.885, 0.32, 1.275); font-weight:bold; padding:3px 10px; border-radius:4px; display:flex; align-items:center; gap:6px;">
  <svg width="14" height="14" viewBox="0 0 100 100" style="vertical-align:middle; flex-shrink:0; border-radius:2px;"><rect width="100" height="100" fill="#000000"/><path d="M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z" fill="#FFE600"/></svg>
  <span>morris-v</span>
</span>
</div>
<div id="searchModal" class="search-modal">
<div class="search-header">
<h2 id="searchTitle" style="color:#0f0; margin:0; font-size:16px; letter-spacing: 2px;">SPOTIFY_SEARCH</h2>
<button class="pb-btn" style="color:#ff4444; font-size: 24px;" onclick="closeSearchModal()">✖</button>
</div>
<div id="searchView" style="width: 100%; display: flex; flex-direction: column; align-items: center;">
<div class="search-input-wrap">
<input type="text" id="searchInput" class="search-input" placeholder="ROLAS O PLAYLISTS..." onkeypress="if(event.key === 'Enter') performSearch(true)">
<button id="btnSearchGo" class="search-btn" onclick="performSearch(true)">Ir</button>
</div>
<div id="searchResults" class="search-results"></div>
<button id="btnLoadMoreSearch" class="spt-btn-tab" style="width:100%; max-width:400px; margin-top:15px; display:none;" onclick="performSearch(false)">⬇ LOAD MORE</button>
</div>
<div id="playlistView" style="width: 100%; display: none; flex-direction: column; align-items: center;">
<button id="btnBackToSearch" class="spt-btn-tab" style="width:100%; max-width:400px; margin-bottom:15px;" onclick="backToSearch()">◀ BACK TO SEARCH</button>
<div id="playlistTracks" class="search-results"></div>
<button id="btnLoadMoreTracks" class="spt-btn-tab" style="width:100%; max-width:400px; margin-top:15px; display:none;" onclick="loadPlaylistTracks(null, null, false)">⬇ LOAD MORE</button>
</div>
</div>
<script>
document.addEventListener('contextmenu', function(e) {
  if (e.target && e.target.tagName !== 'INPUT' && e.target.tagName !== 'TEXTAREA') {
    e.preventDefault();
  }
}, { passive: false });
let currentLang = 'en';
function escHtml(v) {
  return String(v === undefined || v === null ? '' : v)
    .replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;')
    .replace(/"/g, '&quot;').replace(/'/g, '&#39;');
}
function escJsArg(v) {
  return escHtml(String(v === undefined || v === null ? '' : v).replace(/\\/g, '\\\\').replace(/'/g, "\\'").replace(/\n/g, '\\n').replace(/\r/g, '\\r'));
}

const I18N = {
  en: {
    PRESETS_TITLE: "PHYSICAL_ PRESETS (1–6)",
    DOUBLETAP_TITLE: "EXTRA PRESETS (11–66)",
    MY_PLAYLISTS: "MY_PLAYLISTS",
    SEARCH: "🔎 SEARCH",
    PREV: "◀ PREV",
    NEXT: "NEXT ▶",
    LOAD_MORE: "⬇ LOAD MORE",
    BACK_TO_SEARCH: "◀ BACK TO SEARCH",
    SEARCH_PLACEHOLDER: "TRACKS OR PLAYLISTS...",
    RADIO_SEARCH_PLACEHOLDER: "SEARCH (e.g. Jazz, Rock, News)...",
    GO: "Go",
    CLOSE: "✖ CLOSE",
    AWAITING: "AWAITING...",

    SPT_TAKEOVER_MSG: "Spotify is playing on another speaker.<br>Transfer playback to this room?",
    CANCEL: "✖ CANCEL",
    TRANSFER: "▶ TRANSFER",

    SETTINGS_HDR: "SETTINGS",
    LANG_TITLE: "🌐 LANGUAGE",
    LANG_DESC: "User Interface:",
    IP_DIRECT_TITLE: "DIRECT IP ADDRESS (ESP32)",
    COPY: "📋 COPY",
    MDNS_TITLE: "LOCAL DOMAIN (mDNS)",
    CHANGE: "✏️ EDIT",
    MANUAL_BTN: "📖 USER MANUAL & GUIDE",
    SPOT_BANNER_TITLE: "⚠️ SETUP PENDING",
    SPOT_BANNER_DESC: "To wake speakers with Spotify, follow the steps in <b>SPOTIFY OPTIONS</b>.",
    ADD_SPEAKER_BTN: "➕ WIZARD: ADD NEW SPEAKER",
    SEC_SPOTIFY_HDR: "🎵 SPOTIFY OPTIONS",
    LBL_GUIDE_PULSE_TXT: "📖 QUESTIONS? CHECK THE MANUAL & SPOTIFY GUIDE",
    LBL_1CLICK_TITLE: "OPTION A: 1-CLICK",
    LBL_1CLICK_BADGE: "INVITED USERS",
    LBL_1CLICK_DESC: "Uses the Spotify app built into this firmware. Spotify only lets the app owner invite up to 5 users; if yours is not on the list, use your own Spotify app below.",
    LBL_BTN_1CLICK: "CONNECT WITH SPOTIFY",
    LBL_BTN_UNLINK: "🔴 UNLINK SPOTIFY ACCOUNT",
    LBL_ADV_SPOT_HDR: "LINK SPOTIFY (YOUR OWN FREE SPOTIFY APP)",
    LBL_DEV_BADGE: "FREE",
    LBL_DEV_MODE_DESC: "<b style='color:#ffaa00;'>First create your app at developer.spotify.com (do every step or Spotify will refuse it):</b><br>" +
      "1. Open <b>developer.spotify.com/dashboard</b> and sign in with your Spotify account (it must be <b>Premium</b>). Tap <b>Create app</b>.<br>" +
      "2. Name and description: anything (e.g. S_TOUCH_PRO).<br>" +
      "3. <b>Redirect URI</b>: paste the one below <b>exactly</b> (COPY button) and tap Add.<br>" +
      "4. Under \"Which API/SDKs are you planning to use?\" check <b>Web API</b>. Accept the terms and Save.<br>" +
      "5. In your app open <b>User Management</b> and add <b>your own name and the email of your Spotify account</b> (and of anyone else who will link, up to 5). <b style='color:#ff6666;'>If you skip this, Spotify answers 403 and nothing plays.</b><br>" +
      "6. In <b>Basic Information</b> copy the <b>Client ID</b> and paste it in Step 1 here. The Client Secret is <b>not needed</b>.<br>" +
      "7. Save (Step 3) and Link (Step 4). On the Spotify page accept all the permissions.",
    LOCK_1CLICK_MSG: "🔒 LOCKED: your own app is in use. Unlink or clear the fields to use 1-Click.",
    LOCK_DEV_MSG: "🔒 LOCKED: 1-Click is active. Unlink to use your own app.",
    USER_LABEL: "USER:",
    SEARCHING: "Searching...",
    SPOT_CHECKING: "Checking...",
    SPOT_STEP1: "STEP 1: SPOTIFY CLIENT ID",
    SPOT_STEP2: "STEP 2: CLIENT SECRET (NOT NEEDED, LEAVE EMPTY)",
    BTN_SAVE_ESP: "💾 SAVE TO ESP32 MEMORY",
    SPOT_STEP3: "STEP 3: SAVE IN THE ESP32",
    VAULT_PENDING: "⚪ Pending: save in the ESP32",
    VAULT_SYNCED: "✅ Saved in the ESP32",
    BTN_REGISTER_VAULT: "💾 SAVE CREDENTIALS IN THE ESP32",
    SPOT_STEP4: "STEP 4: AUTHORIZE",
    BTN_LINK_SPOTIFY: "🔗 LINK SPOTIFY ACCOUNT",
    SEC_DOUBLETAP_HDR: "🎛️ EXTRA PRESETS (11–66, WEBAPP ONLY)",
    ENABLE_DOUBLETAP: "6 extra presets (11-66) GENERAL, all devices:",
    ACTIVE: "Active",
    DOUBLETAP_DESC: "Shows 6 additional presets (11 to 66) on the main screen. They are WebApp-only: the speaker buttons use only 1 to 6, like the original Bose.",
    SEC_MULTIROOM_HDR: "📡 MULTIROOM & LINK NODE",
    LINK_NODE_PANEL: "Link Node Panel:",
    LINK_NODE_AUTO: "Automatic (Hide if only 1)",
    LINK_NODE_SHOW: "Always visible",
    LINK_NODE_HIDE: "Always hidden",
    MULTIROOM_DESC: "In automatic mode, if only one SoundTouch speaker is present on your Wi-Fi, the Link Node panel automatically hides for a clean, minimal UI.",
    SEC_TOOLS_HDR: "🛠️ TOOLS & RECOVERY",
    SELECTED_SPEAKER: "SELECTED SPEAKER",
    RENAME_SPEAKER: "✏️ RENAME SPEAKER",
    ACTIONS_PRESETS: "ACTIONS & PRESETS",
    AUTO_PUSH: "Auto-push on startup:",
    AUTO_PUSH_DESC: "Optional: Syncs presets on every ESP32 reboot.",
    SYNC_PRESETS: "💾 SYNC 6 PRESETS TO SPEAKER",
    REBOOT_SPEAKER: "🔄 REBOOT SPEAKER",
    SEC_WIFI_HDR: "📶 WI-FI NETWORK",
    WIFI_STEP1: "1. WI-FI NETWORK (SSID / PASSWORD)",
    WIFI_SSID_PH: "WiFi SSID (leave blank to keep)",
    WIFI_PASS_PH: "WiFi Password",
    WIFI_STEP2: "2. LOCAL mDNS DOMAIN (.local)",
    SAVE_WIFI: "💾 SAVE NETWORK & mDNS",
    SEC_RESET_HDR: "⚠️ FACTORY RESET ESP32",
    RESET_DESC: "Erases Wi-Fi credentials, presets, and Spotify. Reboots into Setup mode (192.168.4.1):",
    FACTORY_RESET_BTN: "🔥 FACTORY RESET ESP32",
    CREDITS_BTN: "⭐ PROJECT CREDITS",

    OPT_HDR: "🎛️ OPTIONS & COMFORT",
    SEC_SLEEP_HDR: "⏱️ SLEEP TIMER",
    CONTROL_SPEAKER: "ACTIVE SPEAKER:",
    TURN_OFF_TIMER: "✖ CANCEL TIMER",
    SEC_CLOCK_HDR: "🕒 STANDBY OLED CLOCK",
    SHOW_CLOCK: "Show time on display:",
    CLOCK_NOTICE: "Controls internet time display on the front OLED screen when in Standby (compatible with ST20, ST30, and Wave).",
    SEC_ALARM_HDR: "⏰ AUTONOMOUS ALARM (ESP32)",
    ALARM_STATUS_TITLE: "ALARM STATUS:",
    ALARM_ACTIVE: "ACTIVE",
    ALARM_OFF: "OFF",
    WAKEUP_TIME: "WAKE-UP TIME (HH:MM):",
    PRESET_LABEL: "PRESET:",
    TARGET_VOL: "TARGET VOLUME:",
    VOL_SAFE: "25% (Gentle)",
    VOL_SOFT: "30% (Soft)",
    VOL_MED: "35% (Medium)",
    VOL_LOUD: "45% (Loud)",
    VOL_MAX: "60% (Max)",
    RECURRENCE_MODE: "RECURRENCE / MODE:",
    MODE_DAILY: "Every Day (Daily)",
    MODE_WEEKDAYS: "Monday to Friday (Weekdays)",
    MODE_ONCE: "Once (Auto-disable)",
    ALARM_AUTOOFF_TITLE: "AUTO-OFF IF NOBODY ATTENDS IT:",
    AUTOOFF_15: "After 15 minutes",
    AUTOOFF_30: "After 30 minutes (recommended)",
    AUTOOFF_60: "After 60 minutes",
    AUTOOFF_NEVER: "Never",
    AUTOOFF_LABEL: "Auto-off",
    AUTOOFF_NEVER_SHORT: "never",
    RAMP_NOTICE: "🛡️ <b>Safe Ramp:</b> Starts at 25% to prevent startling, gradually rising to target volume.",
    ALARM_BTN_SAVE: "🔔 SAVE & ACTIVATE",
    ALARM_BTN_OFF: "✖ TURN OFF",

    SEC_HANDOFF_HDR: "🔀 ROOM HANDOFF (FOLLOW ME)",
    HANDOFF_ORIGIN_TITLE: "FROM",
    HANDOFF_TRACK_TITLE: "Currently playing:",
    HANDOFF_TARGET_TITLE: "TO",
    HANDOFF_HINT: "Tap each button to change speaker.",
    N7_FLAGS_HDR: "🧪 FEATURES",
    RADIO_URL_TOGGLE: "➕ RADIO BY URL (CUSTOM PRESET)",
    RADIO_URL_NAME_PH: "Name (e.g. My radio)",
    RADIO_URL_IMG_PH: "Image (optional): http://.../logo.png",
    RADIO_URL_SAVE: "💾 SAVE",
    RADIO_URL_NOTE: "Use <b>http://</b> streams (MP3/AAC). The speaker is old and may fail with https. The speaker plays the radio directly (native radio) and it can be saved again by holding the preset 3 s.",
    RADIO_URL_BAD: "Enter the stream URL (it must start with http:// or https://).",
    RADIO_URL_BAD_IMG: "The image must be an http:// or https:// URL.",
    RADIO_URL_HTTPS_WARN: "The URL is https://. Some speakers cannot open it (old system). Save anyway?",
    RADIO_URL_SAVED: "✅ Radio '{name}' saved to preset {n}.",
    RADIO_URL_ERR: "Error saving the radio: ",
    N7_LONG_PRESS: "Save with long press",
    N7_LONG_PRESS_DESC: "While Spotify plays, hold any preset for 3 s (\"Action not available\") and, within the next 10 s, tap the preset to save into. What was playing is saved there and keeps playing.",
    N7_AUTO_REPOINT: "Reconnect speakers if the IP changes",
    N7_AUTO_REPOINT_DESC: "If the router gives the ESP32 a new IP, speakers connected to the server are re-pointed automatically, one at a time and only in standby.",
    N7_FAST_PRESET: "Fast preset response",
    N7_FAST_PRESET_DESC: "Physical presets answer instantly instead of the 11.5 s silence. Radio-by-URL presets play directly on the speaker.",
    N7_SPOTIFY_TRUE: "Native mode server (native Spotify)",
    N7_SPOTIFY_TRUE_DESC: "Spotify as the speaker's own source: factory presets and hold-3-s saving, like Bose. 100% local (no internet needed for names).",
    N7_SPOTIFY_TRUE_CONFIRM: "Native mode: no speaker is changed automatically. In the list: Re-point (does not change the account) or Prepare (replaces its account with the STPro one); each one restarts once.\n\nTurn on?",
    N9_AUTO_REPOINT: "Speakers use the STPro as their server",
    N9_AUTO_REPOINT_DESC: "ON: the STPro points each speaker to itself (local s.t@IP), also if its IP changes; one at a time and only in standby. Never pairs or changes accounts. OFF: returns ALL speakers to the factory Bose cloud (streaming.bose.com).",
    N9_MODE_ADV: "Advanced",
    N9_MODE_ADV_DESC: "",
    N9_MARGE_FORM: "How speakers point to the STPro",
    N9_MARGE_FORM_DESC: "Local = 100% inside your home, no internet (recommended). sslip.io / nip.io = name-based fallback (uses the internet only to resolve it; if sslip.io fails, nip.io is used). IP only = as before: the speaker's own Spotify cannot renew its permission. Applies to the next Connect, Prepare or Re-point.",
    N9_MARGE_FORM_OPTS: ["Local (s.t@IP)", "sslip.io (fallback)", "nip.io (fallback)", "IP only"],
    N9_MARGE_FORM_OK: "Saved. It is used the next time a speaker is connected, prepared or re-pointed.",
    N9_AUTO_UPGRADE: "🚓 Network police",
    N9_AUTO_UPGRADE_DESC: "If the modem restarts or Wi-Fi drops, the STPro patiently waits for a stable network (~2.5 min) before acting and reconnects without hammering. Then: if its IP changed it re-points the speakers, re-primes idle sessions (with aid 5) and logs it (yellow light).",
    N9_YELLOW_AUTOCLEAR: "Clear the yellow alert automatically after 6 h",
    N9_YELLOW_AUTOCLEAR_DESC: "The yellow alert (an aid acted or a problem recovered by itself) is cleared automatically if it does not repeat for 6 h. The red one stays until you clear it.",
    N9_SPOTIFY_RETRY: "Retry Spotify if it does not start (7.5 s)",
    N9_SPOTIFY_RETRY_DESC: "If a Spotify preset still has not started after 7.5 s, the STPro sends it again. It never acts if you switched to another radio or preset.",
    N7_MB_PREPARE: "🛠 Prepare selected speaker",
    MODE_BOSE_DESC: "<b>Native mode</b> (the STPro = the Bose cloud, 100% local): NATIVE presets on each speaker, the same for the whole house; save by holding a preset 3 s or from the WebApp. The original Bose account of the house (if any speaker keeps it) is passed automatically to the others, one by one in standby (~1 min each).",
    SEC_N7FLAGS_HDR: "⚙️ MODE & SPEAKERS",
    N7_MB_PREPARE_CONFIRM: "Prepare '{spk}' for the mini Bose server: it is paired with the house Bose account (the original one if any speaker has it; otherwise the STPro one) and restarts (~1 min).\n\n⚠️ If the speaker has its original account, it is REPLACED and cannot be undone: back it up first.\n\nContinue?",
    N7_MB_PREPARE_OK: "✅ Preparing '{spk}': it pairs and restarts by itself. In ~2 minutes it will have its own Spotify (result in the log).",
    N7_MB_PREPARE_ERR: "⚠️ Could not prepare: ",
    HANDOFF_NONE_PLAYING: "Nothing is playing",
    HANDOFF_NONE_PLAYING_INFO: "Play music on a speaker first",
    HANDOFF_TAP_TO_CHANGE: "tap to change",
    HANDOFF_STANDBY: "standby",
    HANDOFF_PLAYING: "playing",
    HANDOFF_SELECT_TARGET: "Choose a target speaker.",
    HANDOFF_HINT2: "Tap FROM to change speaker; tap TO to choose where the music goes.",
    HANDOFF_CHOOSE: "Choose speaker",
    HANDOFF_CHOOSE_INFO: "tap to see the list",
    HANDOFF_CONFIRM_Q: "Transfer the music from {from} to {to}?",
    HANDOFF_CONFIRM: "✔ CONFIRM",
    HANDOFF_CANCEL: "✖ CANCEL",
    HANDOFF_NOTICE: "🛡️ <b>Seamless:</b> Music instantly moves to the new room, and the source speaker gently powers off into Standby showing its clock.",
    HANDOFF_BTN: "⚡ TRANSFER MUSIC NOW",
    HANDOFF_NO_TARGETS: "No other speakers available",
    HANDOFF_TRANSFERRING: "Transferring music to ",
    HANDOFF_SUCCESS: "Music successfully transferred!",
    HANDOFF_ERROR: "Transfer failed: ",
    HANDOFF_NO_MUSIC: "No active music",

    RADIO_HDR: "📻 GLOBAL RADIO (12 SLOTS)",
    RADIO_TUNING: "📡 TUNING COMPATIBLE STATIONS...",

    ADD_SPEAKER_HDR: "➕ ADD BOSE SPEAKER",
    WIZ_STEP1_TITLE: "1️⃣ SETUP MODE (AMBER)",
    WIZ_STEP2_TITLE: "2️⃣ CONNECT PHONE TO BOSE WI-FI",
    WIZ_STEP2_DESC: "Connect to the Wi-Fi network broadcast by the speaker (<i>Bose SoundTouch Wi-Fi...</i>).",
    WIZ_STEP3_TITLE: "3️⃣ ASSIGN WI-FI NETWORK",
    WIZ_STEP3_BTN: "🌐 OPEN SETUP (192.168.1.1)",
    WIZ_STEP3_DESC: "Select your Wi-Fi and enter the password.",
    WIZ_STEP4_TITLE: "4️⃣ AUTOMATIC PAIRING",
    WIZ_STEP4_BTN: "⚡ SCAN & PAIR SPEAKER",
    WIZ_CLOSE: "✖ CLOSE WIZARD",

    SCANNING: "SCANNING...",
    NONE_PLAY_SNIFF: "None (Play from app to capture)",
    TOKENS_ACTIVE: "✅ Active Tokens",
    TOKENS_INCOMPLETE: "⚠️ Incomplete",
    PROMPT_MDNS: "Enter new mDNS host name to access ESP32:\n\nExample: If you enter 'bose', access via http://bose.local",
    ALERT_SELECT_SPEAKER: "⚠️ No speaker selected.",
    LBL_CLOUDSVC_HDR: "☁️ SERVER SERVICES",
    LBL_CLOUDSVC_DESC: "Status of each speaker: 🟡 Native mode ready (points to the STPro in local form or by name + own Spotify) · 🔵 connected to STPro (by plain IP or without own Spotify) · 🟠 points to an old STPro IP · ⚪ Bose cloud (factory) · 🔒 keeps its original account (never changed automatically).",
    BTN_CLOUDSVC_REFRESH: "🔄 REFRESH STATUS",
    LBL_SEC_SPKDATA_HDR: "📡 NETWORK SPEAKERS DATA",
    LBL_SPKDATA_ACTIVE_TITLE: "ACTIVE SPEAKER SELECTED:",
    LBL_SPKDATA_LIVE_TITLE: "LIVE NETWORK LIST:",
    BTN_RESCAN_NET: "🔄 RESCAN NETWORK (SSDP)",
    LBL_TELEM_FREE_RAM: "FREE RAM MEMORY",
    LBL_TELEM_MIN_RAM: "ALL-TIME MIN RAM",
    LBL_TELEM_WIFI: "WI-FI SIGNAL (RSSI)",
    LBL_TELEM_TEMP: "SILICON TEMPERATURE",
    LBL_TELEM_NET: "NET",
    BTN_TELEM_REFRESH: "🔄 REFRESH",
    BTN_TELEM_LOGS: "📋 VIEW LOGS",
    LBL_OTA_DESC: "Wirelessly update the ESP32 over Wi-Fi by selecting the compiled binary file (<b>.bin</b>).",
    LBL_OTA_EMERGENCY: "💡 Direct emergency fallback: <a href=\"/update\" style=\"color:#00ffff; text-decoration:underline;\">/update</a> (or <code style=\"color:#ff88dd;\">http://soundtouch.local/update</code>)",
    BTN_REBOOT_ESP: "🔄 REBOOT ESP32 (PRESERVE MEMORY)",
    SPT_TAKEOVER_HINT: "💡 <b>Different accounts:</b> If the other room uses a different Spotify account, tap <b>TRANSFER</b> and both rooms will play simultaneously without pausing."
  }
};

function t(key) {
  return (I18N[currentLang] && I18N[currentLang][key]) || I18N['en'][key] || key;
}

function setLanguage(lang) {
  if (lang !== 'es' && lang !== 'en') lang = 'es';
  currentLang = lang;
  localStorage.setItem('st_lang', lang);
  let sel = document.getElementById('cfg_language');
  if (sel) sel.value = lang;
  applyLanguage(lang);
  fetch(`bose.php?action=set_language&lang=${lang}&t=${Date.now()}`).catch(() => {});
}

function applyLanguage(lang) {
  currentLang = (lang === 'en') ? 'en' : 'es';
  const setTxt = (id, text) => { let el = document.getElementById(id); if (el) el.innerText = text; };
  const setHtml = (id, html) => { let el = document.getElementById(id); if (el) el.innerHTML = html; };
  const setPh = (id, ph) => { let el = document.getElementById(id); if (el) el.placeholder = ph; };
  const setTitle = (id, title) => { let el = document.getElementById(id); if (el) el.title = title; };

  setTxt('lbl_presets_title', t('PRESETS_TITLE'));
  setTxt('lbl_doubletap_title', t('DOUBLETAP_TITLE'));
  setTxt('btn-mis-listas', t('MY_PLAYLISTS'));
  setTxt('btn-buscar', t('SEARCH'));
  setTxt('btnSearchGo', t('GO'));
  setPh('searchInput', t('SEARCH_PLACEHOLDER'));
  setPh('radioSearchInput', t('RADIO_SEARCH_PLACEHOLDER'));
  setTxt('btnLoadMoreSearch', t('LOAD_MORE'));
  setTxt('btnBackToSearch', t('BACK_TO_SEARCH'));
  setTxt('btnLoadMoreTracks', t('LOAD_MORE'));
  let optBtn = document.getElementById('src_opt');
  if (optBtn) optBtn.title = "Options & Comfort";

  setHtml('sptConfirmMsg', t('SPT_TAKEOVER_MSG'));
  setHtml('sptTakeoverHint', t('SPT_TAKEOVER_HINT'));
  setTxt('btnSptCancel', t('CANCEL'));
  setTxt('sptConfirmOkBtn', t('TRANSFER'));

  setTxt('lbl_settings_hdr', t('SETTINGS_HDR'));
  setTxt('lbl_lang_title', t('LANG_TITLE'));
  setTxt('lbl_lang_desc', t('LANG_DESC'));
  setTxt('lbl_ip_direct_title', t('IP_DIRECT_TITLE'));
  setTxt('btnCopyIp', t('COPY'));
  setTxt('lbl_mdns_title', t('MDNS_TITLE'));
  setTxt('btnChangeMdns', t('CHANGE'));
  setTxt('btnManualText', t('MANUAL_BTN'));
  setTxt('lbl_spot_banner_title', t('SPOT_BANNER_TITLE'));
  setHtml('lbl_spot_banner_desc', t('SPOT_BANNER_DESC'));
  setTxt('btnAddSpeakerText', t('ADD_SPEAKER_BTN'));
  setTxt('lbl_sec_spotify_hdr', t('SEC_SPOTIFY_HDR'));
  setTxt('lbl_guide_pulse_txt', t('LBL_GUIDE_PULSE_TXT'));
  setTxt('lbl_btn_unlink', t('LBL_BTN_UNLINK'));
  setTxt('lbl_1click_title', t('LBL_1CLICK_TITLE'));
  setTxt('lbl_1click_badge', t('LBL_1CLICK_BADGE'));
  setTxt('lbl_1click_desc', t('LBL_1CLICK_DESC'));
  setTxt('lbl_btn_1click', t('LBL_BTN_1CLICK'));
  setTxt('lbl_adv_spot_hdr', t('LBL_ADV_SPOT_HDR'));
  setTxt('lbl_dev_badge', t('LBL_DEV_BADGE'));
  setHtml('lbl_dev_mode_desc', t('LBL_DEV_MODE_DESC'));
  setTxt('lock_1click_msg', t('LOCK_1CLICK_MSG'));
  setTxt('lock_dev_msg', t('LOCK_DEV_MSG'));
  setTxt('spotStep1', t('SPOT_STEP1'));
  setTxt('spotStep2', t('SPOT_STEP2'));
  setTxt('btnSaveLiveEsp', t('BTN_SAVE_ESP'));
  setTxt('spotStep3', t('SPOT_STEP3'));
  setTxt('btnRegisterVault', t('BTN_REGISTER_VAULT'));
  setTxt('spotStep4', t('SPOT_STEP4'));
  setTxt('btnSpotLink', t('BTN_LINK_SPOTIFY'));
  setTxt('lbl_sec_doubletap_hdr', t('SEC_DOUBLETAP_HDR'));
  setTxt('lbl_enable_doubletap', t('ENABLE_DOUBLETAP'));
  setTxt('lbl_doubletap_active', t('ACTIVE'));
  setTxt('lbl_doubletap_desc', t('DOUBLETAP_DESC'));
  setTxt('lbl_sec_multiroom_hdr', t('SEC_MULTIROOM_HDR'));
  setTxt('lbl_link_node_panel', t('LINK_NODE_PANEL'));
  setTxt('lbl_multiroom_desc', t('MULTIROOM_DESC'));

  let lnSel = document.getElementById('cfg_link_node_mode');
  if (lnSel && lnSel.options.length >= 3) {
    lnSel.options[0].text = t('LINK_NODE_AUTO');
    lnSel.options[1].text = t('LINK_NODE_SHOW');
    lnSel.options[2].text = t('LINK_NODE_HIDE');
  }

  setTxt('lbl_sec_tools_hdr', t('SEC_TOOLS_HDR'));
  setTxt('lbl_selected_speaker', t('SELECTED_SPEAKER'));
  setTxt('btnRenameSpeaker', t('RENAME_SPEAKER'));
  setTxt('lbl_actions_presets', t('ACTIONS_PRESETS'));

  setTxt('cloudSvcHdr', t('LBL_CLOUDSVC_HDR'));
  setTxt('cloudSvcDesc', t('LBL_CLOUDSVC_DESC'));
  setTxt('btnCloudSvcRefresh', t('BTN_CLOUDSVC_REFRESH'));
  try { if (typeof cloudSvcRender === 'function') cloudSvcRender(); } catch(e) {}
  setTxt('lbl_sec_spkdata_hdr', t('LBL_SEC_SPKDATA_HDR'));
  setTxt('lbl_spkdata_active_title', t('LBL_SPKDATA_ACTIVE_TITLE'));
  setTxt('lbl_spkdata_live_title', t('LBL_SPKDATA_LIVE_TITLE'));
  setTxt('btnRescanNetwork', t('BTN_RESCAN_NET'));

  setTxt('btnPushPresets', t('SYNC_PRESETS'));
  setTxt('btnRebootSpeaker', t('REBOOT_SPEAKER'));
  setTxt('lbl_sec_wifi_hdr', t('SEC_WIFI_HDR'));
  setTxt('lbl_wifi_step1', t('WIFI_STEP1'));
  setPh('cfg_ssid', t('WIFI_SSID_PH'));
  setPh('cfg_pass', t('WIFI_PASS_PH'));
  setTxt('lbl_wifi_step2', t('WIFI_STEP2'));
  setTxt('btnSaveWifi', t('SAVE_WIFI'));
  setTxt('lbl_sec_reset_hdr', t('SEC_RESET_HDR'));
  setTxt('lbl_reset_desc', t('RESET_DESC'));
  setTxt('btnRebootEsp', t('BTN_REBOOT_ESP'));
  setTxt('btnResetFactory', t('FACTORY_RESET_BTN'));
  setTxt('lbl_credits_btn', t('CREDITS_BTN'));
  setTxt('btnSettingsClose', t('CLOSE'));

  setTxt('lbl_opt_hdr', t('OPT_HDR'));
  setTxt('lbl_sec_handoff_hdr', t('SEC_HANDOFF_HDR'));
  setTxt('lbl_handoff_origin_title', t('HANDOFF_ORIGIN_TITLE'));
  setTxt('lbl_handoff_current_track_title', t('HANDOFF_TRACK_TITLE'));
  setTxt('lbl_handoff_target_title', t('HANDOFF_TARGET_TITLE'));
  setTxt('lbl_handoff_hint', t('HANDOFF_HINT2'));
  setTxt('btnHandoffConfirm', t('HANDOFF_CONFIRM'));
  setTxt('btnHandoffCancel', t('HANDOFF_CANCEL'));
  setTxt('lbl_sec_n7flags_hdr', t('SEC_N7FLAGS_HDR'));
  setTxt('btnModeClassic', '🔵 Classic');
  setTxt('btnModeBose', '🟡 Native mode');
  setTxt('lbl_n9_auto_repoint', t('N9_AUTO_REPOINT'));
  setTxt('lbl_n9_auto_repoint_desc', t('N9_AUTO_REPOINT_DESC'));
  setTxt('lbl_mode_adv', t('N9_MODE_ADV'));
  setTxt('lbl_mode_adv_desc', t('N9_MODE_ADV_DESC'));
  setTxt('lbl_n9_marge_form', t('N9_MARGE_FORM'));
  setTxt('lbl_n9_marge_form_desc', t('N9_MARGE_FORM_DESC'));
  setTxt('lbl_n9_auto_upgrade', t('N9_AUTO_UPGRADE'));
  setTxt('lbl_n9_auto_upgrade_desc', t('N9_AUTO_UPGRADE_DESC'));
  setTxt('lbl_n9_spotify_retry', t('N9_SPOTIFY_RETRY'));
  setTxt('lbl_n9_yellow_autoclear', t('N9_YELLOW_AUTOCLEAR'));
  setTxt('lbl_n9_yellow_autoclear_desc', t('N9_YELLOW_AUTOCLEAR_DESC'));
  setTxt('lbl_n9_spotify_retry_desc', t('N9_SPOTIFY_RETRY_DESC'));
  { let cb = document.getElementById('chkN7_spotify_true'); renderOpModeUI(!!(cb && cb.checked)); }
  setTxt('btnRadioUrlToggle', t('RADIO_URL_TOGGLE'));
  setPh('radioUrlName', t('RADIO_URL_NAME_PH'));
  setPh('radioUrlImage', t('RADIO_URL_IMG_PH'));
  setTxt('btnRadioUrlSave', t('RADIO_URL_SAVE'));
  setHtml('lbl_radio_url_note', t('RADIO_URL_NOTE'));
  ['LONG_PRESS', 'AUTO_REPOINT', 'FAST_PRESET', 'SPOTIFY_TRUE'].forEach(k => {
    setTxt('lbl_n7_' + k.toLowerCase(), t('N7_' + k));
    setTxt('lbl_n7_' + k.toLowerCase() + '_desc', t('N7_' + k + '_DESC'));
  });
  setTxt('btnMiniBosePrepare', t('N7_MB_PREPARE'));
  if (typeof renderHandoffButtons === 'function') renderHandoffButtons();
  setHtml('lbl_handoff_notice', t('HANDOFF_NOTICE'));
  setTxt('btnExecuteHandoff', t('HANDOFF_BTN'));
  setTxt('lbl_sec_sleep_hdr', t('SEC_SLEEP_HDR'));
  setTxt('lbl_sleep_ctrl_speaker', t('CONTROL_SPEAKER'));
  setTxt('btnSleepOff', t('TURN_OFF_TIMER'));
  setTxt('lbl_sec_clock_hdr', t('SEC_CLOCK_HDR'));
  setTxt('lbl_clock_ctrl_speaker', t('CONTROL_SPEAKER'));
  setTxt('lbl_clock_display_enable', t('SHOW_CLOCK'));
  setTxt('lbl_clock_display_active', t('ACTIVE'));
  setTxt('clockStatusNotice', t('CLOCK_NOTICE'));
  setTxt('lbl_sec_alarm_hdr', t('SEC_ALARM_HDR'));
  setTxt('lbl_alarm_ctrl_speaker', t('CONTROL_SPEAKER'));
  setTxt('lbl_alarm_status_title', t('ALARM_STATUS_TITLE'));
  setTxt('lbl_alarm_time_title', t('WAKEUP_TIME'));
  setTxt('lbl_alarm_preset_title', t('PRESET_LABEL'));
  setTxt('lbl_alarm_vol_title', t('TARGET_VOL'));

  let volSel = document.getElementById('cfg_alarm_vol');
  if (volSel && volSel.options.length >= 5) {
    volSel.options[0].text = t('VOL_SAFE');
    volSel.options[1].text = t('VOL_SOFT');
    volSel.options[2].text = t('VOL_MED');
    volSel.options[3].text = t('VOL_LOUD');
    volSel.options[4].text = t('VOL_MAX');
  }

  setTxt('lbl_alarm_mode_title', t('RECURRENCE_MODE'));
  let modeSel = document.getElementById('cfg_alarm_mode');
  if (modeSel && modeSel.options.length >= 3) {
    modeSel.options[0].text = t('MODE_DAILY');
    modeSel.options[1].text = t('MODE_WEEKDAYS');
    modeSel.options[2].text = t('MODE_ONCE');
  }
  setTxt('lbl_alarm_autooff_title', t('ALARM_AUTOOFF_TITLE'));
  let aoSel = document.getElementById('cfg_alarm_autooff');
  if (aoSel && aoSel.options.length >= 4) {
    aoSel.options[0].text = t('AUTOOFF_15');
    aoSel.options[1].text = t('AUTOOFF_30');
    aoSel.options[2].text = t('AUTOOFF_60');
    aoSel.options[3].text = t('AUTOOFF_NEVER');
  }

  setHtml('lbl_alarm_ramp_notice', t('RAMP_NOTICE'));
  setTxt('btnAlarmConfirm', t('ALARM_BTN_SAVE'));
  setTxt('btnAlarmOff', t('ALARM_BTN_OFF'));
  setTxt('btnOptClose', t('CLOSE'));

  setTxt('lbl_sec_comfort_hdr', "🛡️ ACOUSTIC COMFORT (SAFE VOLUME)");
  setTxt('lbl_comfort_enable', "Turn-on protection:");
  setTxt('lbl_comfort_active', "Active");
  setTxt('lbl_comfort_limit_title', "MAX SAFE VOLUME:");
  let safeVolSel = document.getElementById('cfg_safe_vol_lvl');
  if (safeVolSel && safeVolSel.options.length >= 5) {
    safeVolSel.options[0].text = "20% (Very Gentle)";
    safeVolSel.options[1].text = "25% (Gentle)";
    safeVolSel.options[2].text = "30% (Recommended)";
    safeVolSel.options[3].text = "35% (Medium)";
    safeVolSel.options[4].text = "40% (High)";
  }
  setHtml('lbl_comfort_notice', "🛡️ <b>Hearing Protection:</b> If a speaker wakes up from Standby with excessive volume (e.g. previous party at 80%), the ESP32 instantly clamps the volume to the safe configured limit.");
  setTxt('btnSaveSafeVol', "💾 SAVE SETTING");

  setTxt('lbl_sec_bass_hdr', "🔊 BASS CONTROL & NIGHT MODE");
  setTxt('lbl_bass_ctrl_speaker', t('CONTROL_SPEAKER'));
  setTxt('lbl_bass_level_title', "DSP BASS LEVEL:");
  setTxt('btnBassNormal', "🔊 NORMAL (0dB)");
  setTxt('btnBassNight', "🌙 NIGHT (-6dB)");
  setTxt('btnBassMin', "🔇 MIN (-9dB)");
  setHtml('lbl_bass_notice', "🌙 <b>DSP Night Mode:</b> Attenuates sub-bass resonance directly inside the Bose amplifier (port 8090 /bass) for late-night listening without disturbing adjacent rooms.");

  setTxt('btnPushPresets', "💾 SYNC 6 PRESETS TO THIS SPEAKER");

  setTxt('lbl_sec_telemetry_hdr', "📊 LIVE ESP32 TELEMETRY");
  setTxt('lbl_telem_free_ram', t('LBL_TELEM_FREE_RAM'));
  setTxt('lbl_telem_min_ram', t('LBL_TELEM_MIN_RAM'));
  setTxt('lbl_telem_wifi', t('LBL_TELEM_WIFI'));
  setTxt('lbl_telem_temp', t('LBL_TELEM_TEMP'));
  setTxt('lbl_telem_net', t('LBL_TELEM_NET'));
  setTxt('lbl_telem_cpu_usage', "CPU USAGE");
  setTxt('btnTelemRefresh', t('BTN_TELEM_REFRESH'));
  setTxt('btnTelemLogs', t('BTN_TELEM_LOGS'));

  setTxt('lbl_sec_ota_hdr', "⚡ OTA FIRMWARE UPDATER");
  setTxt('lbl_ota_cur_ver', "CURRENT ESP32 VERSION:");
  setHtml('lbl_ota_desc', t('LBL_OTA_DESC'));
  try { renderOtaInfo(); } catch(e) {}
  setTxt('btnStartOta', "🚀 INSTALL FIRMWARE (.BIN)");
  setHtml('lbl_ota_emergency', t('LBL_OTA_EMERGENCY'));

  setTxt('lbl_wk_reboot_title', "🔄 PREVENTIVE WEEKLY REBOOT:");
  setTxt('lbl_wk_reboot_state', "Active");
  setHtml('lbl_wk_reboot_desc', "Clears network buffers and RAM every Sunday at 04:00 AM (or after 7 continuous days). <b>100% safe:</b> If music is playing, reboot is automatically postponed.");

  setTxt('lbl_radio_hdr', t('RADIO_HDR'));
  setTxt('btnRadioClose', t('CLOSE'));

  setTxt('lbl_add_speaker_hdr', t('ADD_SPEAKER_HDR'));
  setTxt('lbl_addspk_step1_title', t('WIZ_STEP1_TITLE'));
  setTxt('lbl_addspk_step2_title', t('WIZ_STEP2_TITLE'));
  setHtml('lbl_addspk_step2_desc', t('WIZ_STEP2_DESC'));
  setTxt('lbl_addspk_step3_title', t('WIZ_STEP3_TITLE'));
  setTxt('linkWizardSetup', t('WIZ_STEP3_BTN'));
  setTxt('lbl_addspk_step3_desc', t('WIZ_STEP3_DESC'));
  setTxt('lbl_addspk_step4_title', t('WIZ_STEP4_TITLE'));
  setTxt('btnWizardFinish', t('WIZ_STEP4_BTN'));
  setTxt('btnWizardClose', t('WIZ_CLOSE'));

  
  setTxt('lbl_guide_hdr', "📖 MANUAL & SETUP");
  setTxt('btnGuideClose', "✖ CLOSE MANUAL");

  
  setTxt('lbl_credits_hdr', "⭐ PROJECT CREDITS");
  setTxt('btnCreditsClose', "✖ CLOSE CREDITS");

  setTitle('btnGear', "Settings");
  setTitle('btnPower', "Power ON / OFF");
  setTitle('btnCopyIp', "Copy ESP32 IP to clipboard");
  setTitle('btnChangeMdns', "Change local domain");
  setTitle('morrisSignatureCfg', "Developer & Hardware Lead");
  setTitle('morrisSignature', "Developer & Hardware Lead");
  setTitle('speakerSelect', "Select Bose Speaker");
  try { updateNowPlayingAlarmBadge(); } catch (e) {}
  setTitle('src_spt', "Spotify Connect");
  setTitle('src_rad', "Internet Radio");
  setTitle('src_bt', "Bluetooth Source");
  setTitle('src_aux', "Auxiliary Input (AUX)");
  setTitle('src_opt', "Options & Comfort");
  setTitle('btnSet', "Assign Preset Mode (SET)");
  setTitle('btnPrev', "Previous Track");
  setTitle('btnPlayPause', "Play / Pause");
  setTitle('btnNext', "Next Track");
  setTitle('btnShuffle', "Shuffle Mode");
  setTitle('btnRepeat', "Repeat Mode");
  setTitle('btn-mis-listas', "My Spotify Playlists");
  setTitle('btn-buscar', "Search Tracks or Artists");

  [1, 2, 3, 4, 5, 6, 11, 22, 33, 44, 55, 66].forEach(n => setTitle(`pbtn_${n}`, presetTooltip(n)));

  let rReg = document.getElementById('radioRegionSelect');
  if (rReg && rReg.options.length >= 6) {
    rReg.options[0].text = "🇲🇽 Mexico (Top 12)";
    rReg.options[1].text = "🇺🇸 United States";
    rReg.options[2].text = "🇪🇸 Spain";
    rReg.options[3].text = "🇨🇴 Colombia";
    rReg.options[4].text = "🇦🇷 Argentina";
    rReg.options[5].text = "🌎 Global Top";
  }

  let spkSel = document.getElementById('speakerSelect');
  if (spkSel && spkSel.options.length === 1 && (spkSel.options[0].value === "" || spkSel.options[0].text.includes("SCANNING") || spkSel.options[0].text.includes("ESCANEANDO"))) {
    spkSel.options[0].text = t('SCANNING');
  }

  setHtml('lbl_addspk_step1_desc', "• <b>ST 10/20/30:</b> Hold <b>2</b> and <b>Vol (-)</b> for 5s.<br>• <b>Portable/Wave:</b> Press <b>Setup/Wi-Fi</b> until the amber icon appears.");
  setTitle('healthSemaphoreBar', "Tap to open the system logs");
  let semBar = document.getElementById('healthSemaphoreBar');
  if (semBar && /STATUS: OPTIMAL/.test(semBar.innerText)) {
    semBar.innerText = '🟢 STATUS: OPTIMAL (100% STABLE) — 📋 VIEW LOGS';
  }
  let ipTxt = document.getElementById('espIpText');
  if (ipTxt && /Cargando IP|Loading IP/.test(ipTxt.innerText)) {
    ipTxt.innerText = "Loading IP...";
  }
  let liveList = document.getElementById('cfgSpeakersLiveList');
  if (liveList && /Cargando lista|Loading list/.test(liveList.innerText)) {
    liveList.innerText = "Loading list...";
  }

  let langSel = document.getElementById('cfg_language');
  if (langSel) langSel.value = currentLang;
}

function trTag(tag) {
  if (currentLang !== 'en' || !tag) return tag;
  const m = { 'Clásica': 'Classical', 'Ecléctico': 'Eclectic', 'Entretenimiento': 'Entertainment', 'Grupero': 'Grupero (Regional Mexican)', 'Regional': 'Regional Mexican', 'Romántica': 'Romantic' };
  return m[tag] || tag;
}

let presetsMap = {};
let networkRadar = [];
function speakerSourceKind(r) {
  if (!r) return null;
  const src = (r.source || '').toUpperCase();
  if (!src || src === 'STANDBY' || src === 'INVALID_SOURCE') return null;
  if (r.state && r.state !== 'PLAY_STATE' && r.state !== 'BUFFERING_STATE') return null;
  if (src.indexOf('SPOTIFY') !== -1) return 'spotify';
  if (src.indexOf('RADIO') !== -1 || src === 'TUNEIN') return 'radio';
  if (src.indexOf('BLUETOOTH') !== -1) return 'bt';
  return 'aux';
}
function speakerSourceColor(kind) {
  return kind === 'spotify' ? '#00ff66' : (kind === 'radio' ? '#7fdbff' : (kind === 'bt' ? '#2b4fd8' : '#ffcc00'));
}
function speakerSourceTitle(kind) {
  const en = (currentLang === 'en');
  const lbl = kind === 'spotify' ? 'Spotify' : (kind === 'radio' ? 'Radio' : (kind === 'bt' ? 'Bluetooth' : ('Auxiliary')));
  return ('Now playing: ') + lbl;
}
function speakerSourceDotHtml(r, forceKind) {
  let kind = speakerSourceKind(r) || forceKind || null;
  if (!kind) return '';
  const c = speakerSourceColor(kind);
  return `<div class="zone-live-dot" style="width:8px; height:8px; border-radius:50%; background:${c}; box-shadow:0 0 7px ${c}; flex-shrink:0;" title="${speakerSourceTitle(kind)}"></div>`;
}
let radarAlarmSpeaker = "";
let pendingSptAction = null;
let activeSleepMins = 0;
let isSeeking = false;
let seekWatchdogTimer = null;
let lastSeekTime = 0;
let currentEspIp = "";
let currentMdnsHost = "soundtouch";
function updateEspIpDisplay(ip) {
if (!ip) return;
currentEspIp = ip;
let txt = document.getElementById('espIpText');
let lnk = document.getElementById('espIpDisplayLink');
if (txt) txt.innerText = `http://${ip}`;
if (lnk) lnk.href = `http://${ip}`;
}
function updateMdnsDisplay(host) {
if (!host) return;
currentMdnsHost = host;
let txt = document.getElementById('mdnsHostText');
let lnk = document.getElementById('mdnsHostLink');
let inp = document.getElementById('cfg_mdns');
if (txt) txt.innerText = `http://${host}.local`;
if (lnk) lnk.href = `http://${host}.local`;
if (inp) inp.value = host;
}
async function changeMdnsHost() {
let cur = currentMdnsHost || "soundtouch";
let newHost = prompt(t('PROMPT_MDNS'), cur);
if (!newHost) return;
newHost = newHost.trim().toLowerCase().replace(/[^a-z0-9_-]/g, '');
if (!newHost) { alert("Invalid name."); return; }
try {
let res = await fetch(`bose.php?action=save_config&mdns=${encodeURIComponent(newHost)}&t=${Date.now()}`);
let txt = await res.text();
if (txt === "OK") {
updateMdnsDisplay(newHost);
alert(`✅ mDNS domain updated!\n\nYou can now access via: http://${newHost}.local`);
} else {
alert(("Error saving: ") + txt);
}
} catch(e) {
alert(("Connection error: ") + e);
}
}
function copyEspIp() {
let ipToCopy = currentEspIp || (window.location.hostname !== "soundtouch.local" ? window.location.hostname : "");
if (!ipToCopy) {
fetch(`bose.php?action=get_esp_ip&t=${Date.now()}`).then(r => r.json()).then(d => {
if (d.ip) {
updateEspIpDisplay(d.ip);
doCopy(d.ip);
}
});
return;
}
doCopy(ipToCopy);
function doCopy(ip) {
let url = `http://${ip}`;
if (navigator.clipboard && navigator.clipboard.writeText) {
navigator.clipboard.writeText(url).then(() => {
alert(("✅ Link copied to clipboard:\n") + url);
}).catch(() => prompt("Copy ESP32 IP:", url));
} else {
prompt("Copy ESP32 IP:", url);
}
}
}
function checkSpotifyConfigStatus(cfg) {
let btnGear = document.getElementById('btnGear'), banner = document.getElementById('spotConfigBanner'), lblStatus = document.getElementById('lbl_spot_status');
let isLinked = !!(cfg && cfg.linked), isVaultSynced = !!(cfg && cfg.vault_synced) || isLinked || (localStorage.getItem('st_vault_synced') === '1');
let hasClient = !!(cfg && cfg.client && cfg.client.length > 5), hasSecret = !!(cfg && cfg.secret && cfg.secret.length > 5);
let p1 = document.getElementById('spotStep1'), p2 = document.getElementById('spotStep2'), p3 = document.getElementById('spotStep3'), p4 = document.getElementById('spotStep4'), gwLbl = document.getElementById('lbl_gateway_status'), btnSpot = document.getElementById('btnSpotLink');
if (p1) p1.style.color = hasClient ? '#00ff66' : '#ffaa00';
if (p2) p2.style.color = hasSecret ? '#00ff66' : '#ffaa00';
if (p3) { p3.innerText = t('SPOT_STEP3') + (isVaultSynced ? " ✅" : ""); p3.style.color = isVaultSynced ? '#00ff66' : '#00ffcc'; }
if (p4) { p4.innerText = t('SPOT_STEP4') + (isLinked ? " ✅" : ""); p4.style.color = isLinked ? '#00ff66' : (isVaultSynced ? '#1db954' : '#ff3344'); }
if (gwLbl) {
  if (isLinked) gwLbl.innerText = "✅ LINKED (tokens stored only in the ESP32)";
  else if (isVaultSynced) gwLbl.innerText = "✅ SAVED IN THE ESP32";
  else gwLbl.innerText = t('VAULT_PENDING');
  gwLbl.style.color = (isLinked || isVaultSynced) ? "#00ffcc" : "#888";
}
if (btnSpot) {
  let canLink = isLinked || isVaultSynced;
  btnSpot.style.pointerEvents = (canLink && !isLinked) ? "auto" : "none";
  btnSpot.style.opacity = isLinked ? "0.7" : (canLink ? "1" : "0.5");
  btnSpot.style.borderColor = canLink ? "#1db954" : "#555";
  btnSpot.style.color = canLink ? "#1db954" : "#555";
  btnSpot.innerText = isLinked ? ("✅ SPOTIFY ALREADY LINKED") : ("🔗 LINK SPOTIFY ACCOUNT");
}
let ok = isLinked;
if (btnGear) btnGear.classList.toggle('gear-alert', !ok);
if (banner) banner.style.display = ok ? 'none' : 'block';
if (lblStatus) {
  lblStatus.innerText = isLinked ? ("✅ LINKED") : ("⚠️ PENDING");
  lblStatus.style.color = isLinked ? "#00ff66" : "#ff4444";
}
let btnUnlink = document.getElementById('btnSpotUnlink');
if (btnUnlink) btnUnlink.style.display = isLinked ? "block" : "none";
let lblUser = document.getElementById('lbl_sniff');
if (lblUser) {
  if (cfg && cfg.user && cfg.user !== "") {
    lblUser.innerText = cfg.user;
    lblUser.style.color = "#00ff66";
  } else if (isLinked) {
    lblUser.innerText = "Connected";
    lblUser.style.color = "#00ff66";
  } else {
    lblUser.innerText = t('NONE_PLAY_SNIFF');
    lblUser.style.color = "#ff4444";
  }
}
let npTrk = document.getElementById('npTrack'), npArt = document.getElementById('npArtist');
if (!ok && npTrk && (npTrk.innerText === "AWAITING..." || npTrk.innerText === "SCANNING..." || npTrk.innerText === "ESPERANDO...")) {
  npTrk.innerText = "CONFIGURE SPOTIFY";
  npArt.innerText = "Tap gear ⚙️ to link";
  npArt.style.color = "#ffaa00";
}

let cInput = document.getElementById('cfg_client');
let sInput = document.getElementById('cfg_secret');
let cVal = cInput ? cInput.value.trim() : '';
let sVal = sInput ? sInput.value.trim() : '';
let box1Click = document.getElementById('box_mode_1click');
let boxDev = document.getElementById('box_mode_dev');
let lock1ClickMsg = document.getElementById('lock_1click_msg');
let lockDevMsg = document.getElementById('lock_dev_msg');
let btn1Click = document.getElementById('btnSpotOneClick');

let is1Click = !!(cfg && cfg.is_1click);
if (box1Click) box1Click.style.display = (cfg && (cfg.quick_available || is1Click)) ? 'block' : 'none';
{ let ru = document.getElementById('cfg_redirect_uri'); if (ru && cfg && cfg.oauth_redirect) ru.value = cfg.oauth_redirect; }
{ let tzs = document.getElementById('cfg_timezone'); if (tzs && cfg && cfg.tz) tzSelectValue(cfg.tz); }
if (isLinked) {
  if (is1Click) {
    if (boxDev) { boxDev.style.opacity = '0.35'; boxDev.style.pointerEvents = 'none'; }
    if (lockDevMsg) { lockDevMsg.style.display = 'block'; lockDevMsg.innerText = t('LOCK_DEV_MSG'); }
    if (cInput) cInput.disabled = true;
    if (sInput) sInput.disabled = true;
    if (box1Click) { box1Click.style.opacity = '1'; box1Click.style.pointerEvents = 'auto'; }
    if (lock1ClickMsg) lock1ClickMsg.style.display = 'none';
    if (btn1Click) {
      btn1Click.style.background = '#00ff66';
      btn1Click.style.color = '#000';
      let lbl1 = document.getElementById('lbl_btn_1click');
      if (lbl1) lbl1.innerText = '✅ 1-CLICK ACTIVE & CONNECTED';
    }
  } else {
    if (box1Click) { box1Click.style.opacity = '0.35'; box1Click.style.pointerEvents = 'none'; }
    if (lock1ClickMsg) { lock1ClickMsg.style.display = 'block'; lock1ClickMsg.innerText = t('LOCK_1CLICK_MSG'); }
    if (boxDev) { boxDev.style.opacity = '1'; boxDev.style.pointerEvents = 'auto'; }
    if (lockDevMsg) lockDevMsg.style.display = 'none';
    if (cInput) cInput.disabled = false;
    if (sInput) sInput.disabled = false;
  }
} else {
  if (btn1Click) {
    btn1Click.style.background = '#1db954';
    btn1Click.style.color = '#000';
    let lbl1 = document.getElementById('lbl_btn_1click');
    if (lbl1) lbl1.innerText = t('LBL_BTN_1CLICK');
  }
  if (cVal.length > 0 || sVal.length > 0) {
    if (box1Click) { box1Click.style.opacity = '0.35'; box1Click.style.pointerEvents = 'none'; }
    if (lock1ClickMsg) { lock1ClickMsg.style.display = 'block'; lock1ClickMsg.innerText = t('LOCK_1CLICK_MSG'); }
    if (boxDev) { boxDev.style.opacity = '1'; boxDev.style.pointerEvents = 'auto'; }
    if (lockDevMsg) lockDevMsg.style.display = 'none';
  } else {
    if (box1Click) { box1Click.style.opacity = '1'; box1Click.style.pointerEvents = 'auto'; }
    if (lock1ClickMsg) lock1ClickMsg.style.display = 'none';
    if (boxDev) { boxDev.style.opacity = '1'; boxDev.style.pointerEvents = 'auto'; }
    if (lockDevMsg) lockDevMsg.style.display = 'none';
    if (cInput) cInput.disabled = false;
    if (sInput) sInput.disabled = false;
  }
}
}

function handleDevInputChanged() {
  let cVal = (document.getElementById('cfg_client')?.value || '').trim();
  let sVal = (document.getElementById('cfg_secret')?.value || '').trim();
  let box1Click = document.getElementById('box_mode_1click');
  let lock1ClickMsg = document.getElementById('lock_1click_msg');
  let lblSt = document.getElementById('lbl_spot_status');
  let isLinked = lblSt && (lblSt.innerText.indexOf('LINKED') !== -1 || lblSt.innerText.indexOf('VINCULADO') !== -1);
  if (isLinked) return;
  if (cVal.length > 0 || sVal.length > 0) {
    if (box1Click) { box1Click.style.opacity = '0.35'; box1Click.style.pointerEvents = 'none'; }
    if (lock1ClickMsg) {
      lock1ClickMsg.style.display = 'block';
      lock1ClickMsg.innerText = t('LOCK_1CLICK_MSG');
    }
  } else {
    if (box1Click) { box1Click.style.opacity = '1'; box1Click.style.pointerEvents = 'auto'; }
    if (lock1ClickMsg) lock1ClickMsg.style.display = 'none';
  }
}
function handleSeekInput(val) {
  isSeeking = true;
  clearTimeout(seekWatchdogTimer);
  seekWatchdogTimer = setTimeout(() => { isSeeking = false; }, 4000);
  localCurTime = parseInt(val) || 0;
  trackBaseTime = localCurTime;
  trackBaseTimestamp = Date.now();
  let elCur = document.getElementById('timeCurrent');
  if (elCur) elCur.innerText = formatTime(localCurTime);
  let progEl = document.getElementById('trackProgress');
  if (progEl) paintTimeSlider(progEl);
}
async function commitSeek(val) {
  let now = Date.now();
  clearTimeout(seekWatchdogTimer);
  seekWatchdogTimer = setTimeout(() => { isSeeking = false; }, 3500);
  if (now - lastSeekTime < 350) return;
  lastSeekTime = now;
  let targetSec = parseInt(val) || 0;
  localCurTime = targetSec;
  trackBaseTime = targetSec;
  trackBaseTimestamp = Date.now();
  let progEl = document.getElementById('trackProgress');
  if (progEl) {
    progEl.value = targetSec;
    paintTimeSlider(progEl);
  }
  let elCur = document.getElementById('timeCurrent');
  if (elCur) elCur.innerText = formatTime(targetSec);
  let ip = getCurrentIP();
  let mac = getCurrentMac();
  if (!commitSeek._viaEsp && typeof window.stWsSendReq === 'function') {
    const sent = window.stWsSendReq(ip, 'userTrackControl', '<TrackControl startSecond="' + targetSec + '">SEEK_TO_TIME</TrackControl>', (resp) => {
      if (resp && resp.indexOf('<errors') === -1) {
        fetch(`bose.php?action=key_note&val=SEEK_${targetSec}&ip=${ip}&t=${Date.now()}`).catch(() => {});
        setTimeout(() => { isSeeking = false; pollAll(false); }, 600);
      } else {
        console.warn('Seek local no aceptado, uso el ESP:', resp);
        commitSeek._viaEsp = true; lastSeekTime = 0;
        try { commitSeek(targetSec); } finally { commitSeek._viaEsp = false; }
      }
    });
    if (sent) return;
  }
  if (isCurrentSpeakerForeign()) {
    document.getElementById('npArtist').innerText = "⚠️ Music from another Spotify account: seek from that account's Spotify app";
    document.getElementById('npArtist').style.color = "#ffcc00";
    setTimeout(() => { isSeeking = false; document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 4000);
    return;
  }
  let spotDev = (mac && macToSpotifyId[mac]) ? macToSpotifyId[mac] : "";
  if (!spotDev && globalSource === "SPOTIFY" && typeof getTargetDeviceId === 'function') {
    try { spotDev = await getTargetDeviceId(false); } catch(e){}
  }
  let url = `bose.php?action=seek&val=${targetSec}&ip=${ip}`;
  if (spotDev) url += `&spot_device=${encodeURIComponent(spotDev)}`;
  url += `&t=${now}`;
  fetch(url).catch(e => console.error("Seek err:", e)).finally(() => {
    setTimeout(() => { isSeeking = false; pollAll(false); }, 1500);
  });
}
let currentPlayingPresetId = null;
let currentEspActivePreset = 0;
let currentActiveContextUri = "";
let currentStationUrl = "";
let sleepTimerInterval = null;
let sleepRemainingSec = 0;
let lastSleepCheck = 0;
let unliberatedNoticeUntil = 0;
let lastNoticeSpkIp = "";
function toggleAccordion(id) {
const body = document.getElementById(id);
const arrow = document.getElementById(id + '_arrow');
if (!body) return;
const isOpen = (body.style.display === 'block');
body.style.display = isOpen ? 'none' : 'block';
if (arrow) arrow.innerText = isOpen ? '▶' : '▼';
if (!isOpen && id === 'sec_tools') updateToolSpeakerStatus();
if (!isOpen && id === 'sec_n7flags') cloudSvcRefresh();
if (!isOpen && id === 'sec_n7flags') loadN7FlagsUI();
}
function collapseAllOptAccordions() {
  const optSections = ['sec_handoff', 'sec_sleep', 'sec_clock', 'sec_alarm', 'sec_comfort', 'sec_bass'];
  optSections.forEach(id => {
    const body = document.getElementById(id);
    const arrow = document.getElementById(id + '_arrow');
    if (body) body.style.display = 'none';
    if (arrow) arrow.innerText = '▶';
  });
}
function closeOptModal() {
  collapseAllOptAccordions();
  const m = document.getElementById('optModal');
  if (m) m.style.display = 'none';
}
function highlightSleepBtn(mins) {
activeSleepMins = mins;
[15, 30, 60].forEach(n => {
let btn = document.getElementById(`btnSleep${n}`);
if (btn) {
if (mins === n) {
btn.style.borderColor = '#ffea00';
btn.style.color = '#ffea00';
btn.style.background = '#332b00';
} else {
  btn.style.borderColor = '#0077b6';
  btn.style.color = '#f0f6fc';
  btn.style.background = '#111';
}
}
});
}
function checkCurrentSpeakerSleep() {
  const currentIp = getCurrentIP();
  if (!currentIp) return;
  fetch(`bose.php?action=get_sleep&ip=${currentIp}&t=${Date.now()}`).then(r => r.json()).then(data => {
    if (data && data.ip === getCurrentIP() && data.active && data.remaining > 0) {
      sleepRemainingSec = data.remaining;
      if (!sleepTimerInterval) sleepTimerInterval = setInterval(updateSleepClock, 1000);
      updateSleepClock();
      let approxMin = Math.round(data.remaining / 60);
      if (approxMin > 45) highlightSleepBtn(60);
      else if (approxMin > 20) highlightSleepBtn(30);
      else if (approxMin > 0) highlightSleepBtn(15);
    } else if (data && data.ip === getCurrentIP() && !data.active) {
      sleepRemainingSec = 0;
      updateSleepClock();
      highlightSleepBtn(0);
    }
  }).catch(e => {});
}

function updateSleepClock() {
  let badge = document.getElementById('npSleepBadge');
  let clock = document.getElementById('sleepTimerClock');
  let banner = document.getElementById('sleepStatusBanner');
  let valSpan = document.getElementById('sleepTimerValue');
  let curSpk = allSpeakers.find(x => x.ip === getCurrentIP());
  let spkName = curSpk ? curSpk.name : ("this speaker");

  if (sleepRemainingSec <= 0) {
    if (badge) badge.style.display = 'none';
    if (banner) banner.style.display = 'none';
    highlightSleepBtn(0);
    if (sleepTimerInterval) { clearInterval(sleepTimerInterval); sleepTimerInterval = null; }
    return;
  }
  if (badge) badge.style.display = 'inline-block';
  let m = Math.floor(sleepRemainingSec / 60);
  let s = sleepRemainingSec % 60;
  let timeStr = (m < 10 ? '0' : '') + m + ':' + (s < 10 ? '0' : '') + s;
  if (clock) clock.innerText = timeStr;
  if (banner && valSpan) {
    banner.style.display = 'block';
    let bannerTitle = "⏱️ SLEEP TIMER ACTIVE ON";
    banner.innerHTML = `${bannerTitle} <b>${escHtml(spkName)}</b>: <span id="sleepTimerValue" style="color:#fff; font-weight:bold;">${timeStr} min</span>`;
  }
  sleepRemainingSec--;
}

function setSleep(mins) {
  let ip = getCurrentIP();
  sendBoseCommand('sleep', mins, ip);
  highlightSleepBtn(mins);
  if (mins > 0) {
    sleepRemainingSec = mins * 60;
    if (sleepTimerInterval) clearInterval(sleepTimerInterval);
    updateSleepClock();
    sleepTimerInterval = setInterval(updateSleepClock, 1000);
  } else {
    sleepRemainingSec = 0;
    updateSleepClock();
  }
}
var dtGeneral = false;
function dtLocalGet() { try { const v = localStorage.getItem('stpro_dt'); return (v === '1' || v === '0') ? v : ''; } catch(e) { return ''; } }
function applyDoubleTapUI() {
  const loc = dtLocalGet();
  const show = (loc === '1') ? true : (loc === '0') ? false : dtGeneral;
  let dtEl = document.getElementById('doubleTapContainer');
  if (dtEl) dtEl.style.display = show ? 'block' : 'none';
  let chk = document.getElementById('chkDoubleTap');
  if (chk) chk.checked = !!dtGeneral;
  let sel = document.getElementById('selDoubleTapLocal');
  if (sel) sel.value = loc;
}
function loadDoubleTapUI() {
  applyDoubleTapUI();
  fetch(`bose.php?action=get_double_tap&t=${Date.now()}`).then(r => r.json()).then(data => {
    if (data && data.enabled !== undefined) { dtGeneral = !!data.enabled; applyDoubleTapUI(); }
  }).catch(e => {});
}
function setDoubleTapLocal(v) {
  try { if (v === '1' || v === '0') localStorage.setItem('stpro_dt', v); else localStorage.removeItem('stpro_dt'); } catch(e) {}
  applyDoubleTapUI();
}
async function toggleDoubleTapSetting(enabled) {
try {
dtGeneral = !!enabled;
applyDoubleTapUI();
await fetch(`bose.php?action=set_double_tap&val=${enabled ? '1' : '0'}&t=${Date.now()}`);
} catch(e) { console.error("DT error:", e); }
}
async function loadN7FlagsUI() {
  try {
    let r = await fetch(`bose.php?action=get_n7_flags&t=${Date.now()}`);
    let d = await r.json();
    ['long_press', 'spotify_true', 'yellow_autoclear'].forEach(k => {
      let chk = document.getElementById('chkN7_' + k);
      if (chk && d[k] !== undefined) chk.checked = !!d[k];
    });
    { let a = document.getElementById('chkSrvMaster'); if (a && d.srv_master !== undefined) a.checked = !!d.srv_master; }
    { let b = document.getElementById('chkNetPolice'); if (b && d.net_police !== undefined) b.checked = !!d.net_police; }
    { let mf = document.getElementById('cfg_marge_form'); if (mf && d.marge_form !== undefined) mf.value = String(d.marge_form); }
    renderOpModeUI(!!d.spotify_true);
  } catch(e) {}
}
function renderOpModeUI(isBose) {
  opIsBose = !!isBose; try { cloudSvcRender(); } catch(e) {}
  let bC = document.getElementById('btnModeClassic'), bB = document.getElementById('btnModeBose');
  if (bC) { bC.style.background = isBose ? '#000' : '#00aaff'; bC.style.color = isBose ? '#00aaff' : '#000'; }
  if (bB) { bB.style.background = isBose ? '#ffcc00' : '#000'; bB.style.color = isBose ? '#000' : '#ffcc00'; }
  { let md = document.getElementById('lbl_mode_desc'); if (md) md.innerHTML = t('MODE_BOSE_DESC'); }
  let prep = document.getElementById('btnMiniBosePrepare');
  if (prep) prep.style.display = isBose ? 'block' : 'none';
  { let mf = document.getElementById('cfg_marge_form'), o = t('N9_MARGE_FORM_OPTS');
    if (mf && Array.isArray(o)) for (let i = 0; i < mf.options.length && i < o.length; i++) mf.options[i].text = o[i]; }
  { let adv = document.getElementById('modeAdvanced'); if (adv && !isBose) adv.open = true; }
  let aids = document.getElementById('zombieAidsBox');
  if (aids) aids.style.display = 'block';
  { let pb = document.getElementById('presetsModeBose'), pc = document.getElementById('presetsModeClassic');
    if (pb) pb.style.display = isBose ? 'block' : 'none';
    if (pc) pc.style.display = isBose ? 'none' : 'block'; }
  { let en = (currentLang === 'en');
    const setTxt = (id, text) => { let el = document.getElementById(id); if (el) el.innerText = text; };
    setTxt('lbl_bose_presets_title', 'Presets in Native mode:');
    setTxt('lbl_bose_presets_desc', 'Universal per account (like Bose): speakers with the same Spotify account share their 6 presets and store them NATIVELY (the speaker plays them by itself).');
    setTxt('lbl_migrate_note', 'With the speaker OFF (standby). Uses the presets stored in the STPro.'); }
}
async function setOpModeUI(mode) {
  if (mode === 'bose' && !confirm(t('N7_SPOTIFY_TRUE_CONFIRM'))) return;
  try { await fetch(`bose.php?action=set_mode&val=${mode}&t=${Date.now()}`); } catch(e) {}
  loadN7FlagsUI();
}
async function srvPanelSeenUI() {
  try { await fetch(`bose.php?action=get_n7_flags&panel=1&t=${Date.now()}`); } catch(e) {}
}
async function setSrvMasterUI(on) {
  let en = (currentLang === 'en');
  let msg = on
    ? ('ON: the STPro will point each speaker to itself (local s.t@IP), one at a time and only in standby (each restarts once). It never pairs or changes accounts. Continue?')
    : ('OFF: the STPro will return ALL speakers to the Bose cloud (https://streaming.bose.com, as from factory), one at a time in standby. Continue?');
  if (!confirm(msg)) { loadN7FlagsUI(); return; }
  try { await fetch(`bose.php?action=set_srv_master&val=${on ? '1' : '0'}&t=${Date.now()}`); } catch(e) {}
  loadN7FlagsUI();
}
async function setNetPoliceUI(on) {
  try { await fetch(`bose.php?action=set_net_police&val=${on ? '1' : '0'}&t=${Date.now()}`); } catch(e) {}
  loadN7FlagsUI();
}
async function setMargeFormUI(v) {
  try {
    let r = await fetch(`bose.php?action=set_marge_form&val=${encodeURIComponent(v)}&t=${Date.now()}`);
    if (r.ok) alert(t('N9_MARGE_FORM_OK'));
  } catch(e) { console.error("marge form error:", e); }
  loadN7FlagsUI();
}
async function setN7FlagUI(name, enabled) {
  try {
    if (name === 'spotify_true' && enabled) {
      let spk = (allSpeakers || []).find(x => x.ip === getCurrentIP());
      if (!confirm(t('N7_SPOTIFY_TRUE_CONFIRM').replace('{spk}', spk ? spk.name : getCurrentIP()))) { loadN7FlagsUI(); return; }
    }
    await fetch(`bose.php?action=set_n7_flag&name=${encodeURIComponent(name)}&val=${enabled ? '1' : '0'}&ip=${encodeURIComponent(getCurrentIP())}&t=${Date.now()}`);
  } catch(e) { console.error("N7 flag error:", e); }
  loadN7FlagsUI();
}
async function miniBosePrepareUI() {
  let ip = getCurrentIP();
  if (!ip) { alert(t('ALERT_SELECT_SPEAKER')); return; }
  let spk = (allSpeakers || []).find(x => x.ip === ip);
  let name = spk ? spk.name : ip;
  if (!confirm(t('N7_MB_PREPARE_CONFIRM').replace('{spk}', name))) return;
  try {
    let res = await fetch(`bose.php?action=mini_bose_prepare&ip=${encodeURIComponent(ip)}&t=${Date.now()}`);
    let txt = await res.text();
    alert(res.ok ? t('N7_MB_PREPARE_OK').replace('{spk}', name) : (t('N7_MB_PREPARE_ERR') + txt));
  } catch(e) { alert(t('N7_MB_PREPARE_ERR') + e); }
}
async function loadPresetsInfo(targetIp = null, targetMac = null) {
try {
let ip = targetIp || getCurrentIP();
let mac = targetMac || "";
if (!mac && ip) {
  let spk = allSpeakers.find(x => x.ip === ip);
  if (spk && spk.mac) mac = spk.mac;
}
let url = `bose.php?action=get_presets_info&t=${Date.now()}`;
if (ip) url += `&speaker=${encodeURIComponent(ip)}`;
if (mac) url += `&mac=${encodeURIComponent(mac)}`;
let res = await fetch(url);
let list = await res.json();
presetsMap = {};
list.forEach(p => {
presetsMap[p.id] = p;
});
refreshPresetTooltips();
updateActivePresetDisplay();
} catch(e) { console.error("Preset info error:", e); }
}
function presetTooltip(n) {
  const en = (currentLang === 'en');
  let p = null; try { p = presetsMap ? presetsMap[n] : null; } catch (e) {}
  const has = p && p.source && p.source !== "" && p.source !== "EMPTY";
  if (!has) return `Preset ${n}: empty`;
  const s = String(p.source).toUpperCase();
  const kind = s.indexOf("SPOTIFY") !== -1 ? "Spotify" : ((s.indexOf("RADIO") !== -1 || s.indexOf("TUNEIN") !== -1 || s.indexOf("UPNP") !== -1) ? "Radio" : p.source);
  const nm = (p.name && p.name !== ("Preset " + n)) ? p.name : ("(no name)");
  return `${n} · ${nm} (${kind})`;
}
function refreshPresetTooltips() {
  [1, 2, 3, 4, 5, 6, 11, 22, 33, 44, 55, 66].forEach(n => { const b = document.getElementById(`pbtn_${n}`); if (b) b.title = presetTooltip(n); });
}
function isPresetMatchingCurrent(item) {
if (!item) return false;
if (globalSource === "STANDBY" || currentTrackName === "STANDBY" || globalPlayState === "STOP_STATE") {
return false;
}
if (globalSource === "SPOTIFY" || item.source === "SPOTIFY") {
  if (currentActiveContextUri && item.uri) {
    return (currentActiveContextUri.trim() === item.uri.trim());
  }
  if (currentEspActivePreset > 0 && item.id == currentEspActivePreset && !currentActiveContextUri) {
    if (globalSource !== "SPOTIFY") {
      let m = (currentStationUrl || "").match(/\/preset\/(\d+)\.mp3/);
      if (!m) return false;
      let n = parseInt(m[1], 10);
      if (n !== item.id && Math.floor(n / 11) !== item.id) return false;
    }
    return true;
  }
  return false;
}
if (item.uri && currentStationUrl && (currentStationUrl === item.uri || currentStationUrl.indexOf(item.uri) !== -1)) {
return true;
}
if (item.uri && currentStationUrl && currentStationUrl.indexOf('/station.mp3?') !== -1) {
  try { let u = new URL(currentStationUrl.replace(/&amp;/g, '&')).searchParams.get('u'); if (u && u === item.uri) return true; } catch(e) {}
}
if (item.name && item.name !== `Preset ${item.id}`) {
let pName = item.name.toLowerCase().trim();
let sName = (currentStationName || "").toLowerCase().trim();
if (sName && sName === pName) return true;
}
if (currentEspActivePreset > 0 && item.id == currentEspActivePreset) {
return true;
}
return false;
}
function updateActivePresetDisplay(explicitId = null) {
if (explicitId) {
currentPlayingPresetId = explicitId;
} else {
if (globalSource === "STANDBY" || currentTrackName === "STANDBY" || globalPlayState === "STOP_STATE") {
currentPlayingPresetId = null;
} else {
if (currentPlayingPresetId) {
  let activeItem = presetsMap[currentPlayingPresetId];
  if (!isPresetMatchingCurrent(activeItem)) {
    currentPlayingPresetId = null;
  }
}
if (!currentPlayingPresetId) {
  for (let id in presetsMap) {
    let item = presetsMap[id];
    if (isPresetMatchingCurrent(item)) {
      currentPlayingPresetId = item.id;
      break;
    }
  }
}
if (!currentPlayingPresetId && currentEspActivePreset > 0) {
  let espItem = presetsMap[currentEspActivePreset];
  if (isPresetMatchingCurrent(espItem)) {
    currentPlayingPresetId = currentEspActivePreset;
  } else {
    currentEspActivePreset = 0;
  }
}
}
}
let p = currentPlayingPresetId ? presetsMap[currentPlayingPresetId] : null;
if (!p && globalSource !== "STANDBY" && currentTrackName !== "STANDBY" && globalPlayState !== "STOP_STATE") {
for (let id in presetsMap) {
let item = presetsMap[id];
if (isPresetMatchingCurrent(item)) {
p = item;
currentPlayingPresetId = item.id;
break;
}
}
}
for (let i = 1; i <= 6; i++) {
let b = document.getElementById(`pbtn_${i}`);
if (b) {
let pItem = presetsMap[i];
let hasStore = pItem && pItem.source && pItem.source !== "" && pItem.source !== "EMPTY";
let isSpt = false;
let isRadio = false;
if (hasStore) {
  let src = (pItem.source || "").toUpperCase();
  if (src.indexOf("SPOTIFY") !== -1) isSpt = true;
  else if (src.indexOf("RADIO") !== -1 || src.indexOf("TUNEIN") !== -1 || src.indexOf("UPNP") !== -1 || src.indexOf("LOCAL_INTERNET_RADIO") !== -1) isRadio = true;
}

if (p && p.id == i) {
  if (isRadio) {
    b.style.borderColor = '#00aaff';
    b.style.borderWidth = '2px';
    b.style.boxShadow = '0 0 14px rgba(0,170,255,0.8)';
    b.style.color = '#00aaff';
    b.style.background = '#001a2b';
  } else {
    b.style.borderColor = '#00ff66';
    b.style.borderWidth = '2px';
    b.style.boxShadow = '0 0 14px rgba(0,255,102,0.8)';
    b.style.color = '#00ff66';
    b.style.background = '#0a2211';
  }
  b.style.opacity = '1';
} else if (hasStore) {
  b.style.borderColor = '#007730';
  b.style.borderWidth = '1px';
  b.style.boxShadow = 'none';
  b.style.background = '#000';
  b.style.color = isRadio ? '#00aaff' : '#00ff66';
  b.style.opacity = '1';
} else {
  b.style.borderColor = '#007730';
  b.style.borderWidth = '1px';
  b.style.boxShadow = 'none';
  b.style.color = 'rgba(0, 255, 102, 0.22)';
  b.style.background = '#000';
  b.style.opacity = '1';
}
}
}
[11, 22, 33, 44, 55, 66].forEach(slot => {
let b = document.getElementById(`pbtn_${slot}`);
if (b) {
let pItem = presetsMap[slot];
let hasStore = pItem && pItem.source && pItem.source !== "" && pItem.source !== "EMPTY";
let isSpt = false;
let isRadio = false;
if (hasStore) {
  let src = (pItem.source || "").toUpperCase();
  if (src.indexOf("SPOTIFY") !== -1) isSpt = true;
  else if (src.indexOf("RADIO") !== -1 || src.indexOf("TUNEIN") !== -1 || src.indexOf("UPNP") !== -1 || src.indexOf("LOCAL_INTERNET_RADIO") !== -1) isRadio = true;
}

if (p && p.id == slot) {
  b.style.borderColor = isRadio ? '#00aaff' : (isSpt ? '#00ff66' : '#ff8800');
  b.style.borderWidth = '2px';
  b.style.boxShadow = isRadio ? '0 0 14px rgba(0,170,255,0.8)' : (isSpt ? '0 0 14px rgba(0,255,102,0.8)' : '0 0 14px rgba(255,136,0,0.8)');
  b.style.color = isRadio ? '#00aaff' : (isSpt ? '#00ff66' : '#ff8800');
  b.style.background = isRadio ? '#001a2b' : (isSpt ? '#0a2211' : '#331a00');
  b.style.opacity = '1';
} else if (hasStore) {
  b.style.borderColor = '#884400';
  b.style.borderWidth = '1px';
  b.style.boxShadow = 'none';
  b.style.color = isRadio ? '#00aaff' : (isSpt ? '#00ff66' : '#ff8800');
  b.style.background = '#000';
  b.style.opacity = '1';
} else {
  b.style.borderColor = '#884400';
  b.style.borderWidth = '1px';
  b.style.boxShadow = 'none';
  b.style.color = 'rgba(255, 136, 0, 0.22)';
  b.style.background = '#000';
  b.style.opacity = '1';
}
}
});
}
let allSpeakers = []; let currentSlaves = []; let isShuffle = false;
let currentRepeat = 'REPEAT_OFF'; let activeSlider = null; let isToggling = false;
let togglingWatchdogTimer = null;
let globalZones = {}; let myCurrentMaster = "";
let isProgressBarEnabled = true;
let globalSource = "";
let globalPlayState = "PLAY_STATE";
let macToSpotifyId = {};
let currentSpotUser = "";
let lastHeavyPollTime = 0;
let isSlave = false;
let localCurTime = 0;
let localTotTime = 0;
let trackBaseTime = 0;
let trackBaseTimestamp = 0;
let currentTrackName = "";
let currentArtistName = "";
let currentAlbumName = "";
let currentDescName = "";
let currentArtUrl = "";
let currentStationName = "";
let lastContentItemLoc = "";
let lastIsStandby = false;
let lastClearedTrack = "";
let lastVolTouchTime = 0;
let volDebounceTimers = {};
function openSettings() {
document.getElementById('settingsModal').style.display = 'flex';
setTimeout(loadPowerSettingsUI, 600);
fetch('get_config').then(r => r.json()).then(data => {
document.getElementById('cfg_client').value = data.client || '';
document.getElementById('cfg_secret').value = data.secret || '';
if (data.ui_lang && data.ui_lang !== currentLang) {
  currentLang = 'en';
  localStorage.setItem('st_lang', currentLang);
  applyLanguage(currentLang);
}
let langSel = document.getElementById('cfg_language');
if (langSel) langSel.value = currentLang;
let lbl = document.getElementById('lbl_sniff');
if (data.user && data.user !== "") {
currentSpotUser = data.user;
lbl.innerText = data.user;
lbl.style.color = "#0f0";
} else {
lbl.innerText = t('NONE_PLAY_SNIFF');
lbl.style.color = "#ff4444";
}
if (data.ip) updateEspIpDisplay(data.ip);
if (data.mdns) updateMdnsDisplay(data.mdns);
if (data.clock_display !== undefined) {
  let chkClock = document.getElementById('chkClockDisplay');
  if (chkClock) chkClock.checked = data.clock_display;
}
if (data.alarm_enabled !== undefined) currentAlarmEnabled = !!data.alarm_enabled;
if (data.alarm_speaker) radarAlarmSpeaker = data.alarm_speaker;
if (data.alarm_time) {
  globalAlarmTime = data.alarm_time;
  let tInp = document.getElementById('cfg_alarm_time');
  if (tInp) tInp.value = data.alarm_time;
}
if (data.alarm_preset) {
  globalAlarmPreset = data.alarm_preset;
  let pSel = document.getElementById('cfg_alarm_preset');
  if (pSel) pSel.value = data.alarm_preset;
}
if (data.alarm_volume) {
  globalAlarmVol = data.alarm_volume;
  let vSel = document.getElementById('cfg_alarm_vol');
  if (vSel) vSel.value = data.alarm_volume;
}
if (data.alarm_mode) {
  globalAlarmMode = data.alarm_mode;
  let mSel = document.getElementById('cfg_alarm_mode');
  if (mSel) mSel.value = data.alarm_mode;
}
if (data.spk_alarms && typeof data.spk_alarms === 'object') { spkAlarmsMap = data.spk_alarms; try { updateNowPlayingAlarmBadge(); } catch (e) {} }
loadSpeakerAlarmUI(getCurrentIP());
let lnSel = document.getElementById('cfg_link_node_mode');
if (lnSel) lnSel.value = localStorage.getItem('st_link_node_mode') || 'auto';
if (data.safe_vol_en !== undefined) {
  let svChk = document.getElementById('chkSafeVolEnable');
  if (svChk) svChk.checked = !!data.safe_vol_en;
}
if (data.safe_vol_lvl !== undefined) {
  let svSel = document.getElementById('cfg_safe_vol_lvl');
  if (svSel) svSel.value = data.safe_vol_lvl;
}
if (data.wk_reboot !== undefined) {
  let chkWk = document.getElementById('chkWkReboot');
  if (chkWk) chkWk.checked = !!data.wk_reboot;
}
if (data.version) {
  let otaVerEl = document.getElementById('ota_current_ver');
  if (otaVerEl) otaVerEl.innerText = data.version;
}
checkSpotifyConfigStatus(data);
startSysinfoPolling();
}).catch(e => console.log(e));
loadDoubleTapUI();
loadN7FlagsUI();
}
function collapseAllSettingsAccordions() {
  const modal = document.getElementById('settingsModal');
  if (!modal) return;
  const bodies = modal.querySelectorAll('.accordion-body');
  bodies.forEach(b => { b.style.display = 'none'; });
  const arrows = modal.querySelectorAll('.acc-arrow');
  arrows.forEach(a => { a.innerText = '▶'; });
}
function closeSettings() {
  stopSysinfoPolling();
  collapseAllSettingsAccordions();
  document.getElementById('settingsModal').style.display = 'none';
}
function healthAgoText(clk, agoSec, n) {
  let when = '';
  if (agoSec !== undefined && agoSec >= 0) {
    if (agoSec < 60) when = `${agoSec} s ago`;
    else if (agoSec < 3600) when = `${Math.floor(agoSec / 60)} min ago`;
    else when = `${Math.floor(agoSec / 3600)} h ago`;
  }
  let parts = [];
  if (clk) parts.push(clk);
  if (when) parts.push(when);
  if (n > 1) parts.push(`x${n}`);
  return parts.length ? ` (${parts.join(' · ')})` : '';
}
function applyHealthIndicators(d) {
  if (!d) return;
  const lvl = d.alert_level || 0;
  const gear = document.getElementById('btnGear');
  if (gear) {
    gear.classList.toggle('gear-health-red', lvl === 2);
    gear.classList.toggle('gear-health-yellow', lvl === 1);
  }
  const acc = document.getElementById('accTelemetry');
  if (acc) {
    acc.classList.toggle('telem-blink-red', lvl === 2);
    acc.classList.toggle('telem-blink-yellow', lvl === 1);
  }
  const box = document.getElementById('healthAlertBox');
  if (box) {
    box.style.display = (lvl > 0) ? 'block' : 'none';
    box.style.borderColor = (lvl === 2) ? '#ff3344' : '#ffcc00';
  }
  const r = document.getElementById('healthAlertRed');
  if (r) {
    r.style.display = d.alert_red_msg ? 'block' : 'none';
    r.innerText = d.alert_red_msg ? ('🔴 ' + d.alert_red_msg + healthAgoText(d.alert_red_clk, d.alert_red_ago, d.alert_red_n)) : '';
  }
  const y = document.getElementById('healthAlertYellow');
  if (y) {
    y.style.display = d.alert_yellow_msg ? 'block' : 'none';
    y.innerText = d.alert_yellow_msg ? ('🟡 ' + d.alert_yellow_msg + healthAgoText(d.alert_yellow_clk, d.alert_yellow_ago, d.alert_yellow_n)) : '';
  }
  const bl = document.getElementById('btnHealthLogs');
  if (bl) bl.innerText = '📋 VIEW LOG';
  const br = document.getElementById('btnHealthReset');
  if (br) br.innerText = '🧹 CLEAR ALERT';
}
async function resetHealthUI() {
  const msg = "Before clearing, CHECK THE LOG (📋 VIEW LOG) so you know what happened.\n\nThe log itself is NOT deleted; only the traffic-light alerts and the 💡 suggestions.\n\nHave you checked it and want to clear them?";
  if (!confirm(msg)) return;
  try { await fetch(`bose.php?action=reset_health&t=${Date.now()}`); } catch (e) {}
  try { if (typeof window.rsLoad === 'function') window.rsLoad(); else if (typeof rsLoad === 'function') rsLoad(); } catch (e) {}
  try {
    const res = await fetch(`api/sysinfo?t=${Date.now()}`);
    applyHealthIndicators(await res.json());
  } catch (e) {}
  if (sysinfoTimer) fetchSysinfo();
}
async function loadPowerSettingsUI() {
  const en = (currentLang === 'en');
  const setT = (id, s) => { const e = document.getElementById(id); if (e) e.innerText = s; };
  setT('lbl_pwr_title', '⏻ SPEAKER POWER');
  setT('lbl_pwr_autooff', 'STPro auto-off (on but not playing):');
  setT('lbl_pwr_ps', 'Bose power saving (as in the Bose app):');
  setT('lbl_pwr_note', 'In multiroom, the slave speaker gets Bose power saving turned off automatically while the zone lasts and restored afterwards, so it does not cut the music.');
  const list = document.getElementById('pwrSpeakerList');
  if (list) list.innerText = 'Checking speakers...';
  try {
    const r = await fetch(`bose.php?action=get_power_settings&t=${Date.now()}`);
    const d = await r.json();
    const sel = document.getElementById('selAutoOff');
    if (sel) sel.value = String(d.auto_off || 0);
    if (!list) return;
    list.innerHTML = '';
    (d.speakers || []).forEach(s => {
      const row = document.createElement('div');
      row.style.cssText = 'display:flex; justify-content:space-between; align-items:center; padding:3px 0; border-bottom:1px dashed #112233;';
      const name = document.createElement('span');
      name.style.color = '#cfe';
      name.innerText = s.name || s.ip;
      row.appendChild(name);
      const right = document.createElement('span');
      if (s.capable === 1) {
        const lab = document.createElement('label');
        lab.style.cssText = 'display:flex; align-items:center; gap:4px; color:#00ffcc; cursor:pointer;';
        const chk = document.createElement('input');
        chk.type = 'checkbox';
        chk.checked = (s.enabled === 1);
        chk.style.accentColor = '#00ffcc';
        chk.onchange = () => setPowerSavingUI(s.ip, chk.checked, chk);
        lab.appendChild(chk);
        const tx = document.createElement('span');
        tx.innerText = s.zone_override ? ('ON (paused: multiroom)') : ('Active');
        lab.appendChild(tx);
        right.appendChild(lab);
      } else {
        right.style.color = '#666';
        right.innerText = (s.capable === 0) ? ('not available on this model')
                                           : ('no response');
      }
      row.appendChild(right);
      list.appendChild(row);
    });
    if (!list.children.length) list.innerText = 'No speakers';
  } catch (e) {
    if (list) list.innerText = 'Could not read speakers';
  }
}
async function saveAutoOffUI(v) {
  try { await fetch(`bose.php?action=set_auto_off&val=${encodeURIComponent(v)}&t=${Date.now()}`); } catch (e) {}
}
async function setPowerSavingUI(ip, enabled, chk) {
  try {
    const r = await fetch(`bose.php?action=set_power_saving&ip=${ip}&val=${enabled ? '1' : '0'}&t=${Date.now()}`);
    const t = await r.text();
    if (t !== 'OK' && chk) chk.checked = !enabled;
  } catch (e) { if (chk) chk.checked = !enabled; }
}
async function pollHealthIndicators() {
  if (document.hidden) return;
  try {
    const res = await fetch(`api/sysinfo?t=${Date.now()}`);
    applyHealthIndicators(await res.json());
  } catch (e) {}
}
setTimeout(pollHealthIndicators, 4000);
setInterval(pollHealthIndicators, 15000);
let sysinfoTimer = null;
function startSysinfoPolling() {
  fetchSysinfo();
  if (sysinfoTimer) clearInterval(sysinfoTimer);
  sysinfoTimer = setInterval(fetchSysinfo, 2000);
}
function stopSysinfoPolling() {
  if (sysinfoTimer) {
    clearInterval(sysinfoTimer);
    sysinfoTimer = null;
  }
}
async function fetchSysinfo() {
  try {
    let res = await fetch(`api/sysinfo?t=${Date.now()}`);
    let d = await res.json();
    if (d.spot_user) currentSpotUser = d.spot_user;
    let vEl = document.getElementById('telem_version');
    if (vEl && (d.firmware_version || d.version)) vEl.innerText = `S_TOUCH_PRO ${d.firmware_version || d.version}`;
    let otaVerEl = document.getElementById('ota_current_ver');
    if (otaVerEl && (d.firmware_version || d.version)) otaVerEl.innerText = d.firmware_version || d.version;
    let rEl = document.getElementById('telem_ram');
    if (rEl) rEl.innerText = `${d.free_heap || 0} KB`;
    let mrEl = document.getElementById('telem_min_ram');
    if (mrEl) mrEl.innerText = `${d.min_heap || d.min_free_heap || 0} KB`;
    let wEl = document.getElementById('telem_wifi');
    if (wEl) wEl.innerText = `${d.wifi_rssi || 0} dBm (${d.wifi_pct || 0}%)`;
    let tEl = document.getElementById('telem_temp');
    if (tEl) tEl.innerText = `${(d.temp_c !== undefined) ? Number(d.temp_c).toFixed(1) : '--'} °C`;
    let cEl = document.getElementById('telem_cpu');
    if (cEl) cEl.innerText = `${d.cpu_mhz || 160} MHz`;
    let cuEl = document.getElementById('telem_cpu_usage');
    if (cuEl && d.cpu_usage !== undefined) {
      let u = d.cpu_usage;
      cuEl.innerText = `${u}%`;
      cuEl.style.color = (u > 80) ? '#ff4444' : (u > 50 ? '#ffea00' : '#00ff66');
    }
    let fEl = document.getElementById('telem_flash');
    if (fEl) fEl.innerText = `${d.flash_size_mb || 4} MB`;
    if (d.bin_name !== undefined) { otaInfo = { max: d.ota_max || 0, bin: d.bin_name || '', chip: d.chip_model || '' }; renderOtaInfo(); }
    let sEl = document.getElementById('telem_ssid');
    if (sEl) sEl.innerText = d.ssid || d.wifi_ssid || '--';
    let chEl = document.getElementById('telem_ch');
    if (chEl) chEl.innerText = d.channel || d.wifi_ch || '--';
    let uEl = document.getElementById('telem_uptime');
    if (uEl) {
      if (d.uptime && typeof d.uptime === 'string' && d.uptime.length > 0) {
        uEl.innerText = d.uptime;
      } else {
        let sec = d.uptime_sec || 0;
        let d_ = Math.floor(sec / 86400);
        let h_ = Math.floor((sec % 86400) / 3600);
        let m_ = Math.floor((sec % 3600) / 60);
        let s_ = sec % 60;
        uEl.innerText = `${d_ > 0 ? d_ + 'd ' : ''}${h_}h ${m_}m ${s_}s`;
      }
    }
    applyHealthIndicators(d);
    let sem = document.getElementById('healthSemaphoreBar');
    if (sem) {
      let isLowRam = (d.free_heap !== undefined && d.free_heap < 55);
      let isWeakSignal = (d.wifi_rssi !== undefined && d.wifi_rssi < -76);
      let isRescueOrOffline = Array.isArray(networkRadar) && networkRadar.some(s => s.isOffline || s.source === 'INVALID_SOURCE');
      let memLvl = d.alert_level || 0;
      if (memLvl === 2 && !d.spot_reauth && !isLowRam) {
        sem.style.borderColor = '#ff3344';
        sem.style.background = '#220408';
        sem.style.color = '#ff3344';
        sem.innerHTML = '🔴 SOMETHING FAILED — SEE DETAIL BELOW AND THE LOG';
      } else if (memLvl === 1 && !d.spot_reauth && !isLowRam) {
        sem.style.borderColor = '#ffcc00';
        sem.style.background = '#221a04';
        sem.style.color = '#ffcc00';
        sem.innerHTML = '🟡 AN AID ACTED — SEE DETAIL BELOW AND THE LOG';
      } else if (d.spot_reauth) {
        sem.style.borderColor = '#ff3344';
        sem.style.background = '#220408';
        sem.style.color = '#ff3344';
        sem.innerHTML = '🔴 SPOTIFY: LINK EXPIRED — RE-LINK YOUR ACCOUNT IN ⚙️';
      } else if (isLowRam) {
        sem.style.borderColor = '#ff3344';
        sem.style.background = '#220408';
        sem.style.color = '#ff3344';
        sem.innerHTML = '🔴 ALERT: LOW RAM MEMORY — TAP FOR LOGS';
      } else if (isWeakSignal || isRescueOrOffline) {
        sem.style.borderColor = '#ffcc00';
        sem.style.background = '#221a04';
        sem.style.color = '#ffcc00';
        sem.innerHTML = '🟡 WARNING: WEAK SIGNAL OR SPEAKER IN RESCUE — VIEW LOGS';
      } else {
        sem.style.borderColor = '#00ff66';
        sem.style.background = '#042211';
        sem.style.color = '#00ff66';
        sem.innerHTML = '🟢 STATUS: OPTIMAL (100% STABLE) — 📋 VIEW LOGS';
      }
    }
    renderSpeakersDataSettingsUI();
  } catch(e) {}
}

function toggleWeeklyRebootUI(enabled) {
  fetch(`save_weekly_reboot?enabled=${enabled ? '1' : '0'}&t=${Date.now()}`)
    .catch(err => console.error("Error saving weekly reboot:", err));
}

function rebootEspNowUI() {
  if (!confirm("Do you want to reboot the ESP32 now (without wiping memory)?")) return;
  fetch('api/reboot', { method: 'POST' }).then(() => {
    alert("Rebooting ESP32... The page will reload in 6 seconds.");
    setTimeout(() => { location.reload(); }, 6000);
  }).catch(() => {
    setTimeout(() => { location.reload(); }, 6000);
  });
}

function renderSpeakersDataSettingsUI() {
  const curDetail = document.getElementById('cfgCurrentSpkDetail');
  const liveList = document.getElementById('cfgSpeakersLiveList');
  const select = document.getElementById('speakerSelect');
  const curIp = select ? select.value : '';

  if (curDetail) {
    let curSpk = allSpeakers.find(s => s.ip === curIp);
    if (!curSpk && Array.isArray(networkRadar)) curSpk = networkRadar.find(s => s.ip === curIp);
    if (curSpk) {
      curDetail.innerHTML = `<b style="color:#00ffcc;">${escHtml(curSpk.name)}</b><br>IP: <span style="color:#ffcc00;">${escHtml(curSpk.ip)}</span> | MAC: <span style="color:#aaa;">${escHtml(curSpk.mac || 'N/D')}</span>`;
    } else {
      curDetail.innerHTML = curIp ? `IP: ${curIp}` : ('No speaker selected');
    }
  }

  if (liveList) {
    if (!Array.isArray(networkRadar) || networkRadar.length === 0) {
      liveList.innerHTML = `<span style="color:#888;">${'(No speakers detected in Radar)'}</span>`;
      return;
    }
    let html = '';
    networkRadar.forEach(s => {
      let icon = s.isOffline ? '⚪' : '🟢';
      let stTxt = s.isOffline ? '<span style="color:#888;">OFFLINE</span>' : '<span style="color:#00ff66;">ONLINE</span>';
      let seen = (s.seenAgoSec !== undefined) ? ` <span style="color:#666;">(${`${s.seenAgoSec}s ago`})</span>` : '';
      let isCur = (s.ip === curIp) ? ` <span style="color:#ffcc00; font-weight:bold;">${'[ACTIVE]'}</span>` : '';
      let sig = (s.rssi && !s.isOffline) ? ` <span style="color:#88d9aa;">📶 ${escHtml(s.rssi)}</span>` : '';
      html += `<div style="padding:4px 0; border-bottom:1px solid #002b18;">${icon} <b>${escHtml(s.name)}</b> (${escHtml(s.ip)}) — ${stTxt}${sig}${seen}${isCur}</div>`;
    });
    liveList.innerHTML = html;
  }
}

async function rescanNetworkFromSettingsUI() {
  const btn = document.getElementById('btnRescanNetwork');
  if (btn) btn.innerText = "⏳ SCANNING NETWORK (SSDP)...";
  try {
    const res = await fetch('radar.php?force=1&t=' + Date.now());
    const raw = await res.json();
    let seenMacs = new Set(), seenIps = new Set();
    allSpeakers = (Array.isArray(raw) ? raw : []).filter(s => {
      let cleanMac = (s.mac || "").replace(/:/g, '').toUpperCase();
      if (cleanMac && cleanMac !== "UNKNOWN") {
        if (seenMacs.has(cleanMac)) return false;
        seenMacs.add(cleanMac);
      }
      if (s.ip) {
        if (seenIps.has(s.ip)) return false;
        seenIps.add(s.ip);
      }
      return true;
    });
    allSpeakers.sort((a, b) => (a.name || '').localeCompare(b.name || '', undefined, { sensitivity: 'base' }));
    const select = document.getElementById('speakerSelect');
    if (select) {
      const curVal = select.value;
      select.innerHTML = '';
      allSpeakers.forEach(s => {
        let opt = new Option(s.name, s.ip);
        opt.setAttribute('data-mac', s.mac);
        select.add(opt);
      });
      if (curVal && allSpeakers.find(s => s.ip === curVal)) select.value = curVal;
      updateDropdownNames();
    }
    await pollNetworkRadar();
    renderSpeakersDataSettingsUI();
  } catch(e) {
    console.error("Rescan Error:", e);
  } finally {
    if (btn) btn.innerText = "🔄 RESCAN NETWORK (SSDP)";
  }
}
async function saveSafeVolumeUI() {
  let en = document.getElementById('chkSafeVolEnable').checked ? 1 : 0;
  let lvl = parseInt(document.getElementById('cfg_safe_vol_lvl').value) || 30;
  let btn = document.getElementById('btnSaveSafeVol');
  if (btn) {
    btn.innerText = "⏳ SAVING...";
    btn.style.color = "#ffaa00";
  }
  try {
    let res = await fetch(`save_safe_volume?enabled=${en}&level=${lvl}&t=${Date.now()}`);
    let txt = await res.text();
    if (txt === "OK" || txt.indexOf('"ok"') !== -1 || txt.indexOf('ok') !== -1) {
      if (btn) {
        btn.innerText = "✅ SAVED";
        btn.style.color = "#00ff66";
        setTimeout(() => {
          btn.innerText = "💾 SAVE SETTING";
          btn.style.color = "#ffea00";
        }, 2000);
      }
    } else {
      alert(("Error saving: ") + txt);
    }
  } catch(e) {
    alert(("Connection error: ") + e);
  }
}
function previewBassUI(val) {
  let v = parseInt(val) || 0;
  if (v < -9) v = -9;
  if (v > 0) v = 0;
  let sl = document.getElementById('bassSlider');
  if (sl && parseInt(sl.value) !== v) sl.value = v;
  let lbl = document.getElementById('bassValLabel');
  if (lbl) {
    let tag = "";
    if (v === 0) tag = " (Normal)";
    else if (v <= -5 && v >= -7) tag = " (Night Mode)";
    else if (v === -9) tag = " (Min)";
    lbl.innerText = `${v} dB${tag}`;
    lbl.style.color = (v === 0) ? '#00ff66' : (v <= -6 ? '#00ffcc' : '#ffea00');
  }
}
function applyBassCapsUI(xml) {
  const box = document.getElementById('bassControls'), no = document.getElementById('bassNoCaps');
  if (!box || !no || !xml) return;
  const avail = /<bassAvailable>\s*true\s*<\/bassAvailable>/i.test(xml);
  box.style.display = avail ? '' : 'none';
  no.style.display = avail ? 'none' : 'block';
  if (!avail) {
    const ip = getCurrentIP(); const s = allSpeakers.find(x => x.ip === ip);
    const nm = escHtml(s ? s.name : (ip || ''));
    no.innerHTML = `ℹ️ <b>${nm}</b> has no bass control (like the Bose app: Wireless Link adapters don't have it; the bass is set on the amplifier it is connected to).`;
  } else {
    const mn = xml.match(/<bassMin>(-?\d+)<\/bassMin>/), mx = xml.match(/<bassMax>(-?\d+)<\/bassMax>/);
    const sl = document.getElementById('bassSlider');
    if (sl && mn && mx) { sl.min = mn[1]; sl.max = mx[1]; }
  }
}
function loadBassCapsUI(ip) {
  const box = document.getElementById('bassControls'), no = document.getElementById('bassNoCaps');
  if (box) box.style.display = ''; if (no) no.style.display = 'none';
  const ask = () => window.stWsSendReq && window.stWsSendReq(ip, 'bassCapabilities', '', (r) => { if (r && ip === getCurrentIP()) applyBassCapsUI(r); });
  if (!ask()) fetch(`bose.php?action=get_bass&ip=${ip}&caps=1&t=${Date.now()}`).then(r => r.text()).then(x => { if (/bassAvailable/.test(x) && ip === getCurrentIP()) applyBassCapsUI(x); }).catch(e => {});
}
function btSendUI(url, okEs, okEn) {
  const ip = getCurrentIP(); const st = document.getElementById('btStatus');
  if (!ip) return;
  const done = (r) => {
    if (!st) return;
    if (r === null) { st.style.color = '#ff9999'; st.innerText = 'The speaker did not answer.'; return; }
    const err = (r || '').match(/<error[^>]*name="([^"]*)"/);
    st.style.color = err ? '#ff9999' : '#00ff66';
    st.innerText = err ? ('⚠️ ' + err[1]) : (okEn);
  };
  if (window.stWsSendReq && window.stWsSendReq(ip, url, '', done)) { if (st) { st.style.color = '#7dd3fc'; st.innerText = '⏳'; } return; }
  fetch(`bose.php?action=bt_${url === 'enterPairingMode' ? 'pair' : 'clear'}&ip=${ip}&t=${Date.now()}`).then(r => r.text()).then(t => done(t)).catch(() => done(null));
}
function btPairUI() {
  btSendUI('enterPairingMode', '', '📲 Speaker in pairing mode: look for it in your phone Bluetooth.');
}
function btClearUI() {
  const ip = getCurrentIP(); const s = allSpeakers.find(x => x.ip === ip);
  const nm = s ? s.name : ip;
  if (!confirm(`Forget ALL phones paired with "${nm}"?`)) return;
  btSendUI('clearPairedList', '', '🗑️ Paired list cleared.');
}
let stErrT = null;
function stWsShowSpeakerError(txt) {
  const m = txt.match(/<error\b([^>]*)>([^<]*)<\/error>/); if (!m) return;
  const name = (m[1].match(/name="([^"]*)"/) || [])[1] || '';
  if (/clockDisplay/i.test(txt) || /CLOCK/i.test(name)) return;
  let el = document.getElementById('spkErrToast');
  if (!el) {
    el = document.createElement('div'); el.id = 'spkErrToast';
    el.style.cssText = 'position:fixed; left:50%; bottom:18px; transform:translateX(-50%); z-index:99999; background:#2a0a0a; color:#ffb3b3; border:1px solid #ff4444; border-radius:6px; padding:8px 12px; font-size:11px; max-width:90%; text-align:center; box-shadow:0 0 12px rgba(255,0,0,0.3);';
    el.onclick = () => { el.style.display = 'none'; };
    document.body.appendChild(el);
  }
  el.innerText = '⚠️ ' + ('Speaker says: ') + (m[2] || name) + (name && m[2] && m[2] !== name ? ' (' + name + ')' : '');
  el.style.display = 'block';
  clearTimeout(stErrT); stErrT = setTimeout(() => { el.style.display = 'none'; }, 8000);
}
function stWsOtherUpdates(txt) {
  if (txt.indexOf('<errorUpdate') !== -1) stWsShowSpeakerError(txt);
  const modal = document.getElementById('optModal');
  const optOpen = modal && modal.style.display && modal.style.display !== 'none';
  if (txt.indexOf('<bassUpdated') !== -1) loadSpeakerBassUI(getCurrentIP());
  if (optOpen && (txt.indexOf('<clockTimeUpdated') !== -1 || txt.indexOf('<systemPowerSavingUpdated') !== -1)) {
    try { openOptModal(); } catch (e) {}
  }
}
window.stWsOtherUpdates = stWsOtherUpdates;
async function loadSpeakerBassUI(ip) {
  if (!ip) return;
  loadBassCapsUI(ip);
  try {
    let res = await fetch(`bose.php?action=get_bass&ip=${ip}&t=${Date.now()}`);
    let xml = await res.text();
    let m = xml.match(/<actualbass>(-?\d+)<\/actualbass>/i) || xml.match(/<targetbass>(-?\d+)<\/targetbass>/i);
    if (m && m[1] !== undefined) {
      previewBassUI(parseInt(m[1]));
    }
  } catch(e) {}
}
async function setSpeakerBassUI(val) {
  let v = parseInt(val);
  if (isNaN(v)) v = 0;
  if (v < -9) v = -9;
  if (v > 0) v = 0;
  previewBassUI(v);
  let ip = getCurrentIP();
  if (!ip) return;
  try {
    await fetch(`bose.php?action=set_bass&ip=${ip}&val=${v}&t=${Date.now()}`);
  } catch(e) {}
}
var otaInfo = { max: 0, bin: '', chip: '' };
function renderOtaInfo() {
  let el = document.getElementById('lbl_ota_desc'); if (!el) return;
  let en = (currentLang === 'en'), kb = otaInfo.max ? Math.round(otaInfo.max / 1024) : 0;
  let extra = otaInfo.bin ? (`<br>File for this unit: <b style="color:#00ffff;">${escHtml(otaInfo.bin)}</b>` + (kb ? ` · OTA slot: ${kb} KB. A larger .bin (e.g. ESP32-C3) must be flashed over USB.` : ` · This unit has no OTA slot: flash over USB.`)) : '';
  el.innerHTML = t('LBL_OTA_DESC') + extra;
}
function startOtaUploadUI() {
  let fileInp = document.getElementById('otaFileInput');
  if (!fileInp || !fileInp.files || fileInp.files.length === 0) {
    alert("Please choose a .bin firmware file first.");
    return;
  }
  let file = fileInp.files[0];
  if (!file.name.endsWith('.bin')) {
    alert("File must have a .bin extension.");
    return;
  }
  if (otaInfo.max > 0 && file.size > otaInfo.max) {
    alert(`This .bin (${(file.size / 1024).toFixed(0)} KB) does not fit in the OTA slot (${(otaInfo.max / 1024).toFixed(0)} KB). Flash it over USB.`);
    return;
  }
  let fn = file.name.toUpperCase(), chip = (otaInfo.chip || '').toUpperCase();
  let wrongChip = (chip.indexOf('C3') !== -1 && fn.indexOf('S3') !== -1) || (chip.indexOf('S3') !== -1 && fn.indexOf('C3') !== -1);
  if (wrongChip && !confirm(`This ESP32 is ${otaInfo.chip} and the file looks like it is for another chip. The right file is ${otaInfo.bin}. Continue anyway?`)) return;
  let confirmMsg = `Flashing firmware '${file.name}' (${(file.size / 1024).toFixed(0)} KB).\nThe ESP32 will reboot automatically upon completion.\nContinue?`;
  if (!confirm(confirmMsg)) return;

  let btn = document.getElementById('btnStartOta');
  let pContainer = document.getElementById('otaProgressContainer');
  let pBar = document.getElementById('otaProgressBar');
  let pTxt = document.getElementById('otaProgressText');
  let statusMsg = document.getElementById('otaStatusMsg');

  if (btn) { btn.disabled = true; btn.style.opacity = '0.5'; }
  if (pContainer) pContainer.style.display = 'block';
  if (statusMsg) {
    statusMsg.style.display = 'block';
    statusMsg.style.color = '#ffaa00';
    statusMsg.innerText = "Uploading firmware to ESP32...";
  }

  let formData = new FormData();
  formData.append('update', file);

  let xhr = new XMLHttpRequest();
  xhr.open('POST', '/update', true);

  xhr.upload.onprogress = function(e) {
    if (e.lengthComputable) {
      let pct = Math.round((e.loaded / e.total) * 100);
      if (pBar) pBar.style.width = pct + '%';
      if (pTxt) pTxt.innerText = pct + '%';
    }
  };

  xhr.onload = function() {
    let resp = (xhr.responseText || '').trim();
    if (xhr.status === 200 && (resp.includes('SUCCESS') || resp.includes('OK'))) {
      if (pBar) pBar.style.width = '100%';
      if (pTxt) pTxt.innerText = '100%';
      if (statusMsg) {
        statusMsg.style.color = '#00ff66';
        statusMsg.innerText = "✅ Firmware updated successfully! Rebooting ESP32 in 5s...";
      }
      setTimeout(() => {
        window.location.reload();
      }, 7000);
    } else {
      if (statusMsg) {
        statusMsg.style.color = '#ff4444';
        statusMsg.innerText = "❌ Update failed: " + resp;
      }
      if (btn) { btn.disabled = false; btn.style.opacity = '1'; }
    }
  };

  xhr.onerror = function() {
    let currentPct = pBar ? parseInt(pBar.style.width || '0') : 0;
    if (currentPct >= 99) {
      if (pBar) pBar.style.width = '100%';
      if (pTxt) pTxt.innerText = '100%';
      if (statusMsg) {
        statusMsg.style.color = '#00ff66';
        statusMsg.innerText = "✅ Firmware written successfully! ESP32 is rebooting (reconnecting in 7s)...";
      }
      setTimeout(() => { window.location.reload(); }, 7000);
      return;
    }
    if (statusMsg) {
      statusMsg.style.color = '#ff4444';
      statusMsg.innerText = "❌ Network connection error during update.";
    }
    if (btn) { btn.disabled = false; btn.style.opacity = '1'; }
  };

  xhr.send(formData);
}
async function toggleClockDisplaySetting(enabled) {
  let ip = getCurrentIP();
  let curSpk = allSpeakers.find(x => x.ip === ip);
  let spkName = curSpk ? curSpk.name : ip;
  let mode = enabled ? "ON" : "OFF";
  let noticeClock = document.getElementById('clockStatusNotice');
  if (noticeClock) {
    noticeClock.innerHTML = `⏳ Updating clock on <b>${escHtml(spkName)}</b>...`;
    noticeClock.style.color = '#ffaa00';
  }
  if (ip) {
    try {
      let res = await fetch(`bose.php?action=set_clock_display&mode=${mode}&ip=${ip}&t=${Date.now()}`);
      if (res.ok) {
        if (noticeClock) {
          noticeClock.innerHTML = enabled
            ? (`🕒 Clock enabled on <b>${spkName}</b> in Standby.`)
            : (`🕒 Clock disabled on <b>${spkName}</b>.`);
          noticeClock.style.color = enabled ? '#ffea00' : '#888';
        }
      } else {
        if (noticeClock) {
          noticeClock.innerHTML = `⚠️ Could not update clock on <b>${escHtml(spkName)}</b> (verify OLED compatibility).`;
          noticeClock.style.color = '#ff4444';
        }
      }
    } catch(e) {
      if (noticeClock) {
        noticeClock.innerHTML = `⚠️ Connection error with <b>${escHtml(spkName)}</b>.`;
        noticeClock.style.color = '#ff4444';
      }
    }
  }
}

let currentAlarmEnabled = false;
let globalAlarmTime = "07:00";
let globalAlarmPreset = 1;
let globalAlarmVol = 25;
let globalAlarmMode = 3;

let currentSpeakerAlarmEnabled = false;

function updateAlarmUIState(enabled, timeStr = "07:00", mode = 3) {
  currentSpeakerAlarmEnabled = !!enabled;
  {
    const bDel = document.getElementById('btnAlarmDelete');
    const ipD = getCurrentIP();
    const cs = allSpeakers.find(x => x.ip === ipD);
    if (bDel) bDel.style.display = spkAlarmFor(ipD, cs ? cs.mac : '') ? 'block' : 'none';
  }
  const badge = document.getElementById('alarmStatusBadge');
  const btnConfirm = document.getElementById('btnAlarmConfirm');
  const btnOff = document.getElementById('btnAlarmOff');
  const notice = document.getElementById('alarmInfoNotice');

  const currentIp = getCurrentIP();
  let curSpk = allSpeakers.find(x => x.ip === currentIp);
  let spkName = curSpk ? curSpk.name : (currentIp || ("Selected speaker"));

  let lblSpk = document.getElementById('alarmCurrentSpeakerLabel');
  if (lblSpk) lblSpk.innerText = spkName;

  if (badge) {
    if (currentSpeakerAlarmEnabled) {
      badge.innerText = t('ALARM_ACTIVE');
      badge.style.background = "#2a2200";
      badge.style.color = "#ffea00";
      badge.style.borderColor = "#ffea00";
      badge.style.boxShadow = "0 0 8px rgba(255,234,0,0.3)";
    } else {
      badge.innerText = t('ALARM_OFF');
      badge.style.background = "#141414";
      badge.style.color = "#666";
      badge.style.borderColor = "#333";
      badge.style.boxShadow = "none";
    }
  }

  if (notice) {
    if (currentSpeakerAlarmEnabled) {
      let modeText = (mode == 1) ? t('MODE_ONCE') : (mode == 2) ? t('MODE_WEEKDAYS') : t('MODE_DAILY');
      notice.style.display = "block";
      notice.style.color = "#ffea00";
      notice.innerHTML = `⏰ Alarm scheduled on: <b>${spkName}</b> at <b>${timeStr}</b> (${modeText})`;
    } else {
      notice.style.display = "block";
      notice.style.color = "#888";
      notice.innerHTML = `ℹ️ <b>${spkName}</b> has no active alarm.`;
    }
  }

  if (btnConfirm) {
    btnConfirm.innerText = t('ALARM_BTN_SAVE');
  }

  if (btnOff) {
    btnOff.innerText = t('ALARM_BTN_OFF');
    btnOff.style.display = currentSpeakerAlarmEnabled ? "block" : "none";
  }

  updateNowPlayingAlarmBadge();
}

async function loadSpeakerAlarmUI(targetIp) {
  if (!targetIp) return;
  try {
    let res = await fetch(`get_config?speaker=${encodeURIComponent(targetIp)}&t=${Date.now()}`);
    let data = await res.json();
    let isEn = !!data.alarm_enabled;
    let tVal = data.alarm_time || "07:00";
    let pVal = data.alarm_preset || 1;
    let vVal = data.alarm_volume || 25;
    let mVal = data.alarm_mode || 3;

    let tInp = document.getElementById('cfg_alarm_time');
    if (tInp) tInp.value = tVal;
    let pSel = document.getElementById('cfg_alarm_preset');
    if (pSel) pSel.value = pVal;
    let vSel = document.getElementById('cfg_alarm_vol');
    if (vSel) vSel.value = vVal;
    let mSel = document.getElementById('cfg_alarm_mode');
    if (mSel) mSel.value = mVal;
    let aoSel = document.getElementById('cfg_alarm_autooff');
    if (aoSel) aoSel.value = String((data.alarm_auto_off === undefined || data.alarm_auto_off === null) ? 30 : data.alarm_auto_off);

    alarmUiIp = targetIp;
    if (data.spk_alarms && typeof data.spk_alarms === 'object') spkAlarmsMap = data.spk_alarms;
    updateAlarmUIState(isEn, tVal, mVal);
  } catch(e) {
    console.error("Error loading alarm:", e);
  }
}

async function saveAlarmSettingsUI(forcedEnable = null) {
  let targetIp = getCurrentIP() || "";
  if (!targetIp) {
    alert(t('ALERT_SELECT_SPEAKER'));
    return;
  }
  let en = (forcedEnable !== null) ? (forcedEnable ? 1 : 0) : 1;
  let timeStr = document.getElementById('cfg_alarm_time')?.value || "07:00";
  let preset = document.getElementById('cfg_alarm_preset')?.value || 1;
  let vol = document.getElementById('cfg_alarm_vol')?.value || 25;
  let mode = document.getElementById('cfg_alarm_mode')?.value || 3;
  let aoVal = document.getElementById('cfg_alarm_autooff')?.value;
  let autoOff = (aoVal === undefined || aoVal === null || aoVal === '') ? 30 : parseInt(aoVal, 10);
  let autoOffText = (autoOff > 0) ? (autoOff + " min") : t('AUTOOFF_NEVER_SHORT');

  let curSpk = allSpeakers.find(x => x.ip === targetIp);
  let spkMac = curSpk ? (curSpk.mac || "") : "";

  try {
    let res = await fetch(`save_alarm?enabled=${en}&time=${encodeURIComponent(timeStr)}&preset=${preset}&volume=${vol}&speaker=${encodeURIComponent(targetIp)}&mode=${mode}&mac=${encodeURIComponent(spkMac)}&auto_off=${autoOff}&t=${Date.now()}`);
    if (res.ok) {
      alarmUiIp = targetIp; alarmBadgeState = { ip: targetIp, on: (en === 1), t: Date.now() };
      spkAlarmRemember(targetIp, spkMac, en === 1, timeStr, preset, vol, mode);
      { const rr = (networkRadar || []).find(x => x.ip === targetIp); if (rr) rr.isAlarm = (en === 1); }
      updateAlarmUIState(en === 1, timeStr, mode);
      if (curSpk) curSpk.isAlarm = (en === 1);
      updateDropdownNames();
      updateNowPlayingAlarmBadge();
      let modeText = (mode == 1) ? t('MODE_ONCE') : (mode == 2) ? t('MODE_WEEKDAYS') : t('MODE_DAILY');
      let spkName = curSpk ? curSpk.name : targetIp;
        alert("✅ Alarm in ESP32 memory:\n\nSpeaker: " + (spkName || "Selected speaker") + "\nStatus: " + (en ? "⏰ ACTIVE at " + timeStr : "✖ TURNED OFF") + "\nRecurrence: " + modeText + "\nPreset: " + preset + " | Safe Volume: " + vol + "%\n" + t('AUTOOFF_LABEL') + ": " + autoOffText);
    } else {
      alert("⚠️ Error communicating with ESP32.");
    }
  } catch(e) {
    alert("⚠️ Connection error saving alarm.");
  }
}

async function deleteAlarmUI() {
  const ip = getCurrentIP() || "";
  if (!ip) return;
  const cs = allSpeakers.find(x => x.ip === ip);
  const mac = cs ? (cs.mac || "") : "";
  const nm = cs ? cs.name : ip;
  if (!confirm(("Delete the alarm of " + nm + "?"))) return;
  try {
    const res = await fetch(`save_alarm?delete=1&speaker=${encodeURIComponent(ip)}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`);
    if (!res.ok) throw new Error('http');
    const m = mac.replace(/:/g, '').toUpperCase();
    for (const k in spkAlarmsMap) {
      const a = spkAlarmsMap[k];
      if (k === ip || (m && (String(a && a.mac || '').replace(/:/g, '').toUpperCase() === m || k === 'MAC_' + m))) delete spkAlarmsMap[k];
    }
    { const rr = (networkRadar || []).find(x => x.ip === ip); if (rr) rr.isAlarm = false; }
    if (cs) cs.isAlarm = false;
    alarmBadgeState = { ip: ip, on: false, t: Date.now() };
    const tInp = document.getElementById('cfg_alarm_time'); if (tInp) tInp.value = "07:00";
    const pSel = document.getElementById('cfg_alarm_preset'); if (pSel) pSel.value = 1;
    const vSel = document.getElementById('cfg_alarm_vol'); if (vSel) vSel.value = 25;
    const mSel = document.getElementById('cfg_alarm_mode'); if (mSel) mSel.value = 3;
    updateAlarmUIState(false, "07:00", 3);
    updateDropdownNames();
    updateNowPlayingAlarmBadge();
  } catch (e) {
    alert("⚠️ Could not delete the alarm.");
  }
}

function tzSelectValue(tz) {
  const sel = document.getElementById('cfg_timezone');
  if (!sel) return;
  let found = false;
  for (const o of sel.options) if (o.value === tz) { found = true; break; }
  if (!found) {
    const o = document.createElement('option');
    o.value = tz; o.textContent = 'Custom: ' + tz;
    sel.insertBefore(o, sel.lastElementChild);
  }
  sel.value = tz;
}

async function saveTimeZone(v) {
  if (v === 'custom') {
    const tz = prompt("POSIX time zone string (examples: CST6, EST5EDT,M3.2.0,M11.1.0, CET-1CEST,M3.5.0,M10.5.0/3):", "UTC0");
    if (!tz) return;
    v = tz.trim();
    tzSelectValue(v);
  }
  try {
    await fetch(`bose.php?action=set_timezone&tz=${encodeURIComponent(v)}&t=${Date.now()}`);
    alert("🌍 Time zone saved: " + v);
  } catch (e) { alert("Could not save the time zone."); }
}

function startSpotify1ClickLogin() {
  window.open('/spotify_login?mode=quick', '_blank');
}

function checkSpotifyBridgeCallback() { }

function copyRedirectUri() {
  const el = document.getElementById('cfg_redirect_uri');
  if (!el || !el.value) return;
  const done = () => alert("Redirect URI copied:\n" + el.value);
  if (navigator.clipboard && window.isSecureContext) navigator.clipboard.writeText(el.value).then(done).catch(() => { el.select(); document.execCommand('copy'); done(); });
  else { el.removeAttribute('readonly'); el.select(); document.execCommand('copy'); el.setAttribute('readonly', ''); done(); }
}

async function unlinkSpotifyAccount() {
  const msg = "⚠️ UNLINK SPOTIFY ACCOUNT:\n\nAre you sure? This will remove all Spotify access tokens from ESP32 memory.";
  if (!confirm(msg)) return;

  try {
    const res = await fetch(`bose.php?action=unlink_spotify&t=${Date.now()}`);
    if (res.ok) {
      localStorage.removeItem('st_vault_synced');
      let cInput = document.getElementById('cfg_client');
      let sInput = document.getElementById('cfg_secret');
      if (cInput) { cInput.value = ''; cInput.disabled = false; }
      if (sInput) { sInput.value = ''; sInput.disabled = false; }
      let box1Click = document.getElementById('box_mode_1click');
      let boxDev = document.getElementById('box_mode_dev');
      let lock1ClickMsg = document.getElementById('lock_1click_msg');
      let lockDevMsg = document.getElementById('lock_dev_msg');
      let btn1Click = document.getElementById('btnSpotOneClick');
      if (box1Click) { box1Click.style.opacity = '1'; box1Click.style.pointerEvents = 'auto'; }
      if (boxDev) { boxDev.style.opacity = '1'; boxDev.style.pointerEvents = 'auto'; }
      if (lock1ClickMsg) lock1ClickMsg.style.display = 'none';
      if (lockDevMsg) lockDevMsg.style.display = 'none';
      if (btn1Click) {
        btn1Click.style.background = '#1db954';
        btn1Click.style.color = '#000';
        let lbl1 = document.getElementById('lbl_btn_1click');
        if (lbl1) lbl1.innerText = t('LBL_BTN_1CLICK');
      }
      let gwLbl = document.getElementById('lbl_gateway_status');
      if (gwLbl) { gwLbl.innerText = t('VAULT_PENDING'); gwLbl.style.color = '#888'; }
      let p1 = document.getElementById('spotStep1'), p2 = document.getElementById('spotStep2'), p3 = document.getElementById('spotStep3'), p4 = document.getElementById('spotStep4'), btnSpot = document.getElementById('btnSpotLink');
      if (p1) p1.style.color = '#ffaa00';
      if (p2) p2.style.color = '#ffaa00';
      if (p3) { p3.innerText = t('SPOT_STEP3'); p3.style.color = '#00ffcc'; }
      if (p4) { p4.innerText = t('SPOT_STEP4'); p4.style.color = '#ff3344'; }
      if (btnSpot) {
        btnSpot.style.pointerEvents = 'none';
        btnSpot.style.opacity = '0.5';
        btnSpot.style.borderColor = '#555';
        btnSpot.style.color = '#555';
        btnSpot.innerText = t('BTN_LINK_SPOTIFY');
      }
      let lblU = document.getElementById('lbl_sniff');
      if (lblU) { lblU.innerText = t('NONE_PLAY_SNIFF'); lblU.style.color = "#ff4444"; }
      let lblSt = document.getElementById('lbl_spot_status');
      if (lblSt) { lblSt.innerText = "⚠️ PENDING"; lblSt.style.color = "#ff4444"; }
      let btnU = document.getElementById('btnSpotUnlink');
      if (btnU) btnU.style.display = "none";

      alert("✅ Account unlinked successfully. Memory cleared and options restored.");
      pollAll(true);
    } else {
      alert("Error unlinking account.");
    }
  } catch(e) {
    alert("Connection error unlinking account.");
  }
}

function registerGateway() {
let client = document.getElementById('cfg_client').value.trim();
let secret = document.getElementById('cfg_secret').value.trim();
if (!client) {
alert("Please enter the Client ID of your Spotify app (step 1). The Client Secret is optional.");
return;
}
let st = document.getElementById('lbl_gateway_status');
if (st) {
st.innerHTML = "⏳ Saving in the ESP32...";
st.style.color = "#ffaa00";
}
fetch(`bose.php?action=save_spotify_dev&client=${encodeURIComponent(client)}&secret=${encodeURIComponent(secret)}&t=${Date.now()}`)
.then(r => r.text().then(txt => ({ status: (r.ok && txt === 'OK') ? 'ok' : 'error', message: txt })))
.then(d => {
if(d.status === 'ok') {
localStorage.setItem('st_vault_synced', '1');
fetch(`bose.php?action=set_vault_synced&t=${Date.now()}`).catch(e => {});
if (st) {
st.innerHTML = "✅ SAVED IN THE ESP32";
st.style.color = "#00ffcc";
}
let p3 = document.getElementById('spotStep3');
if (p3) {
p3.innerText = t('SPOT_STEP3') + " ✅";
p3.style.color = '#00ff66';
}
let p4 = document.getElementById('spotStep4');
if (p4) p4.style.color = '#1db954';
let btn4 = document.getElementById('btnSpotLink');
if (btn4) {
btn4.style.pointerEvents = "auto";
btn4.style.opacity = "1";
btn4.style.borderColor = "#1db954";
btn4.style.color = "#1db954";
}
alert("Great! Credentials saved in the ESP32 only (they are not sent to any server).\nYou can now click on STEP 4 to link Spotify.");
} else {
if (st) {
st.innerHTML = "❌ " + escHtml(d.message);
st.style.color = "#ff4444";
}
alert("Could not save the credentials (check the Client ID and, if used, the Secret): " + d.message);
}
})
.catch(err => {
if (st) {
st.innerHTML = "❌ Error saving in the ESP32";
st.style.color = "#ff4444";
}
alert("Could not reach the ESP32. Check that you are on the same Wi-Fi network.");
});
}

function saveConfigLive() {
let ssid = document.getElementById('cfg_ssid').value.trim();
let pass = document.getElementById('cfg_pass').value.trim();
let client = document.getElementById('cfg_client').value.trim();
let secret = document.getElementById('cfg_secret').value.trim();
let mdns = document.getElementById('cfg_mdns') ? document.getElementById('cfg_mdns').value.trim() : "";
let url = `bose.php?action=save_config&ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}&client=${encodeURIComponent(client)}&secret=${encodeURIComponent(secret)}`;
if (mdns) url += `&mdns=${encodeURIComponent(mdns)}`;
url += `&t=${Date.now()}`;
fetch(url)
.then(r => r.text())
.then(t => {
if(t === "OK") {
alert("Settings saved in ESP32 Flash memory!\nIf you changed Wi-Fi credentials, physically reboot the device.");
if (mdns) updateMdnsDisplay(mdns);
document.getElementById('cfg_ssid').value = '';
document.getElementById('cfg_pass').value = '';
openSettings();
} else {
alert(("Error saving: ") + t);
}
});
}
const VOL_TOUCH_ARM_MS = 280;
let volTouch = { el: null, startVal: null, armed: false, timer: null };
function volTouchStart(el) {
  if (!el) return;
  if (volTouch.timer) clearTimeout(volTouch.timer);
  volTouch = { el: el, startVal: el.value, armed: false, timer: null };
  el.classList.remove('vol-armed');
  volTouch.timer = setTimeout(() => {
    if (volTouch.el !== el) return;
    volTouch.armed = true;
    el.classList.add('vol-armed');
    try { if (navigator.vibrate) navigator.vibrate(15); } catch (e) {}
  }, VOL_TOUCH_ARM_MS);
}
function volTouchRevert(el) {
  if (!el || volTouch.el !== el || volTouch.startVal === null) return;
  el.value = volTouch.startVal;
  paintVolumeSlider(el);
  if (el.id === 'vol-grp') {
    document.querySelectorAll("input[id^='vol-']").forEach(s => { s.value = volTouch.startVal; paintVolumeSlider(s); });
  }
}
function volTouchAllowsInput(el) {
  if (!el || volTouch.el !== el) return true;
  if (volTouch.armed) return true;
  volTouchRevert(el);
  return false;
}
function volTouchAllowsCommit(el) {
  if (!el || volTouch.el !== el) return true;
  if (volTouch.armed) return true;
  volTouchRevert(el);
  return false;
}
function volTouchEnd(el) {
  if (!el || volTouch.el !== el) return;
  if (volTouch.timer) clearTimeout(volTouch.timer);
  if (!volTouch.armed) volTouchRevert(el);
  el.classList.remove('vol-armed');
  setTimeout(() => { if (volTouch.el === el) volTouch = { el: null, startVal: null, armed: false, timer: null }; }, 400);
}
function handleVolInput(id, val, isGroup, tIP = null, mac = '') {
lastVolTouchTime = Date.now();
const el = document.getElementById(id);
if (!volTouchAllowsInput(el)) return;
if (el) paintVolumeSlider(el);
if (isGroup) {
document.querySelectorAll("input[id^='vol-']").forEach(s => {
s.value = val;
paintVolumeSlider(s);
});
}
if (volDebounceTimers[id]) clearTimeout(volDebounceTimers[id]);
volDebounceTimers[id] = setTimeout(() => {
if (isGroup) {
setGroupVol(val);
} else if (tIP) {
sendBoseCommand('volume', val, tIP, mac);
}
}, 120);
}
function stepVol(id, delta, tIP = null, mac = '') {
lastVolTouchTime = Date.now();
const el = document.getElementById(id);
if (!el) return;
let current = parseInt(el.value) || 0;
let next = Math.max(0, Math.min(100, current + delta));
el.value = next;
paintVolumeSlider(el);
if (id === 'vol-grp') {
document.querySelectorAll("input[id^='vol-']").forEach(s => {
s.value = next;
paintVolumeSlider(s);
});
setGroupVol(next);
} else if (tIP) {
sendBoseCommand('volume', next, tIP, mac);
}
}
function getCurrentMac() {
const select = document.getElementById('speakerSelect');
if (!select.value) return "";
const spk = allSpeakers.find(s => s.ip === select.value);
return spk ? spk.mac : "";
}
function getCurrentIP() {
return document.getElementById('speakerSelect').value || "";
}
function isCurrentSpeakerForeign() {
  const ip = getCurrentIP();
  if (!ip || !Array.isArray(networkRadar)) return false;
  const r = networkRadar.find(x => x.ip === ip);
  return !!(r && r.foreign);
}
async function getTargetDeviceId(allowWake = true) {
const mac = getCurrentMac();
const ip  = getCurrentIP();
if (!ip) return "";
if (mac && macToSpotifyId[mac]) {
return macToSpotifyId[mac];
}
try {
let res = await fetch('spotify_api.php?get_devices=1');
let data = await res.json();
const select = document.getElementById('speakerSelect');
let boseName = select.options[select.selectedIndex].text
.replace('📡 ', '').replace(' (MASTER)', '').trim().toLowerCase();
let dev = findDeviceInArray(data.devices, boseName);
if (!dev && allowWake) {
console.log("[SPT] Speaker inactive in Spotify. Sending a wake pulse...");
await fetch(`bose.php?action=wake_spotify&ip=${ip}&t=${Date.now()}`);
await new Promise(r => setTimeout(r, 2000));
res = await fetch('spotify_api.php?get_devices=1');
data = await res.json();
dev = findDeviceInArray(data.devices, boseName);
}
if (dev) {
if (mac) { macToSpotifyId[mac] = dev.id; }
return dev.id;
}
} catch(e) { console.error("[SPT] Error:", e); }
return "";
}
function findDeviceInArray(devices, boseName) {
if (!devices) return null;
let dev = devices.find(d => d.name.toLowerCase() === boseName);
if (!dev) dev = devices.find(d => d.name.toLowerCase().includes(boseName) || boseName.includes(d.name.toLowerCase()));
return dev;
}
function clearSpeakerCache(mac) {
if (mac && macToSpotifyId[mac]) {
delete macToSpotifyId[mac];
}
}
function updateToolSpeakerStatus() {
let ip = getCurrentIP();
let spk = allSpeakers.find(s => s.ip === ip);
let elName = document.getElementById('toolSpeakerName');
if (!elName) return;
if (!ip || !spk) {
elName.innerText = "No speaker selected";
return;
}
elName.innerText = `${spk.name} (${spk.ip})`;
}
async function renameSpeakerUI() {
let ip = getCurrentIP();
if (!ip) {
alert(t('ALERT_SELECT_SPEAKER'));
return;
}
let sel = document.getElementById('speakerSelect');
let curName = (sel && sel.selectedIndex >= 0) ? sel.options[sel.selectedIndex]?.text.replace(/^[✅⚠️]\s*/, '') : "Bose Speaker";
let promptMsg = `Enter new name for speaker (${ip}):`;
let newName = prompt(promptMsg, curName);
if (!newName) return;
newName = newName.trim();
if (!newName) return;
try {
let res = await fetch(`bose.php?action=set_name&ip=${ip}&name=${encodeURIComponent(newName)}&t=${Date.now()}`);
let txt = await res.text();
if (txt === "OK") {
alert(`✅ Name successfully updated to '${newName}' on speaker.`);
let spk = allSpeakers.find(s => s.ip === ip);
if (spk) spk.name = newName;
updateToolSpeakerStatus();
pollAll(true);
} else {
alert(("❌ Error updating name: ") + txt);
}
} catch(e) {
alert(`Error: ${e}`);
}
}
function rebootSpeakerUI() {
let ip = getCurrentIP();
if(!ip) { alert(t('ALERT_SELECT_SPEAKER')); return; }
let confirmMsg = "Reboot selected Bose speaker?";
if(confirm(confirmMsg)) {
fetch(`bose.php?action=reboot_speaker&ip=${ip}&t=${Date.now()}`)
.then(res => res.text())
.then(text => alert(text === "OK" ? ("🔄 Reboot command sent.") : "❌ Error: " + text))
.catch(e => alert(("Error: ") + e));
}
}
var opIsBose = false;
function cloudCat(v){
if (v === 'q') return 'q';
if (!v || typeof v !== 'object' || v.st === -1) return 'off';
if (v.st === 0) return 'bose';
if (v.mg === 'x' || v.mg === 'o') return 'old';
if (v.mg === 't' || v.mg === 'n') return v.spt ? 'mini' : 'classic';
if (v.mg === 'i') return 'classic';
if (v.st === 1) return 'old';
return 'classic';
}
function cloudStColor(v){ var c = cloudCat(v); return c==='mini'?'#ffcc00':(c==='classic'?'#00aaff':(c==='old'?'#ff8800':(c==='bose'?'#888':'#444'))); }
function cloudStText(v){
var en = (currentLang==='en'), c = cloudCat(v);
if (c==='mini') return 'Native mode ready (own Spotify)';
if (c==='classic') return (v && v.mg === 'i')
  ? ('Connected to STPro (plain IP)')
  : ('Connected to STPro (no own Spotify)');
if (c==='old') return 'Points to an old STPro IP';
if (c==='bose') return 'Bose cloud (factory)';
if (c==='q') return 'Checking...';
return 'No response';
}
var cloudSvcState = {};
var cloudSvcBusy = false;
function cloudSvcSpeakers(){
var seen = {}, out = [];
(Array.isArray(allSpeakers) ? allSpeakers : []).forEach(function(s){
if (s && s.ip && !seen[s.ip]) { seen[s.ip] = true; out.push(s); }
});
return out;
}
function cloudBtn(col, label, js){
return '<button type="button" class="btn-sleep" style="border-color:' + col + '; color:' + col + '; padding:4px 6px; font-size:9px; margin:0; width:auto; flex:0 0 auto; white-space:nowrap;" onclick="' + js + '">' + label + '</button>';
}
function cloudSvcRender(){
var box = document.getElementById('cloudSvcList'); if (!box) return;
var en = (currentLang === 'en');
var list = cloudSvcSpeakers();
if (list.length === 0) { box.innerHTML = '<span style="color:#888;">' + ('(No speakers detected)') + '</span>'; return; }
var html = '';
list.forEach(function(s){
var v = cloudSvcState[s.ip], known = (v !== undefined), c = known ? cloudCat(v) : '';
var col = known ? cloudStColor(v) : '#333', txt = known ? cloudStText(v) : '--';
var ipEsc = escHtml(s.ip), q = '\'' + ipEsc + '\'';
var lock = (v && typeof v === 'object' && v.acct === 'o') ? ' <span style="color:#00ffcc;" title="' + ('Keeps its original account') + '">🔒 ' + ('original account') + '</span>' : '';
var held = !!(v && typeof v === 'object' && v.fh);
var btns = '';
if (held) lock += ' <span style="color:#ffaa33;">🏭 ' + ('left at factory by you') + '</span>';
html += '<div style="display:flex; align-items:center; gap:6px; padding:5px 0; border-bottom:1px solid #2b2400;">'
 + '<span title="' + escHtml(txt) + '" style="width:12px; height:12px; border-radius:50%; background:' + col + '; flex:0 0 auto; border:1px solid #222;"></span>'
 + '<div style="flex:1 1 0; min-width:0; overflow:hidden;"><b style="color:#fff;">' + escHtml(s.name || s.ip) + '</b> <span style="color:#888;">(' + ipEsc + ')</span>'
 + '<br><span style="color:' + (known && c !== 'off' && c !== 'q' ? col : '#888') + ';">' + escHtml(txt) + '</span>' + lock + '</div>'
 + btns + '</div>';
});
box.innerHTML = html;
cloudSvcToggleRender(list);
var fn = document.getElementById('cloudSvcFactoryNote');
if (fn) fn.innerHTML = '⚠️ The STPro points the speakers to itself automatically (a function Bose authorized in its API). A speaker left at <b>factory</b> does NOT fully work with the STPro: its Spotify/radio presets and the alarm clock will not play (no token, no cloud). Spotify Connect from the phone, Bluetooth and AUX still work.';
var nOld =list.filter(function(s){ return cloudCat(cloudSvcState[s.ip]) === 'old'; }).length;
var fix = document.getElementById('btnCloudSvcFixAll');
if (fix) {
fix.style.display = 'none';
fix.innerText = ('🔁 RE-POINT THE ORANGE ONES (' + nOld + ')');
}
cloudIpWarnRender();
}
async function cloudSvcRepointCall(ip){
var r = await fetch('bose.php?action=inject_cloud&ip=' + encodeURIComponent(ip) + '&t=' + Date.now());
return (await r.text()) === 'OK';
}
async function cloudSvcRepoint(ip){
var en = (currentLang === 'en'), nm = cloudSvcName(ip);
if (!confirm(('Re-point "' + nm + '" to this STPro? It reboots (~90s). Its account is not changed.'))) return;
var ok = false; try { ok = await cloudSvcRepointCall(ip); } catch(e) {}
alert(ok ? ('Done; refresh in ~2 min.') : 'Error');
if (ok) setTimeout(function(){ cloudSvcCheckOne(ip); }, 120000);
}
async function cloudSvcPrepare(ip){
var en = (currentLang === 'en'), nm = cloudSvcName(ip), v = cloudSvcState[ip];
if (!confirm(t('N7_MB_PREPARE_CONFIRM').replace('{spk}', nm))) return;
if (v && typeof v === 'object' && v.acct === 'o' &&
    !confirm(('🔒 "' + nm + '" still has its ORIGINAL account. Preparing it REPLACES that account forever. Are you completely sure?'))) return;
try {
var r = await fetch('bose.php?action=mini_bose_prepare&ip=' + encodeURIComponent(ip) + '&t=' + Date.now());
alert(r.ok ? t('N7_MB_PREPARE_OK').replace('{spk}', nm) : (t('N7_MB_PREPARE_ERR') + await r.text()));
if (r.ok) setTimeout(function(){ cloudSvcCheckOne(ip); }, 120000);
} catch(e) { alert(t('N7_MB_PREPARE_ERR') + e); }
}
var cloudIpInfo = null;
function cloudIpWarnRender(){
var w = document.getElementById('cloudSvcIpWarn'); if (!w) return;
if (!cloudIpInfo || !cloudIpInfo.saved || cloudIpInfo.saved === cloudIpInfo.cur) { w.style.display = 'none'; return; }
var en = (currentLang === 'en');
var auto = !!(document.getElementById('chkN7_auto_repoint') || {}).checked;
w.innerText = ('⚠️ This ESP32 changed IP: ' + cloudIpInfo.saved + ' → ' + cloudIpInfo.cur + '. ' + (auto ? 'Speakers are being re-pointed automatically, one at a time when idle.' : 'Connected speakers still point to the old IP. Use "Re-point the orange ones".') + ' Tip: reserve the ESP32 IP in your router (DHCP reservation).');
w.style.display = 'block';
}
async function cloudIpCheck(){
try {
var r = await fetch('bose.php?action=cloud_ipcheck&t=' + Date.now());
var p = (await r.text()).split('|');
if (p.length !== 2) return;
cloudIpInfo = { saved: p[0].trim(), cur: p[1].trim() };
cloudIpWarnRender();
if (cloudIpInfo.saved && cloudIpInfo.saved !== cloudIpInfo.cur) {
var k = 'cloudIpWarned_' + cloudIpInfo.cur, shown = false;
try { shown = sessionStorage.getItem(k) === '1'; sessionStorage.setItem(k, '1'); } catch(e) {}
var autoOn = !!(document.getElementById('chkN7_auto_repoint') || {}).checked;
if (!shown) alert(('⚠️ The ESP32 IP changed (' + cloudIpInfo.saved + ' → ' + cloudIpInfo.cur + '). ' + (autoOn ? 'Speakers are re-pointed automatically (one at a time, when idle). Status: ⚙️ > Mode & speakers.' : 'Speakers connected to the STPro must be re-pointed: ⚙️ > Mode & speakers.')));
}
} catch(e) {}
}
setTimeout(cloudIpCheck, 5000);
async function cloudSvcFixAll(){
if (cloudSvcBusy) return;
var en = (currentLang === 'en');
var list = cloudSvcSpeakers().filter(function(s){ return cloudCat(cloudSvcState[s.ip]) === 'old'; });
if (list.length === 0) return;
var names = list.map(function(s){ return s.name || s.ip; }).join(', ');
if (!confirm(('Reconnect to the STPro cloud: ' + names + '? Each one reboots (~90s).'))) return;
cloudSvcBusy = true;
var fix = document.getElementById('btnCloudSvcFixAll'); if (fix) fix.style.display = 'none';
var ok = [], bad = [];
for (var i = 0; i < list.length; i++) {
var ip = list[i].ip;
cloudSvcState[ip] = 'q'; cloudSvcRender();
try {
var good = await cloudSvcRepointCall(ip);
if (good) { ok.push(ip); cloudSvcState[ip] = 'q'; } else { bad.push(list[i].name || ip); cloudSvcState[ip] = -1; }
} catch(e) { bad.push(list[i].name || ip); cloudSvcState[ip] = -1; }
cloudSvcRender();
}
cloudSvcBusy = false;
cloudSvcRender();
if (ok.length > 0) setTimeout(async function(){ for (var j = 0; j < ok.length; j++) await cloudSvcCheckOne(ok[j]); cloudIpCheck(); }, 95000);
alert(('Reconnected: ' + ok.length + (bad.length ? (' | Failed: ' + bad.join(', ')) : '') + '. They turn green in ~1-2 min.'));
}
async function cloudSvcCheckOne(ip){
cloudSvcState[ip] = 'q'; cloudSvcRender();
try {
var r = await fetch('bose.php?action=cloud_status&ip=' + encodeURIComponent(ip) + '&t=' + Date.now());
var p = (await r.text()).split('|'), v = parseInt(p[0], 10);
cloudSvcState[ip] = (isNaN(v) || v === -1) ? -1 : { st: v, acct: p[1] || '-', spt: p[2] === '1', mg: p[3] || 'i', fh: p[4] === '1' };
} catch(e) { cloudSvcState[ip] = -1; }
cloudSvcRender();
}
async function cloudSvcRefresh(){
if (cloudSvcBusy) return;
cloudSvcBusy = true;
var btn = document.getElementById('btnCloudSvcRefresh');
if (btn) btn.innerText = '⏳ CHECKING...';
try {
cloudIpCheck();
var list = cloudSvcSpeakers();
cloudSvcRender();
for (var i = 0; i < list.length; i++) {
var sec = document.getElementById('sec_n7flags');
if (!sec || sec.style.display !== 'block') break;
await cloudSvcCheckOne(list[i].ip);
}
} finally {
cloudSvcBusy = false;
if (btn) btn.innerText = t('BTN_CLOUDSVC_REFRESH');
cloudSvcRender();
}
}
var rsData = null;
async function rsLoad(){
try { var r = await fetch('bose.php?action=resume_state&t=' + Date.now()); rsData = await r.json(); } catch(e) { return; }
rsRender();
}
function rsRender(){
var en = (currentLang === 'en'); if (!rsData) return;
var list = (rsData.spk || []).filter(function(s){ return s.house && !s.slave; });
var gv = !!rsData.revive;
var nv = list.filter(function(s){ return s.sv > 0; });
var sv = (nv.length > 0 && !gv);
var sug = sv;
var adv = document.getElementById('aidsAdvanced'); if (adv && sug) adv.open = true;
var hdr = document.getElementById('lbl_sec_tools_hdr'); if (hdr) hdr.classList.toggle('rs-blink', sug);
var gear = document.getElementById('btnGear'); if (gear) gear.classList.toggle('rs-blink', sug);
var st = function(id, es, enTxt, html){ var el = document.getElementById(id); if (!el) return; if (html) el.innerHTML = enTxt; else el.innerText = enTxt; };
st('lbl_zombie_box_title', '🧟 MODO ZOMBI' + (sug ? ' 💡' : ''), '🧟 ZOMBIE MODE' + (sug ? ' 💡' : ''));
st('lbl_rs_revive', '🛟 Revivir preset mudo (zombi):' + (sv ? ' 💡' : ''), '🛟 Revive silent preset (zombie):' + (sv ? ' 💡' : ''));
if (en) {
st('lbl_rs_revive_desc', '', 'If you press a Spotify preset and it is still silent after <b>~14 s</b> (typical after a power cut or router reboot), the STPro gives the session back and plays it. Turn it on if a preset stays silent.', true);
}
st('lbl_rs_revive_active', 'Activo', 'Active');
var l5 = document.getElementById('lbl_rs_revive'); if (l5) l5.classList.toggle('rs-blink', sv);
var c5 = document.getElementById('chkRsRevive'); if (c5) c5.checked = gv;
var why = function(id, on, arr){
var el = document.getElementById(id); if (!el) return;
el.style.display = on ? 'block' : 'none'; if (!on) return;
el.innerHTML = '💡 ' + ('The STPro detected it was needed in: ')
 + arr.map(function(s){ return '<b>' + escHtml(s.name || s.ip) + '</b>' + (s.why ? ' (' + escHtml(s.why) + ')' : ''); }).join(', ')
 + ' · <a href="#" style="color:#888;" onclick="rsDismiss(\'\');return false;">' + ('dismiss') + '</a>';
};
why('rsWhyRevive', sv, nv);
}
async function rsSet(k, on){
try { await fetch('bose.php?action=set_resume_flag&k=' + k + '&val=' + (on ? 1 : 0) + '&t=' + Date.now()); } catch(e) {}
rsLoad();
}
async function rsDismiss(mac){
try { await fetch('bose.php?action=resume_dismiss' + (mac ? '&mac=' + encodeURIComponent(mac) : '') + '&t=' + Date.now()); } catch(e) {}
rsLoad();
}
setTimeout(rsLoad, 6000);
setInterval(rsLoad, 60000);
function cloudSvcName(ip){
var s = cloudSvcSpeakers().find(function(x){ return x.ip === ip; });
return (s && s.name) ? s.name : ip;
}
function cloudSvcConnect(ip){
var en = (currentLang === 'en'), nm = cloudSvcName(ip);
if (!confirm(('Connect "' + nm + '" to the STPro cloud? It reboots (~90s).'))) return;
cloudSvcState[ip] = 'q'; cloudSvcRender();
fetch('bose.php?action=inject_cloud&ip=' + encodeURIComponent(ip) + '&t=' + Date.now())
.then(function(r){ return r.text(); })
.then(function(txt){
if (txt === "OK") {
alert(('"' + nm + '" rebooting; it turns green in ~1-2 min.'));
setTimeout(function(){ cloudSvcCheckOne(ip); }, 95000);
} else { alert("Error: " + txt); cloudSvcState[ip] = -1; cloudSvcRender(); }
})
.catch(function(e){ alert("Error: " + e); });
}
async function spkSetupScan(){
var en = (currentLang === 'en'), box = document.getElementById('spkSetupList'), btn = document.getElementById('btnSpkSetupScan');
if (btn) btn.innerText = '⏳ SEARCHING...';
var list = [];
try { var r = await fetch('bose.php?action=setup_scan&t=' + Date.now()); list = await r.json(); } catch(e) {}
if (btn) btn.innerText = '🔍 SEARCH SPEAKERS IN SETUP MODE';
if (!box) return;
if (!list.length) { box.innerHTML = '<span style="color:#888;">' + ('None found. Factory-reset the speaker (ST10/20/30: hold 1 + Vol- 10 s) and wait until its Wi-Fi light blinks amber/white.') + '</span>'; return; }
var html = '';
list.forEach(function(n, i){
html += '<div style="display:flex; align-items:center; gap:4px; padding:4px 0; border-bottom:1px solid #123;">'
 + '<span style="flex:1; color:#fff;">📡 ' + escHtml(n.ssid) + ' <span style="color:#888;">(' + n.rssi + ' dBm)</span></span>'
 + '<input id="spkSetupName' + i + '" placeholder="' + ('Name') + '" style="width:90px; background:#000; border:1px solid #335; color:#0ff; font-size:10px; padding:3px;">'
 + cloudBtn('#00ff66', '▶ SET UP', 'spkSetupStart(' + i + ')') + '</div>';
});
box.innerHTML = html; box.dataset.list = JSON.stringify(list);
}
var spkSetupTimer = null, spkSetupFails = 0;
async function spkSetupStart(i){
var en = (currentLang === 'en'), box = document.getElementById('spkSetupList');
var list = []; try { list = JSON.parse(box.dataset.list || '[]'); } catch(e) {}
var n = list[i]; if (!n) return;
var nm = (document.getElementById('spkSetupName' + i) || {}).value || '';
if (!confirm(('Set up "' + n.ssid + '"' + (nm ? (' as "' + nm + '"') : '') + '?\n\nThe STPro will leave your Wi-Fi for ~2 min (this page will not respond), give the speaker your network, come back, name it, pair it and point it to the STPro.'))) return;
var lang = '3';
var r = null; try { r = await fetch('bose.php?action=setup_start&ap=' + encodeURIComponent(n.ssid) + '&name=' + encodeURIComponent(nm) + '&lang=' + lang + '&t=' + Date.now()); } catch(e) {}
var txt = r ? await r.text() : 'no answer';
if (txt !== 'OK') { alert('Error: ' + txt); return; }
spkSetupFails = 0;
spkSetupShow('⏳ The STPro is now on the speaker\'s network. Come back in ~2 min...');
clearInterval(spkSetupTimer); spkSetupTimer = setInterval(spkSetupPoll, 4000);
}
function spkSetupShow(t){ var s = document.getElementById('spkSetupStatus'); if (s) { s.style.display = 'block'; s.innerText = t; } }
async function spkSetupPoll(){
var en = (currentLang === 'en');
try {
  var ctl = new AbortController(); var to = setTimeout(function(){ ctl.abort(); }, 3500);
  var r = await fetch('bose.php?action=setup_status&t=' + Date.now(), { signal: ctl.signal }); clearTimeout(to);
  var d = await r.json(); spkSetupFails = 0;
  spkSetupShow((d.result === 1 ? '✅ ' : (d.result === -1 ? '' : '⏳ ')) + (d.step || ''));
  if (!d.running) { clearInterval(spkSetupTimer); spkSetupTimer = null; if (d.result === 1) setTimeout(cloudSvcRefresh, 120000); }
} catch(e) {
  spkSetupFails++;
  spkSetupShow(('⏳ STPro away on the speaker\'s network... ') + (spkSetupFails * 4) + ' s');
  if (spkSetupFails > 75) { clearInterval(spkSetupTimer); spkSetupTimer = null; }
}
}
function cloudSvcPendingIps(list){
return (list || cloudSvcSpeakers()).filter(function(s){
  var v = cloudSvcState[s.ip]; if (v === undefined) return false;
  var c = cloudCat(v); if (c === 'q' || c === 'off') return false;
  return !!(v && typeof v === 'object' && v.fh) || c === 'bose' || c === 'old';
}).map(function(s){ return s.ip; });
}
function cloudSvcReadyIps(list){
return (list || cloudSvcSpeakers()).filter(function(s){
  var v = cloudSvcState[s.ip]; if (v === undefined) return false;
  var c = cloudCat(v); return c === 'mini' || c === 'classic';
}).map(function(s){ return s.ip; });
}
var cloudSvcToggleBusy = false;
function cloudSvcToggleRender(list){
var b = document.getElementById('btnCloudSvcToggle'); if (!b) return;
var en = (currentLang === 'en'), pend = cloudSvcPendingIps(list), ready = cloudSvcReadyIps(list);
if (cloudSvcToggleBusy) return;
if (!pend.length && !ready.length) { b.style.display = 'none'; return; }
b.style.display = 'block';
if (pend.length) {
  b.dataset.mode = 'apply'; b.style.borderColor = '#00ff66'; b.style.color = '#00ff66';
  b.innerText = ('▶ APPLY STPro NOW (' + pend.length + ')');
} else {
  b.dataset.mode = 'factory'; b.style.borderColor = '#ff8800'; b.style.color = '#ff8800';
  b.innerText = '🏭 UNLINK FROM STPro (factory)';
}
}
async function cloudSvcToggleAll(){
var b = document.getElementById('btnCloudSvcToggle'); if (!b || cloudSvcToggleBusy) return;
var en = (currentLang === 'en'), apply = (b.dataset.mode === 'apply');
var ips = apply ? cloudSvcPendingIps() : cloudSvcReadyIps();
if (!ips.length) return;
var names = ips.map(cloudSvcName).join(', ');
var ok = apply
  ? confirm(('Apply STPro now to: ' + names + '?\n\nEach one reboots (~90 s). Accounts are not changed.'))
  : confirm(('Unlink ALL speakers from the STPro (back to Bose cloud, factory)?\n\n' + names + '\n\n⚠️ They will NOT fully work: Spotify/radio presets and the alarm clock will not play. Only Spotify Connect from the phone, Bluetooth and AUX.\n\nThe STPro will not point them again until you press APPLY STPro. Each one reboots (~90 s).'));
if (!ok) return;
cloudSvcToggleBusy = true;
var bad = [];
for (var i = 0; i < ips.length; i++) {
  b.innerText = ('⏳ Working ') + (i + 1) + '/' + ips.length + ': ' + cloudSvcName(ips[i]);
  var act = apply ? 'inject_cloud' : 'revert_nvram', txt = '';
  try { var r = await fetch('bose.php?action=' + act + '&ip=' + encodeURIComponent(ips[i]) + '&t=' + Date.now()); txt = await r.text(); } catch(e) { txt = String(e); }
  if (txt === 'OK') cloudSvcState[ips[i]] = 'q'; else bad.push(cloudSvcName(ips[i]) + ': ' + txt);
}
cloudSvcToggleBusy = false;
cloudSvcRender();
alert(bad.length ? ('Error: ' + bad.join(' · ')) : ('Done. They reboot; the status updates in ~2 min.'));
setTimeout(function(){ ips.forEach(function(ip){ cloudSvcCheckOne(ip); }); }, 100000);
}
function cloudSvcRevert(ip){
var en = (currentLang === 'en'), nm = cloudSvcName(ip);
if (!confirm(('Leave "' + nm + '" at FACTORY (Bose cloud)?\n\n⚠️ It will NOT fully work with the STPro: its Spotify/radio presets and the alarm clock will not play. Only Spotify Connect from the phone, Bluetooth and AUX.\n\nThe STPro will not point it again by itself until you press APPLY STPro. It reboots (~90 s).'))) return;
fetch('bose.php?action=revert_nvram&ip=' + encodeURIComponent(ip) + '&t=' + Date.now())
.then(function(r){ return r.text(); })
.then(function(txt){
if (txt === "OK") {
alert(('"' + nm + '" returning to Bose cloud. Rebooting.'));
setTimeout(function(){ cloudSvcCheckOne(ip); }, 95000);
} else { alert("Error: " + txt); }
})
.catch(function(e){ alert("Error: " + e); });
}
function factoryResetESP() {
if (!confirm("⚠️ Are you sure? This will delete all Wi-Fi credentials, Spotify accounts, and saved presets in ESP32 and is NOT reversible.")) {
return;
}
if (!confirm("🚨 ARE YOU REALLY SURE?\n\nEverything will be wiped and ESP32 will reboot into initial Setup mode (192.168.4.1).\n\nProceed with full wipe?")) {
return;
}
fetch(`bose.php?action=factory_reset_esp&t=${Date.now()}`, { method: 'POST' })
.then(() => {
alert("✅ Memory erased. ESP32 is rebooting into Access Point mode 'S_TOUCH_PRO_Setup'.");
window.location.reload();
}).catch(e => {
alert("Reset command sent. Rebooting ESP32...");
});
}
function toggleProgressBar() {
isProgressBarEnabled = !isProgressBarEnabled;
document.getElementById('timeContainer').style.display = isProgressBarEnabled ? 'flex' : 'none';
document.getElementById('btnToggleBar').innerText = isProgressBarEnabled ? "SHOW TIME BAR" : "HIDE TIME BAR";
document.getElementById('btnToggleBar').style.borderColor = isProgressBarEnabled ? "#0f0" : "#ff4444";
document.getElementById('btnToggleBar').style.color = isProgressBarEnabled ? "#0f0" : "#ff4444";
}
function clearNowPlaying() {
document.getElementById('npStation').style.display = 'none';
document.getElementById('npExtra').style.display = 'none';
document.getElementById('npArt').style.display = 'none';
document.getElementById('timeContainer').style.display = 'none';
document.getElementById('npArtist').style.color = "#ff8800";
isToggling = true;
clearTimeout(togglingWatchdogTimer);
togglingWatchdogTimer = setTimeout(() => { isToggling = false; }, 4000);
}
function openGuideModal() {
document.getElementById('guideModal').style.display = 'flex';
}
function openCreditsModal() {
document.getElementById('creditsModal').style.display = 'flex';
}
function openAddSpeakerModal() {
closeSettings();
document.getElementById('addSpeakerModal').style.display = 'flex';
}
async function finishAddSpeakerWizard() {
document.getElementById('addSpeakerModal').style.display = 'none';
closeSettings();
document.getElementById('npTrack').innerText = ">>> SCANNING RADAR... <<<";
document.getElementById('npArtist').innerText = "Searching for speaker newly connected to Wi-Fi...";
document.getElementById('npArtist').style.color = "#00aaff";
await pollAll(true);
let virgin = allSpeakers.find(s => !s.isLiberated);
if (virgin) {
let defaultName = virgin.name.replace(/^[✅⚠️]\s*/, '');
let promptMsg = `Speaker detected at ${virgin.ip}!\n\nWhat name would you like to assign to this speaker? (e.g. Dining Room, Living Room, Bedroom):`;
let newName = prompt(promptMsg, defaultName.includes("Bose") ? ("My Speaker") : defaultName);
if (newName && newName.trim().length > 0) {
newName = newName.trim();
} else {
newName = defaultName;
}
document.getElementById('npTrack').innerText = ">>> PAIRING NEW SPEAKER <<<";
document.getElementById('npArtist').innerText = `Configuring and enabling Spotify on '${newName}' (${virgin.ip})...`;
document.getElementById('npArtist').style.color = "#00ffcc";
try {
let res = await fetch(`bose.php?action=gabbo_rescue&ip=${virgin.ip}&mac=${virgin.mac || 'UNKNOWN'}&name=${encodeURIComponent(newName)}&t=${Date.now()}`);
let text = await res.text();
if (text === "OK") {
virgin.isLiberated = true;
virgin.name = newName;
fetch(`bose.php?action=prime_zeroconf&ip=${virgin.ip}&t=${Date.now()}`);
alert(`🎉 Speaker '${newName}' (${virgin.ip}) successfully paired!\n\nPresets automatically synced and ready to play.`);
document.getElementById('npTrack').innerText = "NEW SPEAKER READY";
document.getElementById('npArtist').innerText = `✅ '${newName}' active and ready in ST_Pro`;
document.getElementById('npArtist').style.color = "#00ff66";
pollAll(true);
} else {
alert(("Notice: ") + text);
pollAll(true);
}
} catch(e) {
alert(("Error pairing: ") + e);
pollAll(true);
}
} else {
alert("🔍 The scanner hasn't detected the new speaker yet.\n\nIf the speaker LED is still blinking white, wait 10–15 seconds for Wi-Fi association to complete and tap 'SCAN & PAIR' again.");
pollAll(true);
}
}
function flashSignature() {
  ['morrisSignature', 'morrisSignatureCfg'].forEach(id => {
    let el = document.getElementById(id);
    if (!el) return;
    el.style.color = '#ffcc00';
    el.style.textShadow = '0 0 12px #ffcc00, 0 0 24px #ff8800';
    el.style.background = '#1a1300';
    el.style.transform = 'scale(1.25)';
    if (navigator.vibrate) navigator.vibrate(50);
    setTimeout(() => {
      el.style.color = '#242424';
      el.style.textShadow = 'none';
      el.style.background = 'transparent';
      el.style.transform = 'scale(1)';
    }, 1200);
  });
}
const fallbackStations = {
'MX': [
{ name: 'Los 40 Principales México', url: 'http://29321.live.streamtheworld.com:3690/LOS40_MEXICO_SC', tags: 'Pop', origin: 'CDMX, MEX' },
{ name: 'La Ke Buena (San Andrés)', url: 'http://streaming.servicioswebmx.com/8146/stream', tags: 'Grupero', origin: 'Veracruz, MEX' },
{ name: 'La Ranchera (1050 AM)', url: 'http://streamingcwsradio20.com:9410/stream', tags: 'Regional', origin: 'Monterrey, MEX' },
{ name: 'Fórmula Melódica 97.9 FM', url: 'http://s2.yesstreaming.net:9085/stream', tags: 'Romantic', origin: 'Guadalajara, MEX' },
{ name: 'BEAUTIFUL Instrumentals', url: 'http://s3.voscast.com:10038/', tags: 'Instrumental', origin: 'MEX' },
{ name: 'Panda Show Radio', url: 'http://65.21.202.84:8062/', tags: 'Entretenimiento', origin: 'CDMX, MEX' }
],
'TOP': [
{ name: 'Beatles Radio', url: 'http://stream.zeno.fm/e4auhdgm6cquv', tags: 'Rock', origin: 'California, USA' },
{ name: 'Oldies 70s & 80s', url: 'http://162.244.81.98:8140/listen', tags: 'Retro', origin: 'USA' },
{ name: 'Smooth Jazz Florida', url: 'http://us4.internet-radio.com:8266/stream', tags: 'Jazz', origin: 'Florida, USA' },
{ name: 'Radio Swiss Classic', url: 'http://stream.srg-ssr.ch/m/rsc_de/mp3_128', tags: 'Classical', origin: 'Switzerland' },
{ name: 'Radio Paradise (Main)', url: 'http://stream.radioparadise.com/mp3-128', tags: 'Eclectic', origin: 'California, USA' },
{ name: 'Chillhop Radio', url: 'http://stream.zeno.fm/f3wvbbqmdg8uv', tags: 'Lo-Fi', origin: 'Global' }
]
};
function sanitizeStreamUrl(rawUrl) {
if (!rawUrl) return null;
let u = rawUrl.trim();
if (u.toLowerCase().includes('.m3u8') || u.toLowerCase().includes('.pls') || u.toLowerCase().includes('.asx') || u.toLowerCase().includes('.aac')) return null;
if (u.startsWith('https://')) {
u = u.replace(':443/', '/');
u = 'http://' + u.substring(8);
}
return u;
}
function closeSptMenu() {
let menu = document.getElementById('spt-menu');
if (menu) menu.style.display = 'none';
let sec = document.getElementById('spt-section');
if (sec) sec.style.display = 'none';
let btnML = document.getElementById('btn-mis-listas');
if (btnML) btnML.classList.remove('active');
closeSearchModal();
updateSourceButtonsUI();
}
function openOptModal() {
collapseAllOptAccordions();
closeSptMenu();
document.getElementById('optModal').style.display = 'flex';
const currentIp = getCurrentIP();
let curSpk = allSpeakers.find(x => x.ip === currentIp);
let spkName = curSpk ? curSpk.name : (currentIp || "--");
let lblSpk = document.getElementById('clockCurrentSpeakerLabel');
if (lblSpk) lblSpk.innerText = spkName;
let lblSleep = document.getElementById('sleepCurrentSpeakerLabel');
if (lblSleep) lblSleep.innerText = spkName;
let lblAlarm = document.getElementById('alarmCurrentSpeakerLabel');
if (lblAlarm) lblAlarm.innerText = spkName;
let lblBass = document.getElementById('bassCurrentSpeakerLabel');
if (lblBass) lblBass.innerText = spkName;
let lblBt = document.getElementById('btCurrentSpeakerLabel');
if (lblBt) lblBt.innerText = spkName;
let btSt = document.getElementById('btStatus'); if (btSt) btSt.innerText = '';

let chkClock = document.getElementById('chkClockDisplay');
let noticeClock = document.getElementById('clockStatusNotice');

if (currentIp) {
  fetch(`bose.php?action=get_clock_display&ip=${currentIp}&t=${Date.now()}`).then(r => r.text()).then(xml => {
    if (xml && xml.includes('userEnable="true"')) {
      if (chkClock) chkClock.checked = true;
      if (noticeClock) {
        noticeClock.innerHTML = `🕒 Clock active on <b>${escHtml(spkName)}</b> in Standby.`;
        noticeClock.style.color = '#ffea00';
      }
    } else if (xml && xml.includes('userEnable="false"')) {
      if (chkClock) chkClock.checked = false;
      if (noticeClock) {
        noticeClock.innerHTML = `🕒 Clock off on <b>${escHtml(spkName)}</b> in Standby.`;
        noticeClock.style.color = '#888';
      }
    } else {
      if (chkClock) chkClock.checked = false;
      if (noticeClock) {
        noticeClock.innerHTML = `ℹ️ <b>${escHtml(spkName)}</b> has no front OLED display (clock exclusive to SoundTouch 20, 30 and Wave).`;
        noticeClock.style.color = '#888';
      }
    }
  }).catch(e => {});
}

checkCurrentSpeakerSleep();
loadSpeakerAlarmUI(currentIp);
loadSpeakerBassUI(currentIp);
fetch('get_config').then(r => r.json()).then(data => {
  if (data.safe_vol_en !== undefined) {
    let chk = document.getElementById('chkSafeVolEnable');
    if (chk) chk.checked = !!data.safe_vol_en;
  }
  if (data.safe_vol_lvl !== undefined) {
    let sel = document.getElementById('cfg_safe_vol_lvl');
    if (sel) sel.value = data.safe_vol_lvl;
  }
}).catch(e => {});

initHandoffSelection(currentIp);
let hMsg = document.getElementById('handoffStatusMsg');
if (hMsg) hMsg.style.display = 'none';
}

let handoffOriginIp = "";
let handoffTargetIp = "";
function handoffRadarOf(ip) {
  return (Array.isArray(networkRadar) ? networkRadar : []).find(x => x.ip === ip) || null;
}
function handoffSpeakerName(ip) {
  let s = (Array.isArray(allSpeakers) ? allSpeakers : []).find(x => x.ip === ip);
  let r = handoffRadarOf(ip);
  return (s && s.name) || (r && r.name) || ip;
}
function handoffIsPlaying(ip) {
  let r = handoffRadarOf(ip);
  if (!r) return false;
  let src = (r.source || "").toUpperCase();
  if (!src || src === 'STANDBY' || src === 'INVALID_SOURCE') return false;
  if (src === 'BLUETOOTH' || src.indexOf('AUX') !== -1) return false;
  if (r.isSlave) return false;
  return true;
}
function handoffOriginCandidates() {
  let seen = new Set();
  return (Array.isArray(allSpeakers) ? allSpeakers : []).filter(s => {
    if (!s.ip || s.ip.length < 7 || seen.has(s.ip)) return false;
    seen.add(s.ip);
    return handoffIsPlaying(s.ip);
  }).map(s => s.ip);
}
function handoffTargetCandidates() {
  let seen = new Set();
  return (Array.isArray(allSpeakers) ? allSpeakers : []).filter(s => {
    if (!s.ip || s.ip.length < 7 || s.ip === handoffOriginIp || seen.has(s.ip)) return false;
    seen.add(s.ip);
    let r = handoffRadarOf(s.ip);
    return !(r && r.isOffline);
  }).map(s => s.ip);
}
function pickHandoffTarget() {
  if (!handoffTargetCandidates().includes(handoffTargetIp)) handoffTargetIp = "";
}
function hideHandoffPanels() {
  let p = document.getElementById('handoffTargetPicker'); if (p) p.style.display = 'none';
  let c = document.getElementById('handoffConfirmBox'); if (c) c.style.display = 'none';
}
function initHandoffSelection(currentIp) {
  let org = handoffOriginCandidates();
  handoffOriginIp = org.includes(currentIp) ? currentIp : (org[0] || "");
  handoffTargetIp = "";
  hideHandoffPanels();
  renderHandoffButtons();
}
function cycleHandoffOrigin() {
  let org = handoffOriginCandidates();
  handoffTargetIp = "";
  hideHandoffPanels();
  if (org.length === 0) { handoffOriginIp = ""; renderHandoffButtons(); return; }
  let i = org.indexOf(handoffOriginIp);
  handoffOriginIp = org[(i + 1) % org.length];
  renderHandoffButtons();
}
function openHandoffTargetPicker() {
  let p = document.getElementById('handoffTargetPicker');
  if (!p) return;
  if (p.style.display === 'block') { p.style.display = 'none'; return; }
  let c = document.getElementById('handoffConfirmBox'); if (c) c.style.display = 'none';
  if (!handoffOriginIp) { alert(t('HANDOFF_NONE_PLAYING')); return; }
  let tg = handoffTargetCandidates();
  if (tg.length === 0) { alert(t('HANDOFF_NO_TARGETS')); return; }
  let html = '';
  tg.forEach(ip => {
    let st = handoffIsPlaying(ip) ? t('HANDOFF_PLAYING') : t('HANDOFF_STANDBY');
    html += `<button type="button" class="pb-btn" style="display:flex; width:100%; justify-content:space-between; align-items:center; border-color:#005080; color:#00e5ff; padding:9px 8px; margin-bottom:4px; font-size:12px; text-align:left;" onclick="selectHandoffTarget('${ip}')">`
          + `<span>➡️ ${escHtml(handoffSpeakerName(ip))}</span><span style="font-size:9px; color:#7dd3fc;">${escHtml(st)}</span></button>`;
  });
  p.innerHTML = html;
  p.style.display = 'block';
}
function selectHandoffTarget(ip) {
  handoffTargetIp = ip;
  let p = document.getElementById('handoffTargetPicker'); if (p) p.style.display = 'none';
  renderHandoffButtons();
  let c = document.getElementById('handoffConfirmBox');
  let txt = document.getElementById('handoffConfirmText');
  if (txt) txt.innerHTML = t('HANDOFF_CONFIRM_Q')
    .replace('{from}', '<b style="color:#00ff66;">' + escHtml(handoffSpeakerName(handoffOriginIp)) + '</b>')
    .replace('{to}', '<b style="color:#00e5ff;">' + escHtml(handoffSpeakerName(ip)) + '</b>');
  if (c) c.style.display = 'block';
}
function confirmHandoffTransfer() {
  let c = document.getElementById('handoffConfirmBox'); if (c) c.style.display = 'none';
  executeRoomHandoffUI();
}
function cancelHandoffTransfer() {
  handoffTargetIp = "";
  hideHandoffPanels();
  renderHandoffButtons();
}
function handoffTrackText(ip) {
  let r = handoffRadarOf(ip);
  let track = r ? (r.track || "") : "";
  let src = r ? (r.source || "") : "";
  let label = (src === 'SPOTIFY') ? 'Spotify' : (src.indexOf('RADIO') !== -1 || src === 'TUNEIN') ? 'Radio' : src;
  return track ? (label ? (label + ' · ' + track) : track) : (label || t('HANDOFF_PLAYING'));
}
function renderHandoffButtons() {
  const setT = (id, v) => { let el = document.getElementById(id); if (el) el.innerText = v; };
  let orgCount = handoffOriginCandidates().length;
  if (handoffOriginIp && !handoffIsPlaying(handoffOriginIp)) handoffOriginIp = "";
  if (!handoffOriginIp) {
    setT('handoffOriginName', t('HANDOFF_NONE_PLAYING'));
    setT('handoffOriginInfo', t('HANDOFF_NONE_PLAYING_INFO'));
  } else {
    setT('handoffOriginName', handoffSpeakerName(handoffOriginIp));
    setT('handoffOriginInfo', handoffTrackText(handoffOriginIp) + (orgCount > 1 ? ' · ' + t('HANDOFF_TAP_TO_CHANGE') : ''));
  }
  let tgCount = handoffTargetCandidates().length;
  if (tgCount === 0) {
    setT('handoffTargetName', '--');
    setT('handoffTargetInfo', t('HANDOFF_NO_TARGETS'));
  } else if (!handoffTargetIp) {
    setT('handoffTargetName', t('HANDOFF_CHOOSE'));
    setT('handoffTargetInfo', t('HANDOFF_CHOOSE_INFO'));
  } else {
    setT('handoffTargetName', handoffSpeakerName(handoffTargetIp));
    setT('handoffTargetInfo', handoffIsPlaying(handoffTargetIp) ? t('HANDOFF_PLAYING') : t('HANDOFF_STANDBY'));
  }
  let btnO = document.getElementById('btnHandoffOrigin');
  if (btnO) btnO.style.borderColor = handoffOriginIp ? '#00ff66' : '#555';
  let btnHand = document.getElementById('btnExecuteHandoff');
  if (btnHand) {
    let ok = !!(handoffOriginIp && handoffTargetIp);
    btnHand.disabled = !ok;
    btnHand.style.opacity = ok ? '1' : '0.4';
  }
}

function executeRoomHandoffUI() {
  const currentIp = handoffOriginIp;
  if (!currentIp) { alert(t('HANDOFF_NONE_PLAYING')); return; }
  if (!handoffTargetIp) { alert(t('HANDOFF_SELECT_TARGET')); return; }
  let targetIp = handoffTargetIp;
  let targetName = handoffSpeakerName(targetIp);
  let btn = document.getElementById('btnExecuteHandoff');
  let hMsg = document.getElementById('handoffStatusMsg');

  if (btn) btn.disabled = true;
  if (hMsg) {
    hMsg.style.display = 'block';
    hMsg.style.color = '#00ffcc';
    hMsg.innerHTML = '⏳ ' + t('HANDOFF_TRANSFERRING') + '<b>' + escHtml(targetName) + '</b>...';
  }

  fetch(`bose.php?action=room_handoff&from_ip=${encodeURIComponent(currentIp)}&to_ip=${encodeURIComponent(targetIp)}&t=${Date.now()}`)
    .then(r => r.text())
    .then(txt => {
      if (btn) btn.disabled = false;
      if (txt.includes('OK')) {
        if (hMsg) {
          hMsg.style.color = '#00ff66';
          hMsg.innerHTML = '✅ ' + t('HANDOFF_SUCCESS');
        }
        let sel = document.getElementById('speakerSelect');
        if (sel) {
          sel.value = targetIp;
          if (typeof sel.onchange === 'function') sel.onchange();
          else sel.dispatchEvent(new Event('change'));
        }
        setTimeout(() => {
          closeOptModal();
        }, 1500);
      } else {
        if (hMsg) {
          hMsg.style.color = '#ff4444';
          hMsg.innerHTML = '❌ ' + t('HANDOFF_ERROR') + escHtml(txt);
        }
      }
    })
    .catch(err => {
      if (btn) btn.disabled = false;
      if (hMsg) {
        hMsg.style.color = '#ff4444';
        hMsg.innerHTML = '❌ ' + t('HANDOFF_ERROR') + escHtml(err);
      }
    });
}
function closeRadioModal() {
  let modal = document.getElementById('radioModal');
  if (modal) modal.style.display = 'none';
  updateSourceButtonsUI();
}
function openRadioModal() {
closeSptMenu();
document.getElementById('radioModal').style.display = 'flex';
updateSourceButtonsUI();
let sel = document.getElementById('radioRegionSelect');
let reg = sel ? sel.value : 'MX';
loadRegionalStations(reg);
}
async function loadRegionalStations(region) {
let container = document.getElementById('radioStationsList');
container.innerHTML = '<div style="color:#00aaff; text-align:center; padding:15px; font-size:11px;">' + t('RADIO_TUNING') + '</div>';
let url = (region === 'TOP')
? 'https://de1.api.radio-browser.info/json/stations/search?codec=MP3&hidebroken=true&limit=45&order=clickcount&reverse=true'
: `https://de1.api.radio-browser.info/json/stations/search?countrycode=${region}&codec=MP3&hidebroken=true&limit=45&order=clickcount&reverse=true`;
let timeoutId = setTimeout(() => {
let fallback = fallbackStations[region] || fallbackStations['TOP'];
renderRadioStationItems(fallback);
}, 3500);
try {
let res = await fetch(url);
clearTimeout(timeoutId);
let list = await res.json();
if (list && list.length > 0) {
let formatted = [];
for (let s of list) {
if (s.hls === 1 || s.hls === '1' || (s.lastcheckok !== undefined && s.lastcheckok === 0)) continue;
if (s.codec && s.codec.toUpperCase() !== 'MP3') continue;
let stUrl = sanitizeStreamUrl(s.url_resolved || s.url);
if (!stUrl) continue;
        let stOrigin = "";
        if (s.state && s.state.trim().length > 0) {
          stOrigin = s.state.trim() + (s.countrycode ? (', ' + s.countrycode.trim().toUpperCase()) : '');
        } else if (s.countrycode && s.countrycode.trim().length > 0) {
          stOrigin = s.countrycode.trim().toUpperCase();
        } else if (s.country && s.country.trim().length > 0) {
          stOrigin = s.country.trim();
        } else {
          stOrigin = (region === 'MX') ? 'MEX' : (region === 'TOP' ? 'Global' : region);
        }
        formatted.push({
          name: s.name.trim(),
          url: stUrl,
          tags: (s.tags || s.state || s.country || 'Radio').split(',').slice(0, 2).join(' • '),
          origin: stOrigin
        });
        if (formatted.length >= 12) break;
      }
      if (formatted.length > 0) {
        renderRadioStationItems(formatted);
        return;
      }
    }
  } catch(e) {
    clearTimeout(timeoutId);
  }
  let fallback = fallbackStations[region] || fallbackStations['TOP'];
  renderRadioStationItems(fallback);
}
async function searchRadioStations() {
  let rawQ = document.getElementById('radioSearchInput').value.trim();
  if (!rawQ) return;
  let container = document.getElementById('radioStationsList');
  container.innerHTML = `<div style="color:#00aaff; text-align:center; padding:15px; font-size:11px;">${'🔎 SEARCHING STATIONS (SMART SEARCH)...'}</div>`;
  try {
    let terms = rawQ.toLowerCase().split(/\s+/).filter(t => t.length > 1);
    let synonyms = { 'ochentas': '80s', 'noventas': '90s', 'setentas': '70s', 'sesentas': '60s', 'cincuenta': '50s' };
    let searchTerms = [...terms];
    terms.forEach(t => { if (synonyms[t]) searchTerms.push(synonyms[t]); });
    let urls = [
      `https://de1.api.radio-browser.info/json/stations/search?name=${encodeURIComponent(rawQ)}&codec=MP3&hidebroken=true&limit=30&order=clickcount&reverse=true`,
      `https://de1.api.radio-browser.info/json/stations/search?tag=${encodeURIComponent(rawQ)}&codec=MP3&hidebroken=true&limit=30&order=clickcount&reverse=true`
    ];
    searchTerms.forEach(term => {
      urls.push(`https://de1.api.radio-browser.info/json/stations/search?name=${encodeURIComponent(term)}&codec=MP3&hidebroken=true&limit=25&order=clickcount&reverse=true`);
      urls.push(`https://de1.api.radio-browser.info/json/stations/search?tag=${encodeURIComponent(term)}&codec=MP3&hidebroken=true&limit=25&order=clickcount&reverse=true`);
    });
    let stationsMap = new Map();
    let fetchPromises = urls.map(u =>
      fetch(u)
        .then(r => r.ok ? r.json() : [])
        .catch(() => [])
    );
    let allResults = await Promise.all(fetchPromises);
    allResults.flat().forEach(s => {
      if (s && s.stationuuid && !stationsMap.has(s.stationuuid)) {
        stationsMap.set(s.stationuuid, s);
      }
    });
    let validStations = [];
    for (let s of stationsMap.values()) {
      if (s.hls === 1 || s.hls === '1' || (s.lastcheckok !== undefined && s.lastcheckok === 0)) continue;
      if (s.codec && s.codec.toUpperCase() !== 'MP3') continue;
      let stUrl = sanitizeStreamUrl(s.url_resolved || s.url);
      if (!stUrl) continue;
      let haystack = (s.name + ' ' + (s.tags || '')).toLowerCase();
      let matchScore = 0;
      searchTerms.forEach(t => { if (haystack.includes(t)) matchScore++; });
      let clicks = parseInt(s.clickcount || 0, 10);
      let finalScore = (matchScore * 10000) + clicks;
      let stOrigin = "";
      if (s.state && s.state.trim().length > 0) {
        stOrigin = s.state.trim() + (s.countrycode ? (', ' + s.countrycode.trim().toUpperCase()) : '');
      } else if (s.countrycode && s.countrycode.trim().length > 0) {
        stOrigin = s.countrycode.trim().toUpperCase();
      } else if (s.country && s.country.trim().length > 0) {
        stOrigin = s.country.trim();
      } else {
        stOrigin = "Radio";
      }
      let stImg = (s.favicon && /^https?:\/\//i.test(s.favicon.trim())) ? s.favicon.trim() : '';
      validStations.push({
        name: s.name.trim(),
        url: stUrl,
        img: stImg,
        tags: (s.tags || s.country || 'Radio').split(',').slice(0, 2).join(' • '),
        origin: stOrigin,
        score: finalScore
      });
    }
    validStations.sort((a, b) => b.score - a.score);
    if (validStations.length > 0) {
      renderRadioStationItems(validStations.slice(0, 15));
      return;
    }
    container.innerHTML = `<div style="color:#ffaa00; text-align:center; padding:15px; font-size:11px;">[ ${'NO COMPATIBLE STATIONS FOUND'} ]</div>`;
  } catch(e) {
    container.innerHTML = `<div style="color:#ff4444; text-align:center; padding:15px; font-size:11px;">[ ${'CONNECTION ERROR'} ]</div>`;
  }
}
function renderRadioStationItems(stations) {
  let container = document.getElementById('radioStationsList');
  if (!stations || stations.length === 0) {
    container.innerHTML = `<div style="color:#666; text-align:center; padding:10px;">${'NO STATIONS'}</div>`;
    return;
  }
  let html = '';
  stations.forEach((st) => {
    let safeName = escJsArg(st.name);
    let safeUrl = escJsArg(st.url);
    let safeOrigin = escJsArg(st.origin || '');
    let safeImg = escJsArg(st.img || '');
    let displaySub = escHtml(st.origin ? `${st.origin} • ${trTag(st.tags) || 'Radio'}` : (trTag(st.tags) || 'Internet Radio'));
    html += `
    <div style="background:#050505; border:1px solid #1a1a1a; border-radius:4px; padding:6px 8px; display:flex; align-items:center; justify-content:space-between; gap:6px;">
      <div style="overflow:hidden; flex:1;">
        <div style="color:#fff; font-size:11px; font-weight:bold; white-space:nowrap; overflow:hidden; text-overflow:ellipsis;" title="${escHtml(st.name)}">${escHtml(st.name)}</div>
        <div style="color:#00aaff; font-size:9px; white-space:nowrap; overflow:hidden; text-overflow:ellipsis;">${displaySub}</div>
      </div>
      <div style="display:flex; gap:4px; flex-shrink:0;">
        <button class="pb-btn control-ui" style="border-color:#00aaff; color:#00aaff; padding:4px 6px; font-size:10px;" onclick="playRadio('${safeUrl}', '${safeName}', '${safeOrigin}', '${safeImg}')">▶ PLAY</button>
        <button class="pb-btn control-ui" style="border-color:#ff8800; color:#ff8800; padding:4px 6px; font-size:10px;" onclick="assignRadioToPreset('${safeUrl}', '${safeName}', '${safeOrigin}', '${safeImg}')" title="${'Save to Physical Preset'}">💾 PRESET</button>
      </div>
    </div>`;
  });
  container.innerHTML = html;
}
async function saveCustomRadioUrl() {
  let name = (document.getElementById('radioUrlName')?.value || '').trim();
  let url = (document.getElementById('radioUrlStream')?.value || '').trim();
  let img = (document.getElementById('radioUrlImage')?.value || '').trim();
  let num = parseInt(document.getElementById('radioUrlSlot')?.value || '1', 10);
  if (!/^https?:\/\//i.test(url)) { alert(t('RADIO_URL_BAD')); return; }
  if (img && !/^https?:\/\//i.test(img)) { alert(t('RADIO_URL_BAD_IMG')); return; }
  if (!name) name = 'Radio ' + num;
  if (/^https:\/\//i.test(url) && !confirm(t('RADIO_URL_HTTPS_WARN'))) return;
  let ip = getCurrentIP();
  let mac = getCurrentMac();
  try {
    let res = await fetch(`bose.php?action=save_preset&id=${num}&type=RADIO&uri=${encodeURIComponent(url)}&name=${encodeURIComponent(name)}&img=${encodeURIComponent(img)}&ip=${ip}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`);
    let text = await res.text();
    if (text === "OK") {
      alert(t('RADIO_URL_SAVED').replace('{n}', num).replace('{name}', name));
      loadPresetsInfo(ip, mac);
    } else {
      alert(t('RADIO_URL_ERR') + text);
    }
  } catch(e) {
    alert(t('RADIO_URL_ERR') + e);
  }
}
async function assignRadioToPreset(url, name, origin, img) {
  let promptMsg = `Save '${name}' to Physical Preset (1 to 6):\n\nEnter preset number (1-6):`;
  let slot = prompt(promptMsg, "1");
  if (!slot) return;
  let num = parseInt(slot);
  if (num < 1 || num > 6) { alert("Preset must be between 1 and 6"); return; }
  let ip = getCurrentIP();
  let displayName = (origin && origin.length > 0) ? `${name} [${origin}]` : name;
  try {
    let mac = getCurrentMac();
    let res = await fetch(`bose.php?action=save_preset&id=${num}&type=RADIO&uri=${encodeURIComponent(url)}&name=${encodeURIComponent(displayName)}&img=${encodeURIComponent(img || '')}&ip=${ip}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`);
    let text = await res.text();
    if (text === "OK") {
      alert(`✅ Station successfully saved to Physical Preset ${num}!\nPressing button ${num} on the speaker will now play '${displayName}'.`);
      loadPresetsInfo(ip, mac);
    } else {
      alert(("Error saving preset: ") + text);
    }
  } catch(e) {
    alert(("Connection error: ") + e);
  }
}
function playRadio(url, name, origin, img) {
  document.getElementById('radioModal').style.display = 'none';
  clearNowPlaying();
  currentPlayingPresetId = null;
  document.getElementById('npTrack').innerText = ">>> TUNING RADIO <<<";
  document.getElementById('npArtist').innerText = name + (origin ? ` (${origin})` : '');
  let ip = getCurrentIP();
  let originParam = (origin && origin.length > 0) ? `&origin=${encodeURIComponent(origin)}` : '';
  let imgParam = img ? `&img=${encodeURIComponent(img)}` : '';
  fetch(`bose.php?action=play_radio&val=${encodeURIComponent(url)}&name=${encodeURIComponent(name)}${originParam}${imgParam}&ip=${ip}&t=${Date.now()}`)
    .then(() => { setTimeout(() => { isToggling = false; pollAll(true); }, 3000); });
}
function getActiveOtherSpotifySpeaker() {
  return null;
  const currentIp = getCurrentIP();
  if (!Array.isArray(networkRadar)) return null;
  const currentSpeaker = Array.isArray(allSpeakers) ? allSpeakers.find(s => s.ip === currentIp) : null;
  const currentMac = currentSpeaker && currentSpeaker.mac ? currentSpeaker.mac.replace(/:/g, '').toUpperCase() : "";

  const myRadar = networkRadar.find(x => x.ip === currentIp || (currentMac && (x.mac || "").replace(/:/g, '').toUpperCase() === currentMac));
  const myMaster = myRadar ? (myRadar.masterMac || "").replace(/:/g, '').toUpperCase() : (myCurrentMaster || "");
  const mySlaves = (myRadar && myRadar.slaves) ? myRadar.slaves.split(',').map(m => m.replace(/:/g, '').toUpperCase()).filter(Boolean) : [];

  for (const spk of networkRadar) {
    if (!spk || spk.ip === currentIp) continue;
    const spkMac = (spk.mac || "").replace(/:/g, '').toUpperCase();
    const spkMaster = (spk.masterMac || "").replace(/:/g, '').toUpperCase();

    if (Array.isArray(currentSlaves) && currentSlaves.includes(spk.ip)) continue;
    if (currentMac && spkMaster && spkMaster === currentMac) continue;
    if (spkMac && mySlaves.includes(spkMac)) continue;
    if (currentMac && spkMac && typeof globalZones === 'object' && globalZones && globalZones[spkMac] === currentMac) continue;

    if (myMaster && spkMac && myMaster === spkMac) continue;
    if (spk.isMaster && spk.slaves && currentMac && spk.slaves.replace(/:/g, '').toUpperCase().includes(currentMac)) continue;
    if (currentMac && spkMac && typeof globalZones === 'object' && globalZones && globalZones[currentMac] === spkMac) continue;

    if (myMaster && spkMaster && myMaster === spkMaster) continue;
    if (myMaster && spkMac && typeof globalZones === 'object' && globalZones && globalZones[spkMac] === myMaster) continue;

    const src = (spk.source || "").toUpperCase();
    const state = (spk.state || "").toUpperCase();
    if (src.indexOf("SPOTIFY") !== -1 && (state === "PLAY_STATE" || state === "BUFFERING_STATE")) {
      if (spk.activeUser && currentSpotUser && spk.activeUser.toLowerCase() !== currentSpotUser.toLowerCase()) {
        continue;
      }
      let displayName = spk.name || spk.ip;
      if (spk.isSlave && spkMaster) {
        const masterSpk = (Array.isArray(allSpeakers) ? allSpeakers.find(s => (s.mac || "").replace(/:/g, '').toUpperCase() === spkMaster) : null) ||
                          networkRadar.find(r => (r.mac || "").replace(/:/g, '').toUpperCase() === spkMaster);
        if (masterSpk) {
          displayName = `${masterSpk.name || spkMaster} (+ Link Node)`;
        }
      } else if (spk.isMaster && spk.slaves) {
        displayName = `${spk.name} (+ Link Node)`;
      }
      return {
        ...spk,
        name: displayName
      };
    }
  }
  return null;
}

function showSptConfirmModal(otherSpk, onConfirm) {
  pendingSptAction = onConfirm;
  const currentSpeaker = Array.isArray(allSpeakers) ? allSpeakers.find(s => s.ip === getCurrentIP()) : null;
  const currentName = escHtml(currentSpeaker ? currentSpeaker.name : ("this room"));
  const otherName = escHtml(otherSpk.name || otherSpk.ip);
  const trackInfo = otherSpk.track ? (` (playing <i>${escHtml(otherSpk.track)}</i>)`) : "";

  const msgEl = document.getElementById('sptConfirmMsg');
  if (msgEl) {
    msgEl.innerHTML = `Spotify is currently playing on <b>${otherName}</b>${trackInfo}.<br><br>Transfer playback to <b>${currentName}</b> and pause the other room?`;
  }
  const modal = document.getElementById('sptConfirmModal');
  if (modal) modal.style.display = 'flex';
}

function closeSptConfirmModal() {
  pendingSptAction = null;
  const modal = document.getElementById('sptConfirmModal');
  if (modal) modal.style.display = 'none';
}

function confirmSptTakeover() {
  const modal = document.getElementById('sptConfirmModal');
  if (modal) modal.style.display = 'none';
  if (typeof pendingSptAction === 'function') {
    const act = pendingSptAction;
    pendingSptAction = null;
    act();
  }
}

async function playSpotifyUri(uri, bypassConfirm = false) {
  if (!bypassConfirm) {
    let otherSpt = getActiveOtherSpotifySpeaker();
    if (otherSpt) {
      showSptConfirmModal(otherSpt, () => playSpotifyUri(uri, true));
      return;
    }
  }
  setTimeout(() => {
    closeSearchModal();
    closeSptMenu();
  }, 1800);

  const ip  = getCurrentIP();
  const mac = getCurrentMac();
  if (!ip) return;
  clearNowPlaying();
  currentPlayingPresetId = null;
  updateActivePresetDisplay();
  document.getElementById('npTrack').innerText = ">>> CONNECTING TO SPEAKER <<<";
  document.getElementById('npArtist').innerText = "Spotify Connect...";
  let deviceId = await getTargetDeviceId();
  if (!deviceId) {
    clearSpeakerCache(mac);
    document.getElementById('npArtist').innerText = "[ SPEAKER INACTIVE IN SPOTIFY ]";
    document.getElementById('npArtist').style.color = "#ff4444";
    setTimeout(() => { isToggling = false; document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 3500);
    return;
  }
  fetch(`bose.php?action=play_spotify&val=${encodeURIComponent(uri)}&ip=${ip}&spot_device=${deviceId}&t=${Date.now()}`)
  .then(() => {
    document.getElementById('npTrack').innerText = ">>> SENT <<<";
    document.getElementById('npArtist').style.color = "#00aaff";
    setTimeout(() => { isToggling = false; document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 3000);
  }).catch(e => console.error(e));
}
function controlPlayback(cmd) {
let boseCmd = (cmd === 'toggle') ? 'PLAY_PAUSE' : (cmd === 'next' ? 'NEXT_TRACK' : 'PREV_TRACK');
let activeBtn = (cmd === 'next') ? document.getElementById('btnNext') :
                ((cmd === 'previous') ? document.getElementById('btnPrev') : document.getElementById('btnPlayPause'));
if (activeBtn) {
  activeBtn.classList.add('pb-pressed');
  if (navigator.vibrate) navigator.vibrate(25);
  setTimeout(() => { activeBtn.classList.remove('pb-pressed'); }, 300);
}
if (cmd === 'toggle') {
globalPlayState = (globalPlayState === "PLAY_STATE") ? "PAUSE_STATE" : "PLAY_STATE";
updatePlayPauseUI(globalPlayState);
const np = document.getElementById('npTrack');
if (np && currentTrackName !== "") {
np.style.color = (globalPlayState === "PAUSE_STATE") ? "#ffaa00" : "#fff";
}
let progEl = document.getElementById('trackProgress');
if (progEl) paintTimeSlider(progEl);
} else {
const np = document.getElementById('npTrack');
if (np) np.style.opacity = '0.35';
localCurTime = 0;
}
sendBoseCommand('key', boseCmd);
setTimeout(() => pollAll(false), 2200);
}
let setTimer = null;
let isSetMode = false;
let setJustActivated = false;
const SET_DELETE_AFTER_MS = 5000;
let isDeleteMode = false;
let setActivatedAt = 0;
function exitSetModes() {
  isSetMode = false;
  isDeleteMode = false;
  let btn = document.getElementById('btnSet');
  if (btn) { btn.classList.remove('active'); btn.classList.remove('delete'); }
}
function startSetMode() {
setJustActivated = false;
if (isSetMode || isDeleteMode) return;
if (setTimer) clearTimeout(setTimer);
setTimer = setTimeout(() => {
isSetMode = true;
isDeleteMode = false;
setJustActivated = true;
setActivatedAt = Date.now();
let btn = document.getElementById('btnSet');
if (btn) { btn.classList.remove('delete'); btn.classList.add('active'); }
if (navigator.vibrate) navigator.vibrate(60);
}, 800);
}
function cancelSetMode() {
if (setTimer) {
clearTimeout(setTimer);
setTimer = null;
}
}
function toggleSetMode() {
if (setJustActivated) {
setJustActivated = false;
return;
}
if (isDeleteMode) { exitSetModes(); return; }
if (isSetMode) {
  if (Date.now() - setActivatedAt >= SET_DELETE_AFTER_MS) {
    isSetMode = false;
    isDeleteMode = true;
    let btn = document.getElementById('btnSet');
    if (btn) { btn.classList.remove('active'); btn.classList.add('delete'); }
    try { if (navigator.vibrate) navigator.vibrate([40, 60, 40]); } catch (e) {}
    document.getElementById('npTrack').innerText = ">>> DELETE MODE <<<";
    document.getElementById('npArtist').innerText = "Tap the preset you want to delete (SET again = cancel)";
    document.getElementById('npArtist').style.color = "#ffcc00";
    return;
  }
  exitSetModes();
}
}
async function deletePresetUI(num, ip, mac, btn) {
  exitSetModes();
  let p = presetsMap[num];
  let pName = (p && p.name) ? p.name : (("Preset " + num));
  let q = `Delete preset ${num} ("${pName}")?\n\nThe button will be left empty.`;
  if (!confirm(q)) { pollAll(true); return; }
  if (btn) { btn.style.background = '#ffcc00'; btn.style.color = '#000'; btn.innerText = "…"; }
  let text = "ERROR";
  try {
    const r = await fetch(`bose.php?action=delete_preset&id=${num}&ip=${ip}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`);
    text = await r.text();
  } catch (e) {}
  let mainColor = (num > 6) ? '#ff8800' : '#00ff66';
  if (btn) { btn.style.background = '#000'; btn.style.color = mainColor; btn.innerText = num; }
  document.getElementById('npTrack').innerText = (text === "OK")
    ? (`>>> PRESET ${num} DELETED <<<`)
    : (">>> ERROR DELETING <<<");
  document.getElementById('npArtist').innerText = "";
  loadPresetsInfo(ip, mac);
  setTimeout(() => { document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 4000);
}
async function handlePresetClick(num, bypassConfirm = false) {
const ip  = getCurrentIP();
const mac = getCurrentMac();
let btn = document.getElementById(`pbtn_${num}`);
if (!ip) {
  document.getElementById('npTrack').innerText = "SELECT SPEAKER";
  document.getElementById('npArtist').innerText = "Choose a speaker from list above";
  document.getElementById('npArtist').style.color = "#ffaa00";
  return;
}
if (isDeleteMode) {
  deletePresetUI(num, ip, mac, btn);
  return;
}
if (isSetMode) {
isSetMode = false;
document.getElementById('btnSet').classList.remove('active');
if (btn) { btn.style.background = '#ff4444'; btn.style.color = '#fff'; btn.innerText = "OK"; }
let mac = getCurrentMac();
fetch(`bose.php?action=save_preset&id=${num}&ip=${ip}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`)
.then(res => res.text()).then(text => {
let mainColor = (num > 6) ? '#ff8800' : '#00ff66';
if (btn) { btn.style.background = '#000'; btn.style.color = mainColor; btn.innerText = num; }
if (text === "OK") {
document.getElementById('npTrack').innerText = ">>> SAVED TO NVRAM (" + num + ") <<<";
document.getElementById('npArtist').innerText = "✅ Synced to physical button instantly";
document.getElementById('npArtist').style.color = mainColor;
loadPresetsInfo(ip, mac);
} else {
document.getElementById('npTrack').innerText = ">>> ERROR SAVING <<<";
document.getElementById('npArtist').innerText = text;
document.getElementById('npArtist').style.color = "#ff4444";
}
setTimeout(() => { isToggling = false; document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 5000);
});
} else {
let p = presetsMap[num];
let isSpotify = (p && p.source === "SPOTIFY") || (p && p.uri && p.uri.startsWith("spotify:"));
if (isSpotify && !bypassConfirm) {
  try {
    let otherSpt = getActiveOtherSpotifySpeaker();
    if (otherSpt) {
      showSptConfirmModal(otherSpt, () => handlePresetClick(num, true));
      return;
    }
  } catch(e) { console.debug("Spt confirm err:", e); }
}
let flashColor = (num > 6) ? '#ff8800' : '#00ff66';
if (btn) {
  btn.style.background = flashColor; btn.style.color = '#000';
  setTimeout(() => { btn.style.background = '#000'; btn.style.color = flashColor; }, 250);
}
clearNowPlaying();
updateActivePresetDisplay(num);
if (p && p.source && p.source !== "SPOTIFY") {
closeSptMenu();
}
let pName = (p && p.name) ? p.name : ("Connecting...");
document.getElementById('npTrack').innerText = "PRESET " + num;
document.getElementById('npArtist').innerText = pName;
document.getElementById('npArtist').style.color = "#00ff66";
let url = `bose.php?action=play_preset&id=${num}&ip=${ip}&mac=${encodeURIComponent(mac)}&t=${Date.now()}`;
try {
let res = await fetch(url);
let text = await res.text();
if (text.startsWith("OK|")) {
let parts = text.split('|');
document.getElementById('npArtist').innerText = parts[1] || ("Connecting...");
document.getElementById('npArtist').style.color = "#00aaff";
} else if (text === "EMPTY") {
document.getElementById('npArtist').innerText = "[ EMPTY - USE 'SET' ]";
document.getElementById('npArtist').style.color = "#ff4444";
} else if (text.startsWith("ERR|")) {
document.getElementById('npArtist').innerText = "[ ERROR: " + text + " ]";
document.getElementById('npArtist').style.color = "#ff4444";
}
} catch(e) { console.error("CMD Error:", e); }
setTimeout(() => { isToggling = false; document.getElementById('npArtist').style.color = "#0f0"; pollAll(true); }, 3500);
}
}
const PAGE_LOADED_AT = Date.now();
const AUTO_RELOAD_MOBILE_MS = 3600000;
function isMobileDevice() {
  const ua = navigator.userAgent || '';
  return /iPhone|iPad|iPod|Android/i.test(ua) || (/Macintosh/.test(ua) && navigator.maxTouchPoints > 1);
}
function mobileReloadDue() {
  return isMobileDevice() && (Date.now() - PAGE_LOADED_AT) > AUTO_RELOAD_MOBILE_MS;
}
window.addEventListener('pageshow', (ev) => {
  if (!ev.persisted) return;
  if (!isMobileDevice() || mobileReloadDue()) location.reload();
});
window.onload = async () => {
try {
applyLanguage(currentLang);
fetch('get_config').then(r=>r.json()).then(d=>{ if(d.user) currentSpotUser = d.user; }).catch(()=>{});
const res = await fetch('radar.php?t=' + Date.now());
const rawSpk = await res.json();
let seenMacs = new Set();
let seenIps = new Set();
allSpeakers = (Array.isArray(rawSpk) ? rawSpk : []).filter(s => {
  let cleanMac = (s.mac || "").replace(/:/g, '').toUpperCase();
  if (cleanMac && cleanMac !== "UNKNOWN") {
    if (seenMacs.has(cleanMac)) return false;
    seenMacs.add(cleanMac);
  }
  if (s.ip) {
    if (seenIps.has(s.ip)) return false;
    seenIps.add(s.ip);
  }
  return true;
});
allSpeakers.sort((a, b) => (a.name || '').localeCompare(b.name || '', undefined, { sensitivity: 'base' }));
const select = document.getElementById('speakerSelect');
select.innerHTML = '';
if(allSpeakers.length === 0) { select.innerHTML = '<option value="">NO NODES FOUND</option>'; return; }
allSpeakers.forEach(s => {
let opt = new Option(s.name, s.ip);
opt.setAttribute('data-mac', s.mac);
select.add(opt);
});
updateLinkNodeVisibility();
const saved = localStorage.getItem('lastIP');
if (saved && allSpeakers.find(s => s.ip === saved)) select.value = saved;
updateToolSpeakerStatus();
updateDropdownNames();
select.onchange = () => {
localStorage.setItem('lastIP', select.value);
currentPlayingPresetId = null;
currentEspActivePreset = 0;
currentActiveContextUri = "";
currentStationUrl = "";
isSlave = false;
closeSptMenu();
updateActivePresetDisplay();
updateToolSpeakerStatus();
updatePlayPauseUI("STANDBY");
updateDropdownNames();
loadSpeakerAlarmUI(select.value);
let curSpk = allSpeakers.find(x => x.ip === select.value);
let spkName = curSpk ? curSpk.name : (select.value || "--");
let lblClk = document.getElementById('clockCurrentSpeakerLabel'); if (lblClk) lblClk.innerText = spkName;
let lblSlp = document.getElementById('sleepCurrentSpeakerLabel'); if (lblSlp) lblSlp.innerText = spkName;
let lblAlm = document.getElementById('alarmCurrentSpeakerLabel'); if (lblAlm) lblAlm.innerText = spkName;
sleepRemainingSec = 0;
updateSleepClock();
checkCurrentSpeakerSleep();
renderZoneList();
updateLinkNodeVisibility();
loadPresetsInfo(select.value, curSpk ? curSpk.mac : '');
pollAll(true);
};
await pollNetworkRadar();
updateDropdownNames();
pollAll(true);
let initSpk = allSpeakers.find(s => s.ip === select.value);
loadPresetsInfo(select.value, initSpk ? initSpk.mac : '');
checkSpotifyBridgeCallback();
loadDoubleTapUI();
fetch('get_config').then(r => r.json()).then(data => {
if (data.ip) updateEspIpDisplay(data.ip);
if (data.mdns) updateMdnsDisplay(data.mdns);
if (data.ui_lang && data.ui_lang !== currentLang) {
  currentLang = 'en';
  localStorage.setItem('st_lang', currentLang);
  applyLanguage(currentLang);
}
if (data.alarm_enabled !== undefined) updateAlarmUIState(data.alarm_enabled);
checkSpotifyConfigStatus(data);
}).catch(e => {});
const stWs = { sock: null, ip: '', ok: false, retry: 0, timer: null, refreshT: null, reqId: 1 };
function stWsMac(ip) { const s = allSpeakers.find(x => x.ip === ip); return (s && s.mac) ? s.mac : ''; }
function stWsClose() {
  if (!stWs.sock) return;
  const s = stWs.sock; stWs.sock = null; stWs.ok = false;
  try { s.onclose = null; s.close(); } catch (e) {}
}
function stWsEnsure() {
  const ip = getCurrentIP();
  if (!ip) return;
  if (stWs.sock && stWs.ip === ip && (stWs.sock.readyState === 0 || stWs.sock.readyState === 1)) return;
  stWsClose();
  stWs.ip = ip;
  let s;
  try { s = new WebSocket('ws://' + ip + ':8080', 'gabbo'); } catch (e) { return; }
  stWs.sock = s;
  s.onopen = () => { if (stWs.sock !== s) return; stWs.ok = true; stWs.retry = 0; };
  s.onerror = () => {};
  s.onclose = () => {
    if (stWs.sock !== s) return;
    stWs.sock = null; stWs.ok = false;
    stWs.retry = Math.min(stWs.retry + 1, 6);
    clearTimeout(stWs.timer);
    stWs.timer = setTimeout(stWsEnsure, 2000 * stWs.retry);
  };
  s.onmessage = (ev) => stWsOnMsg(String(ev.data || ''));
}
const stWsPending = {};
function stWsSendReq(ip, url, bodyXml, cb) {
  let sock = null;
  if (stWs.ok && stWs.sock && stWs.ip === ip && stWs.sock.readyState === 1) sock = stWs.sock;
  else { const a = stWsAux[ip]; if (a && a.ok && a.sock && a.sock.readyState === 1) sock = a.sock; }
  if (!sock) return false;
  const id = stWs.reqId++;
  const msg = '<msg><header deviceID="' + stWsMac(ip) + '" url="' + url + '" method="' + (bodyXml ? 'POST' : 'GET') +
              '"><request requestID="' + id + '"><info type="new"/></request></header>' +
              (bodyXml ? '<body>' + bodyXml + '</body>' : '') + '</msg>';
  if (cb) { stWsPending[id] = cb; setTimeout(() => { if (stWsPending[id]) { delete stWsPending[id]; cb(null); } }, 1500); }
  try { sock.send(msg); return true; } catch (e) { if (cb) delete stWsPending[id]; return false; }
}
function stWsOnResponse(txt) {
  const m = txt.match(/requestID="(\d+)"[^>]*msgType="RESPONSE"/);
  if (!m) return;
  const cb = stWsPending[m[1]];
  if (cb) { delete stWsPending[m[1]]; try { cb(txt); } catch (e) {} }
}
function stWsSendKey(ip, key) {
  if (!stWsSendReq(ip, 'key', '<key state="press" sender="Gabbo">' + key + '</key>')) return false;
  setTimeout(() => { stWsSendReq(ip, 'key', '<key state="release" sender="Gabbo">' + key + '</key>'); }, 100);
  return true;
}
const stWsAux = {};
const spkLive = {};
const stWsAuxFail = {};
let stWsZoneIps = [];
let spkLiveT = null;
function liveParseNp(xml) {
  const a0 = xml.indexOf('<nowPlaying '); if (a0 === -1) return null;
  const head = xml.substring(a0, xml.indexOf('>', a0) + 1);
  const src = (head.match(/source="([^"]*)"/) || [])[1] || '';
  const ps = (xml.match(/<playStatus>([^<]*)<\/playStatus>/) || [])[1] || '';
  const tr = (xml.match(/<track>([^<]*)<\/track>/) || xml.match(/<stationName>([^<]*)<\/stationName>/) ||
              xml.match(/<itemName>([^<]*)<\/itemName>/) || [])[1] || '';
  return { source: src, state: (src === 'STANDBY') ? 'STOP_STATE' : ps, track: tr };
}
function liveParseZone(xml) {
  const z = xml.match(/<zone\b([^>]*?)(\/?)>/); if (!z) return null;
  const master = ((z[1].match(/master="([^"]*)"/) || [])[1] || '').replace(/:/g, '').toUpperCase();
  const members = [];
  if (!z[2]) { const re = /<member\b[^>]*>([0-9A-Fa-f:]{12,17})<\/member>/g; let m; while ((m = re.exec(xml))) members.push(m[1].replace(/:/g, '').toUpperCase()); }
  return { master, members };
}
function liveOnMsg(ip, txt) {
  if (!ip) return false;
  const L = spkLive[ip] || (spkLive[ip] = {});
  let changed = false;
  if (txt.indexOf('<nowPlaying ') !== -1) { const np = liveParseNp(txt); if (np) { L.np = np; changed = true; } }
  if (/<zone\b/.test(txt)) {
    const z = liveParseZone(txt);
    if (z) {
      const sp = allSpeakers.find(s => s.ip === ip);
      const own = sp ? (sp.mac || '').replace(/:/g, '').toUpperCase() : '';
      const old = L.zone;
      if (own && old && old.master === own) {
        old.members.forEach(m => {
          if (m === own || z.members.includes(m)) return;
          const ms = allSpeakers.find(s => (s.mac || '').replace(/:/g, '').toUpperCase() === m);
          const ML = ms && spkLive[ms.ip];
          if (ML && ML.zone && ML.zone.master === own) ML.zone = { master: '', members: [] };
        });
      }
      L.zone = z; L.zoneT = Date.now(); changed = true;
    }
  }
  if (changed) liveRefreshSoon();
  return changed;
}
const liveZoneAskT = {};
function liveZoneRecheck(ip) {
  if (liveZoneAskT[ip] && Date.now() - liveZoneAskT[ip] < 10000) return;
  liveZoneAskT[ip] = Date.now();
  try { stWsSendReq(ip, 'getZone', '', (r) => { if (r) liveOnMsg(ip, r); }); } catch (e) {}
}
function liveApply(r) {
  if (!r || !r.ip) return;
  const L = spkLive[r.ip]; if (!L) return;
  if (L.np) { r.source = L.np.source; r.state = L.np.state; r.track = L.np.track; }
  if (L.zone) {
    const own = (r.mac || '').replace(/:/g, '').toUpperCase();
    const espInZone = !!(r.isMaster || r.isSlave || (r.masterMac && r.masterMac.replace(/:/g, '').toUpperCase() !== own));
    if (!espInZone && L.zone.master) liveZoneRecheck(r.ip);
    if (L.zone.master && own && L.zone.master !== own) {
      const ms = allSpeakers.find(s => (s.mac || '').replace(/:/g, '').toUpperCase() === L.zone.master);
      const MZ = ms && spkLive[ms.ip] && spkLive[ms.ip].zone;
      if (MZ && (MZ.master !== L.zone.master || !MZ.members.includes(own))) L.zone = { master: '', members: [] };
    }
    const others = L.zone.members.filter(m => m !== own);
    if (L.zone.master && own && L.zone.master !== own) {
      r.isSlave = true; r.isMaster = false; r.masterMac = L.zone.master; r.slaves = '';
    } else if (L.zone.master && L.zone.master === own && others.length) {
      r.isMaster = true; r.isSlave = false; r.masterMac = own; r.slaves = others.join(',');
    } else {
      r.isMaster = false; r.isSlave = false; r.masterMac = ''; r.slaves = '';
    }
  }
}
function liveRebuildZones(list) {
  const gz = {};
  list.forEach(item => {
    const mac = (item.mac || '').replace(/:/g, '').toUpperCase();
    const mMac = (item.masterMac || '').replace(/:/g, '').toUpperCase();
    if (mMac && mac && mMac !== mac) gz[mac] = mMac;
    if (item.isMaster && item.slaves) item.slaves.split(',').forEach(sl => {
      const slMac = sl.replace(/:/g, '').toUpperCase();
      if (slMac && mac && slMac !== mac) gz[slMac] = mac;
    });
  });
  return gz;
}
function liveRefreshSoon() {
  clearTimeout(spkLiveT);
  spkLiveT = setTimeout(() => {
    if (!Array.isArray(networkRadar)) return;
    networkRadar.forEach(liveApply);
    globalZones = liveRebuildZones(networkRadar);
    updateDropdownNames();
    renderZoneList();
    try { renderSpeakersDataSettingsUI(); } catch (e) {}
  }, 150);
}
function stWsSyncAux(ips) {
  if (Array.isArray(ips)) stWsZoneIps = ips.slice();
  const want = new Set(stWsZoneIps);
  allSpeakers.forEach(s => { if (s.ip) want.add(s.ip); });
  Object.keys(stWsAux).forEach(ip => {
    if (!want.has(ip) || ip === stWs.ip) {
      const a = stWsAux[ip]; delete stWsAux[ip];
      if (!want.has(ip)) delete spkLive[ip];
      try { a.sock.onclose = null; a.sock.close(); } catch (e) {}
    }
  });
  want.forEach(ip => {
    if (!ip || ip === stWs.ip || stWsAux[ip]) return;
    if (stWsAuxFail[ip] && Date.now() - stWsAuxFail[ip] < 30000) return;
    let s;
    try { s = new WebSocket('ws://' + ip + ':8080', 'gabbo'); } catch (e) { return; }
    const a = { sock: s, ok: false };
    stWsAux[ip] = a;
    s.onopen = () => {
      a.ok = true; delete stWsAuxFail[ip];
      stWsSendReq(ip, 'nowPlaying', '', (r) => { if (r) liveOnMsg(ip, r); });
      stWsSendReq(ip, 'getZone', '', (r) => { if (r) liveOnMsg(ip, r); });
    };
    s.onerror = () => {};
    s.onclose = () => {
      if (stWsAux[ip] === a) delete stWsAux[ip];
      if (!a.ok) stWsAuxFail[ip] = Date.now();
      if (spkLive[ip] && ip !== stWs.ip) { delete spkLive[ip]; }
    };
    s.onmessage = (ev) => {
      const t = String(ev.data || '');
      if (t.indexOf('msgType="RESPONSE"') !== -1) { stWsOnResponse(t); return; }
      const v = t.match(/<volumeUpdated>[\s\S]*?<actualvolume>(\d+)<\/actualvolume>/);
      if (v) {
        const el = document.getElementById('vol-' + ip.replace(/\./g, '-'));
        if (el && activeSlider !== el.id && (Date.now() - lastVolTouchTime >= 1800)) { el.value = v[1]; paintVolumeSlider(el); }
      }
      if (t.indexOf('<updates') !== -1) liveOnMsg(ip, t);
    };
  });
}
window.liveOnMsg = liveOnMsg; window.liveApply = liveApply; window.liveRebuildZones = liveRebuildZones;
window.stWsSyncAux = stWsSyncAux; window.stWsSendKey = stWsSendKey; window.stWsSendReq = stWsSendReq;
function stWsOnMsg(txt) {
  if (txt.indexOf('msgType="RESPONSE"') !== -1) { stWsOnResponse(txt); return; }
  if (txt.indexOf('<updates') === -1) return;
  liveOnMsg(stWs.ip, txt);
  try { if (window.stWsOtherUpdates) window.stWsOtherUpdates(txt); } catch (e) {}
  const m = txt.match(/<volumeUpdated>[\s\S]*?<actualvolume>(\d+)<\/actualvolume>/);
  if (m) {
    const el = document.getElementById('vol-' + stWs.ip.replace(/\./g, '-'));
    if (el && activeSlider !== el.id && (Date.now() - lastVolTouchTime >= 1800)) { el.value = m[1]; paintVolumeSlider(el); }
  }
  let npXml = null;
  const a0 = txt.indexOf('<nowPlaying '), a1 = txt.indexOf('</nowPlaying>');
  if (txt.indexOf('<nowPlayingUpdated') !== -1 && a0 !== -1 && a1 > a0) {
    const np = txt.substring(a0, a1 + 13);
    if (!/source="(LOCAL_INTERNET_RADIO|UPNP|INTERNET_RADIO)"/.test(np)) npXml = np;
  }
  if (/nowPlayingUpdated|nowSelectionUpdated|zoneUpdated|presetsUpdated|sourcesUpdated|nameUpdated/.test(txt)) {
    clearTimeout(stWs.refreshT);
    if (npXml) stWs.lastNp = npXml;
    const useNp = npXml;
    stWs.refreshT = setTimeout(() => { if (!isToggling && !isSeeking) pollAll(false, useNp); }, useNp ? 60 : 150);
  }
}
function stWsSendVolume(ip, val) {
  return stWsSendReq(ip, 'volume', '<volume>' + val + '</volume>', null);
}
window.stWs = stWs; window.stWsEnsure = stWsEnsure; window.stWsSendVolume = stWsSendVolume;
let pollGen = 0, lastPollCycleMs = Date.now();
async function pollCycle(gen) {
if (gen === undefined) gen = ++pollGen;
if (gen !== pollGen) return;
lastPollCycleMs = Date.now();
stWsEnsure();
try {
  if (!isToggling) await Promise.race([pollAll(), new Promise(r => setTimeout(r, 7000))]);
} catch (e) {}
if (gen !== pollGen) return;
lastPollCycleMs = Date.now();
setTimeout(() => pollCycle(gen), stWs.ok ? 8000 : 2800);
}
setTimeout(pollCycle, 1500);
setInterval(() => { if (!document.hidden && Date.now() - lastPollCycleMs > 20000) pollCycle(); }, 5000);
setInterval(() => {
  if (document.hidden || !stWs.ok || !stWs.sock) return;
  const ip = stWs.ip, s0 = stWs.sock;
  stWsSendReq(ip, 'volume', '', (resp) => {
    if (resp === null && stWs.sock === s0) { stWsClose(); stWs.retry = 0; stWsEnsure(); }
  });
}, 15000);
const PAGE_FW = ")rawliteral" STPRO_VERSION R"rawliteral(";
setInterval(() => {
  if (document.hidden || isToggling || isSeeking) return;
  fetch('/api/sysinfo?t=' + Date.now()).then(r => r.json()).then(d => {
    const v = d && (d.version || d.firmware_version);
    const anyModal = Array.from(document.querySelectorAll('.settings-modal')).some(m => m.style.display === 'flex' || m.style.display === 'block');
    if (v && v !== PAGE_FW && !anyModal) location.reload();
  }).catch(() => {});
}, 60000);
window.stLiveDebug = () => ({
  page: PAGE_FW, main: stWs.ip + ' ok=' + stWs.ok,
  aux: Object.keys(stWsAux).map(ip => ip + ' ok=' + stWsAux[ip].ok + ' rs=' + (stWsAux[ip].sock ? stWsAux[ip].sock.readyState : '-')),
  live: JSON.parse(JSON.stringify(spkLive)), fail: JSON.parse(JSON.stringify(stWsAuxFail))
});
setInterval(() => {
  if (document.hidden) return;
  Object.keys(stWsAux).forEach(ip => {
    const a = stWsAux[ip]; if (!a || !a.ok) return;
    stWsSendReq(ip, 'volume', '', (resp) => {
      if (resp === null && stWsAux[ip] === a) {
        delete stWsAux[ip]; delete spkLive[ip];
        try { a.sock.onclose = null; a.sock.close(); } catch (e) {}
        stWsSyncAux();
      }
    });
  });
}, 20000);
let stHiddenAt = 0, stResumeT = null;
function stOnResume(why) {
  if (document.hidden) { stHiddenAt = Date.now(); return; }
  clearTimeout(stResumeT);
  stResumeT = setTimeout(() => {
    if (mobileReloadDue()) { location.reload(); return; }
    isToggling = false;
    isSeeking = false;
    const away = stHiddenAt ? Date.now() - stHiddenAt : 0;
    stHiddenAt = 0;
    if (away > 3000 || why === 'pageshow' || !stWs.ok) {
      stWsClose(); stWs.retry = 0;
      Object.keys(stWsAux).forEach(ip => { const a = stWsAux[ip]; delete stWsAux[ip]; delete spkLive[ip]; delete stWsAuxFail[ip];
        try { a.sock.onclose = null; a.sock.close(); } catch (e) {} });
    }
    stWsEnsure();
    stWsSyncAux();
    pollCycle();
    pollAll(true);
  }, 250);
}
window.stOnResume = stOnResume;
window.addEventListener('focus', () => stOnResume('focus'));
window.addEventListener('pageshow', () => stOnResume('pageshow'));
window.addEventListener('pagehide', () => { stHiddenAt = Date.now(); });
if (isMobileDevice()) window.addEventListener('blur', () => { if (!stHiddenAt) stHiddenAt = Date.now(); });
setInterval(() => {
if (isProgressBarEnabled && localTotTime > 0 && !isSeeking) {
  if (globalPlayState === "PLAY_STATE" && trackBaseTimestamp > 0) {
    let elapsedSec = Math.floor((Date.now() - trackBaseTimestamp) / 1000);
    let calcCur = trackBaseTime + elapsedSec;
    if (calcCur > localTotTime) calcCur = localTotTime;
    localCurTime = calcCur;
  }
  let progEl = document.getElementById('trackProgress');
  if (progEl) {
    progEl.value = localCurTime;
    document.getElementById('timeCurrent').innerText = formatTime(localCurTime);
    paintTimeSlider(progEl);
  }
}
}, 1000);
document.addEventListener('visibilitychange', () => stOnResume('visibility'));
setInterval(() => {
  let el = document.getElementById('btnManualText');
  if (el) {
    el.style.opacity = '0';
    setTimeout(() => {
      let isManual = el.innerText.includes('MANUAL') || el.innerText.includes('GUIDE');
      el.innerText = isManual ? '⚠️ IMPORTANT TO READ!' : '📖 USER MANUAL & GUIDE';
      el.style.opacity = '1';
    }, 200);
  }
}, 2200);
} catch(e) { console.error("Load Error:", e); }
};
function formatTime(secs) {
secs = parseInt(secs); if(isNaN(secs)) return "0:00";
let m = Math.floor(secs / 60); let s = secs % 60;
return m + ":" + (s < 10 ? "0" : "") + s;
}
function paintTimeSlider(el) {
let pct = (el.value / el.max) * 100; if(isNaN(pct)) pct = 0;
let barColor = (globalPlayState === "PAUSE_STATE") ? "#ffaa00" : "#0f0";
el.style.background = `linear-gradient(to right, ${barColor} ${pct}%, #222 ${pct}%)`;
}
function updatePlayPauseUI(state) {
const btn = document.getElementById('btnPlayPause');
if (!btn) return;
let isStandby = (state === "STANDBY" || globalSource === "STANDBY" || currentTrackName === "STANDBY" || currentTrackName === "STDBY");
if (isStandby) {
btn.style.color = "#444";
btn.style.textShadow = "none";
return;
}
if (state === "PAUSE_STATE" || state === "STOP_STATE") {
btn.style.color = "#ff4444";
btn.style.textShadow = "0 0 10px rgba(255, 68, 68, 0.4)";
} else if (state === "PLAY_STATE") {
btn.style.color = "#0f0";
btn.style.textShadow = "0 0 10px rgba(0, 255, 0, 0.3)";
} else {
btn.style.color = "#555";
btn.style.textShadow = "none";
}
}
function toggleRepeat() {
let next = 'REPEAT_ALL';
if(currentRepeat === 'REPEAT_ALL') next = 'REPEAT_ONE';
else if(currentRepeat === 'REPEAT_ONE') next = 'REPEAT_OFF';
sendBoseCommand('key', next); updateRepeatUI(next);
}
function updateRepeatUI(state) {
currentRepeat = state; let btn = document.getElementById('btnRepeat');
if(state === 'REPEAT_ALL') { btn.classList.add('active'); btn.innerText = 'R_ALL'; }
else if(state === 'REPEAT_ONE') { btn.classList.add('active'); btn.innerText = 'R_ONE'; }
else { btn.classList.remove('active'); btn.innerText = 'RPT'; }
}
async function pollAll(forceRedraw = false, wsNpText = null) {
const ip = getCurrentIP(); if (!ip) return;
try { if (typeof window.stWsEnsure === 'function') window.stWsEnsure(); } catch (e) {}
if (wsNpText && !(window.stWs && window.stWs.ip === ip)) wsNpText = null;
try {
let npText;
if (wsNpText) npText = wsNpText;
else { const npRes = await fetch(`bose.php?action=now_playing&ip=${ip}&t=${Date.now()}`); npText = await npRes.text(); }
const npXml = new DOMParser().parseFromString(npText, "text/xml");
let source = npXml.documentElement?.getAttribute("source") || npXml.querySelector("nowPlaying")?.getAttribute("source") || npXml.querySelector("ContentItem")?.getAttribute("source") || "";
globalSource = source;
let track = (npXml.querySelector("track")?.textContent || "").trim();
let station = (npXml.querySelector("stationName")?.textContent || "").trim();
let item = (npXml.querySelector("itemName")?.textContent || "").trim();
let album = (npXml.querySelector("album")?.textContent || "").trim();
let desc = (npXml.querySelector("description")?.textContent || "").trim();
let art = npXml.querySelector("art")?.textContent;
let playStatus = npXml.querySelector("playStatus")?.textContent || "";
{
  let pRev = (npXml.querySelector("presetsRev")?.textContent || "").trim();
  if (pRev !== "") {
    if (window._lastPresetsRev !== undefined && window._lastPresetsRev !== pRev) loadPresetsInfo(getCurrentIP(), getCurrentMac());
    window._lastPresetsRev = pRev;
  }
}
if (source === "STANDBY" || source === "INVALID_SOURCE") {
  globalPlayState = "STOP_STATE";
} else if (playStatus !== "") {
  globalPlayState = playStatus;
}
let repMode = npXml.querySelector("repeatSetting")?.textContent || "REPEAT_OFF";
let displayStation = station || item || (source !== "STANDBY" ? source : "");
let displayTrack = track || (displayStation ? "" : "STANDBY");
let displayArtist = npXml.querySelector("artist")?.textContent || "---";
isShuffle = npXml.querySelector("shuffleSetting")?.textContent === "SHUFFLE_ON";
let isStandby = (displayTrack === "STANDBY" || globalSource === "STANDBY");
if (isStandby) {
if (sleepRemainingSec > 0) {
sleepRemainingSec = 0;
updateSleepClock();
}
if (source === "STANDBY") { window._stbyStreak = (window._stbyIp === ip ? (window._stbyStreak || 0) : 0) + 1; window._stbyIp = ip; }
else { window._stbyStreak = 0; }
if (currentSlaves.length > 0 && source === "STANDBY" && window._stbyStreak >= 2) {
currentSlaves = [];
isSlave = false;
myCurrentMaster = "";
renderVolumes();
renderZoneList();
fetch(`bose.php?action=dissolve_zone&auto=1&ip=${ip}&t=${Date.now()}`);
}
} else { window._stbyStreak = 0; }
if (wsNpText) { pollNetworkRadar(); } else { await pollNetworkRadar(); }
const currentSpeaker = allSpeakers.find(s => s.ip === ip);
const currentMac = currentSpeaker && currentSpeaker.mac ? currentSpeaker.mac.replace(/:/g, '').toUpperCase() : "";
let newSlaves = [];
myCurrentMaster = "";
const myRadar = networkRadar.find(x => x.ip === ip || (currentMac && (x.mac || "").replace(/:/g, '').toUpperCase() === currentMac));
if (myRadar) {
myCurrentMaster = (myRadar.masterMac || "").replace(/:/g, '').toUpperCase();
if (myRadar.isMaster && myRadar.slaves) {
myRadar.slaves.split(',').forEach(slMac => {
let cleanSl = slMac.replace(/:/g, '').toUpperCase();
let spk = allSpeakers.find(s => (s.mac ? s.mac.replace(/:/g, '').toUpperCase() : "") === cleanSl || s.ip === cleanSl);
if (spk && !newSlaves.includes(spk.ip)) newSlaves.push(spk.ip);
});
}
}
let contentItemLoc = npXml.querySelector("ContentItem")?.getAttribute("location") || "";
currentActiveContextUri = "";
currentStationUrl = "";
if (contentItemLoc.indexOf("/playback/container/") !== -1) {
  let b64 = contentItemLoc.substring(contentItemLoc.indexOf("/playback/container/") + 20);
  try {
    currentActiveContextUri = atob(b64);
  } catch(e) {}
} else if (contentItemLoc.startsWith("http://") || contentItemLoc.startsWith("https://")) {
  currentStationUrl = contentItemLoc;
}
currentEspActivePreset = parseInt(npXml.querySelector("activePreset")?.textContent || "0") || 0;
if (!currentEspActivePreset && myRadar && myRadar.activePreset) {
  currentEspActivePreset = parseInt(myRadar.activePreset) || 0;
}
if (isStandby) {
  currentEspActivePreset = 0;
  currentActiveContextUri = "";
  currentStationUrl = "";
} else if (globalSource === "SPOTIFY" && currentActiveContextUri && currentEspActivePreset > 0) {
  let activePresetItem = presetsMap[currentEspActivePreset];
  if (activePresetItem && activePresetItem.uri && activePresetItem.uri.trim() !== currentActiveContextUri.trim()) {
    currentEspActivePreset = 0;
    if (lastClearedTrack !== (currentTrackName || "1")) {
      lastClearedTrack = (currentTrackName || "1");
      let ip = getCurrentIP();
      if (ip) fetch(`bose.php?action=clear_active_preset&ip=${encodeURIComponent(ip)}&t=${Date.now()}`).catch(()=>{});
    }
  }
}
isSlave = !!(myCurrentMaster && currentMac && myCurrentMaster.length >= 10 && myCurrentMaster !== currentMac);
if (!isSlave && currentMac && globalZones[currentMac] && globalZones[currentMac] !== currentMac) {
  isSlave = true;
  myCurrentMaster = globalZones[currentMac];
}
if (forceRedraw || JSON.stringify(newSlaves) !== JSON.stringify(currentSlaves) || document.getElementById('volumeContainer').innerHTML === '') {
currentSlaves = newSlaves; renderVolumes(); renderZoneList();
}
try { if (typeof window.stWsSyncAux === 'function') window.stWsSyncAux(isSlave ? [] : currentSlaves.slice()); } catch (e) {}
updateDropdownNames();
pollActualVolumes();
updateSourceButtonsUI(source);
if (isSlave) {
document.getElementById('npTrack').innerText = "🔒 MULTI SPEAKER";
document.getElementById('npArtist').innerText = "LOCKED TO MASTER NODE";
document.getElementById('npStation').style.display = 'none';
document.getElementById('npExtra').style.display = 'none';
document.getElementById('npTrack').style.color = "#ff4444";
document.getElementById('npArt').style.display = 'none';
document.getElementById('timeContainer').style.display = 'none';
document.getElementById('spt-menu').style.display = 'none';
document.getElementById('spt-section').style.display = 'none';
document.getElementById('btn-mis-listas').classList.remove('active');
closeSearchModal();
document.querySelectorAll('.control-ui, .spt-btn-tab').forEach(btn => { btn.disabled = true; });
document.getElementById('btnShuffle').classList.remove('active');
document.querySelectorAll('.grid-presets, .grid-sources, .playback-controls').forEach(el => { el.style.opacity = '0.22'; el.style.pointerEvents = 'none'; });
document.getElementById('zoneList').innerHTML = '<div style="color:#ff4444; text-align:center; padding: 10px; font-size: 12px; font-weight: bold;">NODE LOCKED</div>';
document.getElementById('volumeContainer').innerHTML = '';
currentSlaves = [];
} else {
document.querySelectorAll('.grid-presets, .grid-sources, .playback-controls').forEach(el => { el.style.opacity = '1'; el.style.pointerEvents = 'auto'; });
let isStandby = (displayTrack === "STANDBY" || globalSource === "STANDBY");
const btnPwr = document.getElementById('btnPower');
if (btnPwr) {
if (isStandby) {
btnPwr.style.color = '#555';
btnPwr.style.textShadow = 'none';
} else {
btnPwr.style.color = '#ff3333';
btnPwr.style.textShadow = '0 0 10px rgba(255, 51, 51, 0.75)';
}
}
const elStation = document.getElementById('npStation');
const elTrack = document.getElementById('npTrack');
const elArtist = document.getElementById('npArtist');
if (isStandby) {
elStation.innerText = "";
elStation.style.display = 'none';
elTrack.innerText = "STDBY";
elTrack.style.color = "#444"; elTrack.style.textShadow = "";
elArtist.innerText = "";
} else {
elStation.innerText = displayStation;
elStation.style.display = displayStation ? 'block' : 'none';
elTrack.innerText = displayTrack;
elArtist.innerText = displayArtist;
let radioNow = (source === "LOCAL_INTERNET_RADIO" || source === "TUNEIN" || source === "INTERNET_RADIO" || source === "RADIO" || source === "UPNP");
if (radioNow) {
  elStation.style.color = "#00aaff"; elStation.style.textShadow = "0 0 6px rgba(0,170,255,0.8)";
  elTrack.style.color = (globalPlayState === "PAUSE_STATE" ? "#ffaa00" : "#00ffcc"); elTrack.style.textShadow = "0 0 8px rgba(0,255,204,0.6)";
  elArtist.style.color = "#ffcc00"; elArtist.style.textShadow = "0 0 6px rgba(255,204,0,0.6)";
} else {
  elStation.style.color = "#0f0"; elStation.style.textShadow = "";
  elTrack.style.color = (globalPlayState === "PAUSE_STATE" ? "#ffaa00" : "#fff"); elTrack.style.textShadow = "";
  elArtist.style.color = "#888"; elArtist.style.textShadow = "";
}
}
let trackChanged = (displayTrack !== currentTrackName || displayStation !== currentStationName || contentItemLoc !== lastContentItemLoc || isStandby !== lastIsStandby);
lastContentItemLoc = contentItemLoc;
lastIsStandby = isStandby;
currentTrackName = displayTrack;
currentStationName = displayStation;
currentArtistName = displayArtist;
if (trackChanged || forceRedraw) {
  updateActivePresetDisplay();
}
let extraText = album;
if(desc && desc !== album) extraText = extraText ? extraText + " • " + desc : desc;
document.getElementById('npExtra').innerText = extraText;
document.getElementById('npExtra').style.display = extraText ? 'block' : 'none';
const img = document.getElementById('npArt');
img.src = art || ''; img.style.display = art ? 'block' : 'none';
document.getElementById('btnShuffle').classList.toggle('active', isShuffle);
updateRepeatUI(repMode);
updatePlayPauseUI(isStandby ? "STANDBY" : globalPlayState);
document.querySelectorAll('.control-ui, .spt-btn-tab').forEach(btn => { btn.disabled = false; });
let isRadio = (source === "LOCAL_INTERNET_RADIO" || source === "TUNEIN" || source === "INTERNET_RADIO" || source === "RADIO" || source === "UPNP" || (displayStation && !track));
let pBtn = document.getElementById('btnPrev');
let nBtn = document.getElementById('btnNext');
let sBtn = document.getElementById('btnShuffle');
let rBtn = document.getElementById('btnRepeat');
if (pBtn && nBtn && sBtn && rBtn) {
let isDim = isRadio || isStandby;
let op = isDim ? '0.15' : '1';
let pe = isDim ? 'none' : 'auto';
pBtn.style.opacity = op; pBtn.style.pointerEvents = pe;
nBtn.style.opacity = op; nBtn.style.pointerEvents = pe;
sBtn.style.opacity = op; sBtn.style.pointerEvents = pe;
rBtn.style.opacity = op; rBtn.style.pointerEvents = pe;
}
if (isProgressBarEnabled) {
let timeNode = npXml.querySelector("time");
let serverCur = timeNode ? (parseInt(timeNode.textContent) || 0) : 0;
let serverTot = timeNode ? (parseInt(timeNode.getAttribute("total")) || 0) : 0;
if (serverTot > 0) {
document.getElementById('timeContainer').style.display = 'flex';
localTotTime = serverTot;
if (!isSeeking) {
if (Math.abs(localCurTime - serverCur) > 2 || localCurTime === 0 || Math.abs(serverCur - trackBaseTime) > 2) {
localCurTime = serverCur;
trackBaseTime = serverCur;
trackBaseTimestamp = Date.now();
}
let progEl = document.getElementById('trackProgress');
if (progEl) {
progEl.max = localTotTime; progEl.value = localCurTime;
paintTimeSlider(progEl);
}
document.getElementById('timeCurrent').innerText = formatTime(localCurTime);
document.getElementById('timeTotal').innerText = formatTime(localTotTime);
}
} else {
document.getElementById('timeContainer').style.display = 'none';
localTotTime = 0;
localCurTime = 0;
trackBaseTime = 0;
trackBaseTimestamp = 0;
}
} else {
document.getElementById('timeContainer').style.display = 'none';
}
if (Date.now() - lastSleepCheck > 5000) {
lastSleepCheck = Date.now();
checkCurrentSpeakerSleep();
}
}
updateToolSpeakerStatus();
} catch(e) { console.error("Poll Error:", e); }
}
function getShortSourceTag(source) {
if (!source || source === "STANDBY" || source === "INVALID_SOURCE") return "ON";
const s = source.toUpperCase();
if (s.indexOf("SPOTIFY") !== -1) return "SPT";
if (s.indexOf("RADIO") !== -1 || s.indexOf("TUNEIN") !== -1 || s.indexOf("LOCAL_INTERNET_RADIO") !== -1 || s.indexOf("UPNP") !== -1) return "RAD";
if (s.indexOf("BLUETOOTH") !== -1 || s === "BT") return "BT";
if (s.indexOf("AUX") !== -1 || s.indexOf("STORED") !== -1 || s.indexOf("AIRPLAY") !== -1 || s.indexOf("PRODUCT") !== -1) return "AUX";
return "ON";
}

async function pollNetworkRadar() {
try {
const res = await fetch(`bose.php?action=get_network_radar&t=${Date.now()}`);
if (res.ok) {
const data = await res.json();
if (Array.isArray(data)) {
if (typeof window.liveApply === 'function') data.forEach(window.liveApply);
data.forEach(item => {
  if (!item.ip || item.isOffline) return;
  const mac = (item.mac || '').replace(/:/g, '').toUpperCase();
  let s = allSpeakers.find(x => mac && (x.mac || '').replace(/:/g, '').toUpperCase() === mac);
  const sel = document.getElementById('speakerSelect');
  if (s) {
    if (item.name && s.name !== item.name) s.name = item.name;
    if (s.ip !== item.ip && sel) {
      const opt = Array.from(sel.options).find(o => o.value === s.ip);
      const wasSel = sel.value === s.ip;
      s.ip = item.ip; if (opt) opt.value = item.ip; if (wasSel) sel.value = item.ip;
    }
    return;
  }
  if (allSpeakers.find(x => x.ip === item.ip)) return;
  const ns = { ip: item.ip, name: item.name || item.ip, mac: item.mac || '', isLiberated: false };
  allSpeakers.push(ns);
  allSpeakers.sort((a, b) => (a.name || '').localeCompare(b.name || '', undefined, { sensitivity: 'base' }));
  if (sel) {
    const cur = sel.value;
    Array.from(sel.options).forEach(o => { if (!o.value) o.remove(); });
    const opt = new Option(ns.name, ns.ip); opt.setAttribute('data-mac', ns.mac);
    const idx = allSpeakers.indexOf(ns);
    sel.add(opt, idx < sel.options.length ? idx : null);
    sel.value = cur || ns.ip;
  }
});
try { if (typeof window.stWsSyncAux === 'function') window.stWsSyncAux(); } catch (e) {}
let rSeenMacs = new Set();
let rSeenIps = new Set();
networkRadar = data.filter(item => {
  let cleanMac = (item.mac || "").replace(/:/g, '').toUpperCase();
  if (cleanMac && cleanMac !== "UNKNOWN") {
    if (rSeenMacs.has(cleanMac)) return false;
    rSeenMacs.add(cleanMac);
  }
  if (item.ip) {
    if (rSeenIps.has(item.ip)) return false;
    rSeenIps.add(item.ip);
  }
  return true;
});
networkRadar.sort((a, b) => (a.name || '').localeCompare(b.name || '', undefined, { sensitivity: 'base' }));
let newGlobalZones = {};
data.forEach(item => {
let mac = (item.mac || "").replace(/:/g, '').toUpperCase();
let mMac = (item.masterMac || "").replace(/:/g, '').toUpperCase();
if (mMac && mac && mMac !== mac) {
newGlobalZones[mac] = mMac;
}
if (item.isMaster && item.slaves) {
item.slaves.split(',').forEach(sl => {
let slMac = sl.replace(/:/g, '').toUpperCase();
if (slMac && mac && slMac !== mac) newGlobalZones[slMac] = mac;
});
}
});
globalZones = newGlobalZones;
updateDropdownNames();
renderZoneList();
renderSpeakersDataSettingsUI();
}
}
} catch(e) {
console.debug("Radar Poll Error:", e);
}
}

function updateDropdownNames() {
  const select = document.getElementById('speakerSelect');
  if (select) {
    Array.from(select.options).forEach(opt => {
      const s = allSpeakers.find(x => x.ip === opt.value);
      if (s) {
        const cleanMac = (s.mac || "").replace(/:/g, '').toUpperCase();
        const r = networkRadar.find(x => x.ip === s.ip || (cleanMac && (x.mac || "").replace(/:/g, '').toUpperCase() === cleanMac));
        opt.text = s.name;
      }
    });
  }
  updateNowPlayingAlarmBadge();
}

function updateNowPlayingAlarmBadge() {
  const badge = document.getElementById('npAlarmBadge');
  if (!badge) return;
  const currentIp = getCurrentIP();
  if (!currentIp) { badge.style.display = 'none'; return; }
  const curSpk = allSpeakers.find(x => x.ip === currentIp);
  const cleanMac = curSpk ? (curSpk.mac || "").replace(/:/g, '').toUpperCase() : "";
  const r = networkRadar.find(x => x.ip === currentIp || (cleanMac && (x.mac || "").replace(/:/g, '').toUpperCase() === cleanMac));
  if (!Object.keys(spkAlarmsMap || {}).length && Date.now() - spkAlarmsAskT > 30000) {
    spkAlarmsAskT = Date.now();
    fetch('get_config?t=' + Date.now()).then(x => x.json()).then(d => {
      if (d && d.spk_alarms && typeof d.spk_alarms === 'object' && Object.keys(d.spk_alarms).length) { spkAlarmsMap = d.spk_alarms; updateNowPlayingAlarmBadge(); }
    }).catch(() => {});
  }
  let al = spkAlarmFor(currentIp, cleanMac);
  if (al && !al.enabled && al.time === '07:00' && +al.preset === 1 && +al.volume === 25 && +al.mode === 3) al = null;
  if (!al && !(r && r.isAlarm)) { badge.style.display = 'none'; return; }
  let isAlarm = al ? !!al.enabled : true;
  if (alarmBadgeState.ip === currentIp && Date.now() - alarmBadgeState.t < 20000) {
    isAlarm = alarmBadgeState.on;
  }
  badge.style.display = 'block';
  badge.dataset.on = isAlarm ? '1' : '0';
  badge.style.opacity = isAlarm ? '1' : '0.3';
  badge.style.filter = isAlarm ? 'drop-shadow(0 0 4px #ffea00)' : 'grayscale(1)';
  const en = (currentLang === 'en');
  badge.title = isAlarm ? ('Alarm ON (hold/click to turn off)')
                        : ('Alarm OFF (hold/click to turn on)');
}
var spkAlarmsMap = {};
var spkAlarmsAskT = 0;
function spkAlarmFor(ip, mac) {
  if (!spkAlarmsMap || typeof spkAlarmsMap !== 'object') return null;
  if (ip && spkAlarmsMap[ip]) return spkAlarmsMap[ip];
  const m = (mac || '').replace(/:/g, '').toUpperCase();
  if (!m) return null;
  for (const k in spkAlarmsMap) {
    const a = spkAlarmsMap[k];
    if (a && (String(a.mac || '').replace(/:/g, '').toUpperCase() === m || k === 'MAC_' + m)) return a;
  }
  return null;
}
function spkAlarmRemember(ip, mac, on, tVal, pVal, vVal, mVal) {
  const a = spkAlarmFor(ip, mac);
  if (a) { a.enabled = on; if (tVal) a.time = tVal; }
  else spkAlarmsMap[ip] = { enabled: on, time: tVal, preset: pVal, volume: vVal, mode: mVal, mac: mac || '' };
}
var alarmBadgeState = { ip: '', on: false, t: 0 };
var alarmUiIp = '';
var alarmBadgeTimer = null, alarmBadgeHeld = false, alarmBadgeTouch = false, alarmBadgeY = 0, alarmBadgeBusy = false, alarmHintT = null;
function alarmBadgeHint(txt, color) {
  const h = document.getElementById('npAlarmHint'); if (!h) return;
  h.innerText = txt; h.style.color = color || '#ffaa00'; h.style.display = 'block';
  clearTimeout(alarmHintT); alarmHintT = setTimeout(() => { h.style.display = 'none'; }, 2500);
}
function alarmBadgeTouchStart(e) {
  alarmBadgeTouch = true; alarmBadgeHeld = false;
  alarmBadgeY = (e.touches && e.touches[0]) ? e.touches[0].clientY : 0;
  const b = document.getElementById('npAlarmBadge');
  if (b) { b.style.transform = 'scale(1.35)'; b.style.boxShadow = '0 0 0 2px #ffaa00'; }
  clearTimeout(alarmBadgeTimer);
  alarmBadgeTimer = setTimeout(() => {
    alarmBadgeHeld = true; alarmBadgeCancel();
    if (navigator.vibrate) { try { navigator.vibrate([60, 40, 60]); } catch (x) {} }
    alarmToggleFromBadge();
  }, 950);
}
function alarmBadgeCancel() {
  clearTimeout(alarmBadgeTimer); alarmBadgeTimer = null;
  const b = document.getElementById('npAlarmBadge');
  if (b) { b.style.transform = ''; b.style.boxShadow = ''; }
}
function alarmBadgeTouchMove(e) {
  if (e.touches && e.touches[0] && Math.abs(e.touches[0].clientY - alarmBadgeY) > 12) alarmBadgeCancel();
}
function alarmBadgeTouchEnd(e) {
  const wasHeld = alarmBadgeHeld;
  alarmBadgeCancel();
  if (!wasHeld) {
    const on = (document.getElementById('npAlarmBadge') || {}).dataset?.on === '1';
    const en = (currentLang === 'en');
    alarmBadgeHint(on ? ('HOLD TO TURN OFF') : ('HOLD TO TURN ON'));
  }
}
function alarmBadgeClick(e) {
  e.preventDefault(); e.stopPropagation();
  if (alarmBadgeTouch) { alarmBadgeTouch = false; return; }
  alarmToggleFromBadge();
}
async function alarmToggleFromBadge() {
  if (alarmBadgeBusy) return;
  const ip = getCurrentIP(); if (!ip) return;
  const en = (currentLang === 'en');
  const b = document.getElementById('npAlarmBadge');
  const turnOn = !(b && b.dataset.on === '1');
  alarmBadgeBusy = true;
  try {
    const d = await (await fetch(`get_config?speaker=${encodeURIComponent(ip)}&t=${Date.now()}`)).json();
    const tVal = d.alarm_time || "07:00", pVal = d.alarm_preset || 1, vVal = d.alarm_volume || 25, mVal = d.alarm_mode || 3;
    const ao = (d.alarm_auto_off === undefined || d.alarm_auto_off === null) ? 30 : d.alarm_auto_off;
    const sp = allSpeakers.find(x => x.ip === ip);
    const res = await fetch(`save_alarm?enabled=${turnOn ? 1 : 0}&time=${encodeURIComponent(tVal)}&preset=${pVal}&volume=${vVal}&speaker=${encodeURIComponent(ip)}&mode=${mVal}&mac=${encodeURIComponent(sp ? (sp.mac || '') : '')}&auto_off=${ao}&t=${Date.now()}`);
    if (!res.ok) throw new Error('HTTP ' + res.status);
    alarmBadgeState = { ip, on: turnOn, t: Date.now() };
    spkAlarmRemember(ip, sp ? sp.mac : '', turnOn, tVal, pVal, vVal, mVal);
    if (sp) sp.isAlarm = turnOn;
    const r = (networkRadar || []).find(x => x.ip === ip); if (r) r.isAlarm = turnOn;
    alarmUiIp = ip;
    updateAlarmUIState(turnOn, tVal, mVal);
    const modeText = (mVal == 1) ? t('MODE_ONCE') : (mVal == 2) ? t('MODE_WEEKDAYS') : t('MODE_DAILY');
    alarmBadgeHint(turnOn ? (('ON ') + tVal + ' · ' + modeText) : ('ALARM OFF'), turnOn ? '#ffea00' : '#888');
  } catch (x) {
    alarmBadgeHint('ERROR, TRY AGAIN', '#ff4444');
  }
  alarmBadgeBusy = false;
}
function renderVolumes() {
const container = document.getElementById('volumeContainer');
const masterIP = getCurrentIP(); let html = '';
const existingValues = {};
container.querySelectorAll("input[type=range]").forEach(inp => {
if (inp.id && inp.value !== undefined) existingValues[inp.id] = inp.value;
});
if(currentSlaves.length > 0) {
const grpVal = existingValues['vol-grp'] !== undefined ? existingValues['vol-grp'] : 0;
html += `<div class="vol-label vol-label-group">${'GROUP VOLUME'}</div><div class="vol-row"><div class="vol-slider-wrap"><button type="button" class="vol-step-btn" onclick="stepVol('vol-grp', -5)">-</button><input type="range" id="vol-grp" min="0" max="100" value="${grpVal}" onmousedown="activeSlider='vol-grp'; lastVolTouchTime=Date.now()" ontouchstart="activeSlider='vol-grp'; lastVolTouchTime=Date.now(); volTouchStart(this)" onmouseup="activeSlider=null; lastVolTouchTime=Date.now()" ontouchend="activeSlider=null; lastVolTouchTime=Date.now(); volTouchEnd(this)" ontouchcancel="activeSlider=null; volTouchEnd(this)" oninput="handleVolInput('vol-grp', this.value, true)" onchange="if (volTouchAllowsCommit(this)) setGroupVol(this.value)"><button type="button" class="vol-step-btn" onclick="stepVol('vol-grp', 5)">+</button></div></div>`;
}
[masterIP, ...currentSlaves].forEach(tIP => {
const s = allSpeakers.find(x => x.ip === tIP);
const id = 'vol-' + tIP.replace(/\./g, '-');
const spkVal = existingValues[id] !== undefined ? existingValues[id] : 0;
html += `<div class="vol-label">${s ? s.name : 'Speaker'}</div><div class="vol-row"><div class="vol-slider-wrap"><button type="button" class="vol-step-btn" onclick="stepVol('${id}', -5, '${tIP}', '${s ? s.mac : ''}')">-</button><input type="range" id="${id}" min="0" max="100" value="${spkVal}" onmousedown="activeSlider='${id}'; lastVolTouchTime=Date.now()" ontouchstart="activeSlider='${id}'; lastVolTouchTime=Date.now(); volTouchStart(this)" onmouseup="activeSlider=null; lastVolTouchTime=Date.now()" ontouchend="activeSlider=null; lastVolTouchTime=Date.now(); volTouchEnd(this)" ontouchcancel="activeSlider=null; volTouchEnd(this)" oninput="handleVolInput('${id}', this.value, false, '${tIP}', '${s ? s.mac : ''}')" onchange="if (volTouchAllowsCommit(this)) sendBoseCommand('volume', this.value, '${tIP}', '${s ? s.mac : ''}')"><button type="button" class="vol-step-btn" onclick="stepVol('${id}', 5, '${tIP}', '${s ? s.mac : ''}')">+</button></div></div>`;
});
container.innerHTML = html;
container.querySelectorAll("input[type=range]").forEach(inp => paintVolumeSlider(inp));
}
function paintVolumeSlider(el) { el.style.background = `linear-gradient(to right, #0f0 ${el.value}%, #222 ${el.value}%)`; }
function setGroupVol(val) {
lastVolTouchTime = Date.now();
const masterIP = getCurrentIP();
[masterIP, ...currentSlaves].forEach(ip => {
const s = allSpeakers.find(x => x.ip === ip);
sendBoseCommand('volume', val, ip, s ? s.mac : '');
});
}
async function pollActualVolumes() {
if (Date.now() - lastVolTouchTime < 1800) return;
const masterIP = getCurrentIP(); const ips = [masterIP, ...currentSlaves];
for (const tIP of ips) {
try {
const id = 'vol-' + tIP.replace(/\./g, '-');
const res = await fetch(`bose.php?action=get_volume&ip=${tIP}&t=${Date.now()}`);
const xmlText = await res.text();
if (!xmlText.includes("actualvolume")) continue;
const vol = new DOMParser().parseFromString(xmlText, "text/xml").querySelector("actualvolume")?.textContent;
const el = document.getElementById(id);
if (el && vol && activeSlider !== id && (Date.now() - lastVolTouchTime >= 1800)) {
el.value = vol; paintVolumeSlider(el);
if(tIP === masterIP && document.getElementById('vol-grp') && activeSlider !== 'vol-grp') {
document.getElementById('vol-grp').value = vol;
paintVolumeSlider(document.getElementById('vol-grp'));
}
}
} catch(e) {}
}
}
function updateLinkNodeVisibility() {
const mode = localStorage.getItem('st_link_node_mode') || 'auto';
const sel = document.getElementById('cfg_link_node_mode');
if (sel) sel.value = mode;
const zoneBox = document.getElementById('zoneContainer');
if (!zoneBox) return;
if (mode === 'hide') {
zoneBox.style.display = 'none';
} else if (mode === 'show') {
zoneBox.style.display = 'block';
} else {
zoneBox.style.display = (allSpeakers && allSpeakers.length > 1) ? 'block' : 'none';
}
}
function changeLinkNodeDisplayMode(val) {
localStorage.setItem('st_link_node_mode', val);
updateLinkNodeVisibility();
}

let isTouchInteraction = false;
let zoneHoldTimer = null;
let zoneHoldTriggered = false;
let zoneTouchStartY = 0;

function startZoneHold(sIP, isMember, el) {
  isTouchInteraction = true;
  zoneHoldTriggered = false;
  if (zoneHoldTimer) clearTimeout(zoneHoldTimer);
  if (el) el.classList.add(isMember ? 'holding-unlink' : 'holding');
  zoneHoldTimer = setTimeout(() => {
    zoneHoldTriggered = true;
    if (el) el.classList.remove('holding', 'holding-unlink');
    if (navigator.vibrate) {
      try { navigator.vibrate([60, 40, 60]); } catch(e) {}
    }
    toggleSlave(sIP, isMember);
  }, 950);
}

function cancelZoneHold(el) {
  if (zoneHoldTimer) {
    clearTimeout(zoneHoldTimer);
    zoneHoldTimer = null;
  }
  if (el) el.classList.remove('holding', 'holding-unlink');
}

function handleZoneTouchMove(e, el) {
  if (e.touches && e.touches.length > 0) {
    const dy = Math.abs(e.touches[0].clientY - zoneTouchStartY);
    if (dy > 12) {
      cancelZoneHold(el);
    }
  }
}

function handleZoneClick(e, sIP, isMember, el) {
  e.preventDefault();
  if (isTouchInteraction) {
    isTouchInteraction = false;
    if (zoneHoldTriggered) {
      zoneHoldTriggered = false;
      return;
    }
    cancelZoneHold(el);
    const hint = el.querySelector('.zone-hold-hint');
    if (hint) {
      hint.innerText = isMember
        ? ("HOLD 1s TO LEAVE")
        : ("HOLD 1s");
      hint.style.opacity = "1";
      setTimeout(() => {
        hint.style.opacity = "0";
        setTimeout(() => { if (hint) hint.innerText = ""; }, 300);
      }, 1200);
    }
    return;
  }
  toggleSlave(sIP, isMember);
}

function renderZoneList() {
if (isToggling) return;
updateLinkNodeVisibility();
const list = document.getElementById('zoneList');
if (!list) return;

if (isSlave) {
  list.innerHTML = '<div style="color:#ff4444; text-align:center; padding: 10px; font-size: 12px; font-weight: bold;">NODE LOCKED</div>';
  return;
}

const ip = getCurrentIP();
const currentSpeaker = allSpeakers.find(s => s.ip === ip);
const currentMac = currentSpeaker && currentSpeaker.mac ? currentSpeaker.mac.replace(/:/g, '').toUpperCase() : "";
let newHtml = '';
let renderedMacs = new Set();
let renderedIps = new Set();
const playingTitle = "Now playing";

allSpeakers.forEach(s => {
  if (s.ip === ip) return;
  const smac = s.mac ? s.mac.replace(/:/g, '').toUpperCase() : "";
  if (smac && smac !== "UNKNOWN" && renderedMacs.has(smac)) return;
  if (s.ip && renderedIps.has(s.ip)) return;
  if (smac && smac !== "UNKNOWN") renderedMacs.add(smac);
  if (s.ip) renderedIps.add(s.ip);

  const isMember = currentSlaves.includes(s.ip);
  const r = networkRadar.find(x => x.ip === s.ip || (smac && (x.mac || "").replace(/:/g, '').toUpperCase() === smac));

  let isBusyMaster = false;
  if (smac && smac !== currentMac) {
    if (r && r.isMaster) {
      isBusyMaster = true;
    } else if (Object.values(globalZones).some(m => m === smac)) {
      isBusyMaster = true;
    }
  }

  let isBusySlave = false;
  if (!isBusyMaster && !isMember) {
    let masterOfThis = (r && r.masterMac) ? r.masterMac.replace(/:/g, '').toUpperCase() : (globalZones[smac] || "");
    if (r && r.isSlave && r.masterMac !== currentMac) {
      isBusySlave = true;
    } else if (masterOfThis && masterOfThis !== smac && masterOfThis !== currentMac && masterOfThis !== myCurrentMaster) {
      isBusySlave = true;
    }
  }

  if (isBusyMaster) {
    newHtml += `<div class="zone-item control-ui" style="opacity:0.65; cursor:not-allowed;">`
             + `<span style="color:#ffa500; font-size:14px;">📡</span> ${escHtml(s.name)}`
             + `<div style="margin-left:auto; display:flex; align-items:center;">`
             + speakerSourceDotHtml(r, 'spotify')
             + `</div>`
             + `</div>`;
  } else if (isBusySlave) {
    newHtml += `<div class="zone-item control-ui" style="opacity:0.5; cursor:not-allowed;">`
             + `<span style="color:#ff4444; font-size:14px;">🔒</span> ${escHtml(s.name)}`
             + `<div style="margin-left:auto; display:flex; align-items:center;">`
             + speakerSourceDotHtml(r, 'spotify')
             + `</div>`
             + `</div>`;
  } else {
    const isStandalonePlaying = !isMember && r && (r.state === 'PLAY_STATE' || r.state === 'BUFFERING_STATE') && r.source !== 'STANDBY' && r.source !== 'INVALID_SOURCE';
    const activeGlowStyle = isStandalonePlaying ? 'border-color:#007730; box-shadow:0 0 8px rgba(0,255,102,0.22);' : '';
    newHtml += `<div class="zone-item control-ui${isMember ? ' active' : ''}" style="${activeGlowStyle}" `
             + `ontouchstart="isTouchInteraction = true; zoneTouchStartY = event.touches[0].clientY; startZoneHold('${s.ip}', ${isMember}, this)" `
             + `ontouchend="cancelZoneHold(this)" `
             + `ontouchcancel="cancelZoneHold(this)" `
             + `ontouchmove="handleZoneTouchMove(event, this)" `
             + `oncontextmenu="event.preventDefault(); return false;" `
             + `onclick="handleZoneClick(event, '${s.ip}', ${isMember}, this)">`
             + `<span>${isMember ? '✓' : '+'}</span> ${escHtml(s.name)}`
             + `<div style="margin-left:auto; display:flex; align-items:center; gap:8px;">`
             + `<div class="zone-hold-hint" style="font-size:9px; color:#ffaa00; letter-spacing:1px; font-weight:bold; opacity:0; transition:opacity 0.25s;"></div>`
             + (isStandalonePlaying ? speakerSourceDotHtml(r) : '')
             + `</div>`
             + `</div>`;
  }
});

list.innerHTML = newHtml;
}
async function toggleSlave(sIP, isMember) {
if(isToggling) return;
const masterIP = getCurrentIP();
let master = allSpeakers.find(x => x.ip === masterIP);
let slave  = allSpeakers.find(x => x.ip === sIP);
let mMac = master && master.mac ? master.mac.replace(/:/g, '').toUpperCase() : "";
let sMac = slave && slave.mac ? slave.mac.replace(/:/g, '').toUpperCase() : "";
let command = isMember ? "REMOVE" : (currentSlaves.length === 0 ? "CREATE" : "ADD");
const payload = `${mMac}|${sIP}|${sMac}|${command}`;
if (isMember) currentSlaves = currentSlaves.filter(x => x !== sIP);
else if (!currentSlaves.includes(sIP)) currentSlaves.push(sIP);
renderVolumes(); renderZoneList();
isToggling = true;
try {
  await fetch(`bose.php?action=update_zone&val=${encodeURIComponent(payload)}&ip=${masterIP}&t=${Date.now()}`);
} catch (e) { console.error("Zone Error:", e); }
isToggling = false;
pollAll(true);
}
function toggleShuffle() {
isShuffle = !isShuffle;
document.getElementById('btnShuffle').classList.toggle('active', isShuffle);
const keyCmd = isShuffle ? 'SHUFFLE_ON' : 'SHUFFLE_OFF';
sendBoseCommand('key', keyCmd);
}
function togglePowerUI() {
const ip = getCurrentIP();
const wasInZone = (currentSlaves.length > 0 || isSlave);
if (sleepRemainingSec > 0) {
  sleepRemainingSec = 0;
  updateSleepClock();
  sendBoseCommand('sleep', 0, ip);
}
if (currentSlaves.length > 0 || isSlave) {
currentSlaves = [];
isSlave = false;
renderVolumes();
renderZoneList();
}
const btn = document.getElementById('btnPower');
if (btn) {
  let isCurrentlyOn = (btn.style.color === "rgb(255, 51, 51)" || btn.style.color === "#ff3333");
  btn.style.color = isCurrentlyOn ? "#555" : "#ff3333";
  btn.style.textShadow = isCurrentlyOn ? "none" : "0 0 10px rgba(255, 51, 51, 0.75)";
}
try {
  if (!wasInZone && typeof window.stWsSendKey === 'function' && window.stWsSendKey(ip, 'POWER')) {
    fetch(`bose.php?action=key_note&val=POWER&ip=${ip}&t=${Date.now()}`).catch(() => {});
    return;
  }
} catch (e) {}
sendBoseCommand('key', 'POWER');
}
function sendBoseCommand(action, val, targetIP = null, targetMac = null, spotSrc = "") {
const ip = targetIP || getCurrentIP();
try { if (action === 'volume' && typeof window.stWsSendVolume === 'function' && window.stWsSendVolume(ip, val)) return; } catch (e) {}
try {
  if (action === 'key' && val !== 'POWER' && val !== 'BLUETOOTH' && val !== 'AUX_INPUT' &&
      typeof window.stWsSendKey === 'function' && window.stWsSendKey(ip, val)) {
    fetch(`bose.php?action=key_note&val=${val}&ip=${ip}&t=${Date.now()}`).catch(() => {});
    return;
  }
} catch (e) {}
let url = `bose.php?action=${action}&val=${val}&ip=${ip}&t=${Date.now()}`;
if(targetMac) url += `&id=${targetMac}`;
if(spotSrc) url += `&src=${spotSrc}`;
fetch(url).then(() => {
setTimeout(() => pollAll(false), 300);
setTimeout(() => pollAll(false), 1200);
}).catch(e => console.error("CMD Error:", e));
}
let pendingSource = null;
let pendingSourceTimer = null;

function setPendingSource(src) {
  pendingSource = src;
  if (pendingSourceTimer) clearTimeout(pendingSourceTimer);
  pendingSourceTimer = setTimeout(() => {
    pendingSource = null;
    updateSourceButtonsUI();
  }, 3500);
  updateSourceButtonsUI();
}

function onBtClick() {
  closeSptMenu();
  setPendingSource('bt');
  sendBoseCommand('key', 'BLUETOOTH');
}

function onAuxClick() {
  closeSptMenu();
  setPendingSource('aux');
  sendBoseCommand('key', 'AUX_INPUT');
}

function isSptMenuOpen() {
  let menu = document.getElementById('spt-menu');
  let sec = document.getElementById('spt-section');
  let search = document.getElementById('searchModal');
  let isMenuVisible = (menu && (menu.style.display === 'flex' || menu.style.display === 'block'));
  let isSecVisible = (sec && (sec.style.display === 'block' || sec.style.display === 'flex'));
  let isSearchVisible = (search && (search.style.display === 'flex' || search.style.display === 'block'));
  return !!(isMenuVisible || isSecVisible || isSearchVisible);
}

function updateSourceButtonsUI(newSource = null) {
  if (newSource !== null) {
    globalSource = newSource;
  }
  const sSpt = document.getElementById('src_spt');
  const sRad = document.getElementById('src_rad');
  const sBt  = document.getElementById('src_bt');
  const sAux = document.getElementById('src_aux');
  if (!sSpt || !sRad || !sBt || !sAux) return;

  if (isSlave) {
    sSpt.classList.remove('active-spt');
    sRad.classList.remove('active-rad');
    sBt.classList.remove('active-bt');
    sAux.classList.remove('active-aux');
    return;
  }

  let src = (globalSource || "").toUpperCase();
  let tag = getShortSourceTag(src);
  let isSptPlaying = (tag === "SPT");
  let isRadio = (tag === "RAD");
  let isBtPlaying = (tag === "BT");
  let isAuxPlaying = (tag === "AUX");

  if (pendingSource === 'bt' && isBtPlaying) pendingSource = null;
  if (pendingSource === 'aux' && isAuxPlaying) pendingSource = null;
  if (pendingSource === 'rad' && isRadio) pendingSource = null;
  if (pendingSource === 'spt' && isSptPlaying) pendingSource = null;

  let sptActive = isSptPlaying || isSptMenuOpen() || (pendingSource === 'spt');
  let radModal = document.getElementById('radioModal');
  let isRadModalOpen = (radModal && radModal.style.display === 'flex');
  let radActive = isRadio || isRadModalOpen || (pendingSource === 'rad');
  let btActive  = isBtPlaying || (pendingSource === 'bt');
  let auxActive = isAuxPlaying || (pendingSource === 'aux');

  if (pendingSource === 'bt') {
    auxActive = false;
    radActive = isRadModalOpen;
  } else if (pendingSource === 'aux') {
    btActive = false;
    radActive = isRadModalOpen;
  } else if (pendingSource === 'rad') {
    btActive = false;
    auxActive = false;
  } else if (pendingSource === 'spt') {
    btActive = false;
    auxActive = false;
    radActive = isRadModalOpen;
  }

  if (sptActive) sSpt.classList.add('active-spt'); else sSpt.classList.remove('active-spt');
  if (radActive) sRad.classList.add('active-rad'); else sRad.classList.remove('active-rad');
  if (btActive)  sBt.classList.add('active-bt');   else sBt.classList.remove('active-bt');
  if (auxActive) sAux.classList.add('active-aux'); else sAux.classList.remove('active-aux');
}

function selectSourceUI(src) {
  if (src === 'bt' || src === 'aux') {
    setPendingSource(src);
  } else {
    pendingSource = null;
    updateSourceButtonsUI();
  }
}

function toggleSptMenu() {
  if (isSptMenuOpen()) {
    closeSptMenu();
  } else {
    const menu = document.getElementById('spt-menu');
    if (menu) menu.style.display = 'flex';
    const sec = document.getElementById('spt-section');
    if (sec) sec.style.display = 'none';
    const btnML = document.getElementById('btn-mis-listas');
    if (btnML) btnML.classList.remove('active');
    updateSourceButtonsUI();
  }
}
let mySptOffset = 0;
function toggleMyPlaylists() {
const section = document.getElementById('spt-section');
const btn = document.getElementById('btn-mis-listas');
if (btn.classList.contains('active')) {
section.style.display = 'none'; btn.classList.remove('active');
} else {
section.style.display = 'block'; btn.classList.add('active');
if (document.getElementById('spt-container').innerHTML === '') loadMyPlaylists(0, true);
}
updateSourceButtonsUI();
}
function loadMyPlaylists(step = 0, forceReload = false) {
let nextOffset = forceReload ? 0 : (mySptOffset + step);
if (nextOffset < 0) nextOffset = 0;
const container = document.getElementById('spt-container');
container.innerHTML = `<div style="color: #0f0; grid-column: span 2; text-align: center; padding: 10px;">${'LOADING...'}</div>`;
fetch(`spotify_api.php?limit=2&offset=${nextOffset}`).then(res => res.json()).then(data => {
if(data.error) { container.innerHTML = `<div style="color: #ff4444; grid-column: span 2; text-align: center;">[ERR: ${escHtml(typeof data.error === 'object' ? (data.error.message || data.error.status) : data.error)}]</div>`; return; }
if(!data.items || data.items.length === 0) {
if (nextOffset > 0) {
container.innerHTML = `<div style="color: #88bbdd; grid-column: span 2; text-align: center; padding: 10px; font-size:11px;">${'[ END OF YOUR PLAYLISTS ]'}</div>`;
setTimeout(() => loadMyPlaylists(0), 1200);
return;
}
container.innerHTML = `<div style="color: #555; grid-column: span 2; text-align: center;">${'NO PLAYLISTS'}</div>`;
return;
}
mySptOffset = nextOffset;
container.innerHTML = '';
data.items.forEach(pl => {
let imgUrl = pl.images && pl.images.length > 0 ? pl.images[0].url : '';
let ownerName = pl.owner ? (pl.owner.display_name || pl.owner.id || '') : '';
let isOwn = (typeof currentSpotUser !== 'undefined' && currentSpotUser && pl.owner && pl.owner.id === currentSpotUser);
let safeOwner = escHtml(ownerName);
let ownerLabel = isOwn ? ('👤 Created by you') : (ownerName ? (`📂 By: ${safeOwner}`) : '');
let safePlName = escHtml(pl.name);
let sentTxt = '>>> SENT <<<';
container.innerHTML += `<div class="spt-card">${imgUrl ? `<img src="${escHtml(imgUrl)}" alt="${safePlName}">` : '<div class="spt-placeholder">🎵</div>'}<p title="${safePlName}">${safePlName}</p><span class="spt-owner">${ownerLabel}</span><button class="control-ui" onclick="this.innerText='${sentTxt}'; this.style.color='#00ffcc'; playSpotifyUri('${escJsArg(pl.uri)}')">▶ PLAY</button></div>`;
});
}).catch(e => { container.innerHTML = '<div style="color: #ff4444; grid-column: span 2; text-align: center;">[TIMEOUT]</div>'; });
}
let searchOffset = 0; let currentQuery = ''; let currentPlaylistId = ''; let playlistOffset = 0;
function openSearchModal() {
document.getElementById('searchModal').style.display = 'flex';
document.getElementById('btn-buscar').classList.add('active');
document.getElementById('btn-mis-listas').classList.remove('active');
document.getElementById('spt-section').style.display = 'none';
setTimeout(() => document.getElementById('searchInput').focus(), 100);
if(typeof updateSourceButtonsUI === 'function') updateSourceButtonsUI();
}
function closeSearchModal() {
document.getElementById('searchModal').style.display = 'none';
document.getElementById('btn-buscar').classList.remove('active');
if(typeof updateSourceButtonsUI === 'function') updateSourceButtonsUI();
}
let searchTracksAccumulator = [];
function performSearch(isNew = false) {
if(isNew) { searchOffset = 0; searchTracksAccumulator = []; currentQuery = document.getElementById('searchInput').value.trim(); }
else { searchOffset += 10; }
if(!currentQuery) return;
const container = document.getElementById('searchResults');
const btnLoadMore = document.getElementById('btnLoadMoreSearch');
if(isNew) { container.innerHTML = `<div style="color: #0f0; text-align: center; padding: 20px;">${'SEARCHING...'}</div>`; btnLoadMore.style.display = 'none'; }
fetch(`spotify_api.php?search=${encodeURIComponent(currentQuery)}&offset=${searchOffset}`).then(res => res.json()).then(data => {
if(data.error) {
  let errTxt = (typeof data.error === 'string') ? data.error : (data.error.message || JSON.stringify(data.error));
  container.innerHTML = `<div style="color: #ff4444; text-align: center; font-size:11px; padding: 12px; border: 1px solid #ff4444; border-radius: 4px; background: #200505;">⚠️ ${errTxt}</div>`;
  return;
}
if(isNew) container.innerHTML = '';
btnLoadMore.innerText = "⬇ LOAD MORE";
let items = [];
if(data.tracks && data.tracks.items) {
  items = items.concat(data.tracks.items);
  searchTracksAccumulator = searchTracksAccumulator.concat(data.tracks.items);
}
if(data.playlists && data.playlists.items) items = items.concat(data.playlists.items);
if(items.length === 0 && isNew) { container.innerHTML = `<div style="color: #555; text-align: center;">${'[ NO RESULTS ]'}</div>`; return; }
items.forEach((item, idx) => {
if(!item) return;
let isTrack = item.type === 'track';
let title = item.name || ('Unknown');
let variousTxt = 'Various';
let userTxt = 'User';
let subtitle = escHtml(isTrack ? '🎵 ' + (item.artists ? item.artists.map(a=>a.name).join(', ') : variousTxt) : '📂 Playlist • ' + (item.owner ? item.owner.display_name : userTxt));
let imgUrl = isTrack ? (item.album?.images?.[0]?.url || '') : (item.images?.[0]?.url || '');
let targetUri = item.uri;
if (isTrack) {
  let trackList = searchTracksAccumulator.filter(x => x && x.uri);
  let curIndex = trackList.findIndex(x => x.uri === item.uri);
  let bundle = [];
  if (curIndex !== -1) {
    for (let k = curIndex; k < trackList.length; k++) bundle.push(trackList[k].uri);
    for (let k = 0; k < curIndex; k++) bundle.push(trackList[k].uri);
  } else {
    bundle.push(item.uri);
  }
  targetUri = bundle.slice(0, 50).join(',');
}
let actionBtn = isTrack
? `<button class="search-item-btn control-ui" onclick="playSpotifyUri('${escJsArg(targetUri)}')">▶</button>`
: `<div style="display:flex; gap:5px;"><button class="search-item-btn control-ui" onclick="playSpotifyUri('${escJsArg(item.uri)}')">▶</button><button class="search-item-btn control-ui" style="background:#000; color:#fff; font-size:10px;" onclick="loadPlaylistTracks('${escJsArg(item.id)}', '${escJsArg(title)}', true)">${'VIEW 📁'}</button></div>`;
container.innerHTML += `<div class="search-item">${imgUrl ? `<img src="${escHtml(imgUrl)}">` : '<div style="width:45px;height:45px;background:#222;"></div>'}<div class="search-item-info"><div class="search-item-title">${escHtml(title)}</div><div class="search-item-type">${subtitle}</div></div>${actionBtn}</div>`;
});
btnLoadMore.style.display = items.length > 0 ? 'block' : 'none';
}).catch(e => { container.innerHTML = '<div style="color: #ff4444; text-align: center;">[ERROR]</div>'; });
}
function loadPlaylistTracks(playlistId, playlistName, isNew = false) {
if(isNew) {
currentPlaylistId = playlistId; playlistOffset = 0;
document.getElementById('searchTitle').innerText = playlistName;
document.getElementById('searchView').style.display = 'none';
document.getElementById('playlistView').style.display = 'flex';
document.getElementById('playlistTracks').innerHTML = `<div style="color: #0f0; text-align: center; padding: 20px;">${'OPENING...'}</div>`;
document.getElementById('btnLoadMoreTracks').style.display = 'none';
} else {
playlistOffset += 20;
document.getElementById('btnLoadMoreTracks').innerText = "LOADING...";
}
fetch(`spotify_api.php?playlist_id=${currentPlaylistId}&offset=${playlistOffset}`).then(res => res.json()).then(data => {
const container = document.getElementById('playlistTracks');
const btnLoadMore = document.getElementById('btnLoadMoreTracks');
if(data.error || (data.items && data.items.length === 0 && isNew)) {
container.innerHTML = `<div style="color: #ffaa00; text-align: center; margin-top:20px; font-size:12px; border: 1px solid #ffaa00; padding: 15px; border-radius: 4px;">🔒 [ SPOTIFY API RESTRICTION ]<br><span style="color:#bbb; font-size:10px;">Due to privacy, third-party tracks cannot be listed.</span></div>`;
btnLoadMore.style.display = 'none'; return;
}
if(isNew) container.innerHTML = '';
btnLoadMore.innerText = "⬇ LOAD MORE";
data.items.forEach((item, idx) => {
let track = item ? (item.item || item.track) : null;
if(!track || !track.uri) return;
let title = escHtml(track.name);
let subtitle = escHtml('🎵 ' + (track.artists ? track.artists.map(a=>a.name).join(', ') : ''));
let imgUrl = track.album?.images?.[0]?.url || '';
let targetUri = `spotify:playlist:${currentPlaylistId}#${track.uri}`;
container.innerHTML += `<div class="search-item">${imgUrl ? `<img src="${escHtml(imgUrl)}">` : '<div style="width:45px;height:45px;background:#222;"></div>'}<div class="search-item-info"><div class="search-item-title">${title}</div><div class="search-item-type">${subtitle}</div></div><button class="search-item-btn control-ui" onclick="playSpotifyUri('${escJsArg(targetUri)}')">▶ PLAY</button></div>`;
});
btnLoadMore.style.display = data.items.length === 20 ? 'block' : 'none';
}).catch(e => { document.getElementById('playlistTracks').innerHTML = '<div style="color: #ff4444; text-align: center;">[ERROR]</div>'; });
}
function backToSearch() {
document.getElementById('playlistView').style.display = 'none';
document.getElementById('searchView').style.display = 'flex';
document.getElementById('searchTitle').innerText = t('SPOTIFY_SEARCH');
}
</script>
</body>
</html>
)rawliteral";
