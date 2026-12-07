#ifndef PORTAL_H
#define PORTAL_H

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

WebServer serverSetup(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;

extern void guardarConfig(String n_ssid, String n_pass, String n_mdns, String n_client, String n_secret, String n_account, String n_lang);
extern void setInitSyncPending(bool pending);
extern String ui_language;

static const char* const STPRO_LOGO_SVG_TAG = "<svg width=\"48\" height=\"48\" viewBox=\"0 0 100 100\" style=\"border-radius:10px; box-shadow:0 0 15px rgba(255,230,0,0.3);\"><rect width=\"100\" height=\"100\" rx=\"20\" fill=\"#000000\"/><path d=\"M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z\" fill=\"#FFE600\"/></svg>";

String getPortalHTML() {

  String html = R"rawliteral(
<!DOCTYPE html><html><head><meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>S_TOUCH_PRO - Setup</title>
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Crect width='100' height='100' rx='20' fill='%23000000'/%3E%3Cpath d='M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z' fill='%23FFE600'/%3E%3C/svg%3E">
<style>
* { box-sizing: border-box; -webkit-touch-callout: none; -webkit-user-select: none; user-select: none; -webkit-tap-highlight-color: transparent; }
body { background: #0a0a0a; color: #00ff66; font-family: monospace; text-align: center; padding: 25px 15px; margin: 0; -webkit-touch-callout: none; -webkit-user-select: none; user-select: none; -webkit-tap-highlight-color: transparent; }
select, input[type=password], input[type=text] { -webkit-user-select: text; user-select: text; }
button, a, select { touch-action: manipulation; -webkit-tap-highlight-color: transparent; }
.container { max-width: 420px; margin: 0 auto; box-sizing: border-box; background: #000; border: 1px solid #142233; padding: 24px; border-radius: 8px; box-shadow: 0 0 20px rgba(0,255,102,0.1); }
h2 { color: #fff; letter-spacing: 2px; margin: 0 0 6px 0; font-size: 18px; }
.sub { color: #00ff66; font-size: 11px; letter-spacing: 1px; margin-bottom: 20px; text-transform: uppercase; font-weight: bold; }
.info-box { background: #05101a; border: 1px solid #005588; border-radius: 5px; padding: 10px; margin-bottom: 20px; font-size: 11px; color: #88bbdd; line-height: 1.5; text-align: left; }
label { display: block; text-align: left; font-size: 11px; margin-bottom: 5px; color: #00ff66; text-transform: uppercase; font-weight: bold; }
select, input[type=password], input[type=text] { background: #0a0a0a; border: 1px solid #00aa44; color: #00ff66; padding: 12px; margin: 0 0 16px 0; width: 100%; box-sizing: border-box; font-family: monospace; outline: none; border-radius: 4px; font-size: 13px; }
select:focus, input:focus { border-color: #00ffcc; box-shadow: 0 0 8px rgba(0,255,204,0.3); }
.pwd-wrap { position: relative; width: 100%; }
.pwd-wrap .pwd-btn { position: absolute; right: 10px; top: 10px; background: none; border: none; color: #00ff66; cursor: pointer; font-size: 16px; padding: 0; }
.pwd-btn { position: absolute; right: 10px; top: 10px; background: none; border: none; color: #00ff66; cursor: pointer; font-size: 16px; padding: 0; }
button.btn-submit { background: #00ff66; color: #000; border: none; padding: 15px 20px; font-weight: bold; cursor: pointer; text-transform: uppercase; width: 100%; box-sizing: border-box; font-size: 14px; border-radius: 4px; letter-spacing: 1px; transition: 0.2s; margin-top: 5px; }
button.btn-submit:hover { background: #00ffcc; box-shadow: 0 0 12px rgba(0,255,204,0.5); }
button.btn-submit:active { transform: scale(0.98); }
.footer-note { color: #555; font-size: 10px; margin-top: 18px; line-height: 1.4; text-align: center; }
#btnHoldReset { user-select: none !important; -webkit-user-select: none !important; -webkit-touch-callout: none !important; touch-action: none !important; transition: transform 0.1s ease; }
#btnHoldReset:active { transform: scale(0.99); }
#devSignature:hover,#devSignature:active{color:#ffcc00!important;text-shadow:0 0 10px #ffcc00,0 0 20px #ffaa00;background:#1a1300!important;transform:scale(1.15);}
</style></head><body>
<div class="container">
<div style="display:flex; justify-content:center; margin-bottom:12px;">
  <svg width="48" height="48" viewBox="0 0 100 100" style="border-radius:10px; box-shadow:0 0 15px rgba(255,230,0,0.3);"><rect width="100" height="100" rx="20" fill="#000000"/><path d="M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z" fill="#FFE600"/></svg>
</div>
<h2>S_TOUCH_PRO</h2>
<div id="portalSub" class="sub">INITIAL WI-FI SETUP</div>
<div id="portalInfo" class="info-box">
💡 <b>Step 1 of 2:</b> Select your Wi-Fi network and enter its password.<br>
After the reboot the ESP32 joins your network and the app opens at <b>http://soundtouch.local</b>.
</div>
<form action="/guardar" method="POST">
<input type="hidden" name="ui_lang" value="en">
)rawliteral";

  html += R"rawliteral(
<label id="lbl_portal_ssid">1. WI-FI NETWORK (2.4 GHz):</label>
<select name="ssid" id="ssidSelect" required>
<option value="" id="opt_select_network">-- Select your network --</option>
)rawliteral";

  int n = WiFi.scanNetworks();
  for (int i = 0; i < n; ++i) {
    String ssid = WiFi.SSID(i);
    int rssi = WiFi.RSSI(i);
    String signal = (rssi > -60) ? "📶 Excellent" : ((rssi > -75) ? "📶 Good" : "📶 Weak");

    String safeSsid = escapeXmlString(ssid);
    html += "<option value=\"" + safeSsid + "\">" + safeSsid + " (" + signal + ")</option>";
  }

  html += R"rawliteral(
</select>
<label id="lbl_portal_pass">2. WI-FI PASSWORD:</label>
<div class="pwd-wrap">
<input type="password" id="passInput" name="pass" placeholder="Enter your Wi-Fi password">
<button type="button" class="pwd-btn" onclick="togglePwd()" title="Show/Hide">👁️</button>
</div>

<input type="hidden" name="mdns" value="soundtouch">
<input type="hidden" name="b_acc" value="1234567">
<input type="hidden" name="s_client" value="">
<input type="hidden" name="s_secret" value="">
<button type="submit" id="btnSubmit" class="btn-submit">💾 CONNECT TO WI-FI & REBOOT</button>
</form>
<div id="portalFooter" class="footer-note">
* The app address will be <b>http://soundtouch.local</b>.<br>
* Spotify is linked later from the gear menu (⚙️).
</div>
<div id="resetHoldBox" style="margin-top:16px; padding-top:14px; border-top:1px dashed #333; text-align:center;">
  <div id="btnHoldReset" style="position:relative; width:100%; height:46px; background:#180000; border:1px solid #ff4444; border-radius:6px; overflow:hidden; cursor:pointer; display:flex; align-items:center; justify-content:center; box-sizing:border-box; -webkit-touch-callout:none; -webkit-user-select:none; user-select:none; touch-action:none;" oncontextmenu="return false;">
    <div id="holdProgressBar" style="position:absolute; left:0; top:0; bottom:0; width:0%; background:linear-gradient(90deg, #ff4444, #ff0000); opacity:0.8; pointer-events:none;"></div>
    <span id="holdResetLabel" style="position:relative; z-index:2; color:#ff6666; font-weight:bold; font-size:11px; letter-spacing:1px; pointer-events:none; -webkit-touch-callout:none; -webkit-user-select:none; user-select:none;">🔥 HOLD FOR 3s TO FACTORY RESET</span>
  </div>
  <div id="lbl_reset_note" style="font-size:9px; color:#888; margin-top:8px; line-height:1.3; -webkit-touch-callout:none; -webkit-user-select:none; user-select:none;">
    Erases all Wi-Fi networks, accounts and presets, returning the chip to factory state.
  </div>
</div>
<div style="display:flex; justify-content:center; align-items:center; margin-top:16px;">
<span id="devSignature" onclick="flashSignature()" ontouchstart="flashSignature()" title="Developer: morris-v" style="font-size:9px; letter-spacing:2px; color:#444; cursor:pointer; user-select:none; transition: all 0.25s cubic-bezier(0.175, 0.885, 0.32, 1.275); font-weight:bold; padding:3px 10px; border-radius:4px; display:flex; align-items:center; gap:6px;">
  <svg width="14" height="14" viewBox="0 0 100 100" style="vertical-align:middle; flex-shrink:0; border-radius:2px;"><rect width="100" height="100" fill="#000000"/><path d="M 39.45,19.28 L 43.20,19.51 L 43.90,20.22 L 44.14,19.98 L 44.14,20.45 L 44.84,20.45 L 45.31,21.15 L 45.54,20.92 L 46.48,21.86 L 46.25,22.09 L 46.72,22.80 L 47.19,22.80 L 48.36,25.61 L 48.36,28.19 L 47.19,30.30 L 45.78,31.24 L 46.01,31.47 L 45.08,31.47 L 44.14,32.18 L 41.32,32.18 L 40.38,31.47 L 39.45,31.47 L 39.68,31.24 L 38.98,30.77 L 38.74,31.00 L 36.63,28.89 L 36.87,28.66 L 35.46,26.08 L 35.46,23.26 L 36.16,21.62 L 36.40,21.86 L 37.34,20.45 L 38.04,20.22 L 37.80,19.98 L 38.04,20.22 L 39.45,19.28 Z M 13.18,39.68 L 14.59,39.68 L 14.82,40.15 L 15.29,39.92 L 15.06,40.15 L 15.99,41.09 L 16.23,40.85 L 15.99,41.09 L 16.46,41.32 L 16.23,41.56 L 17.40,43.67 L 17.17,44.14 L 17.64,44.14 L 17.40,44.61 L 18.11,45.31 L 17.87,45.54 L 18.57,46.25 L 18.81,47.42 L 19.28,47.42 L 19.28,48.12 L 20.45,49.30 L 20.22,49.53 L 21.62,50.94 L 21.39,51.17 L 22.80,53.05 L 23.26,53.52 L 23.50,53.28 L 23.50,53.99 L 24.20,54.22 L 23.97,54.46 L 24.44,54.92 L 24.67,54.69 L 24.67,55.16 L 27.25,57.50 L 27.25,57.97 L 27.72,57.97 L 27.49,58.21 L 27.95,58.68 L 28.42,58.68 L 28.66,59.38 L 29.36,59.85 L 29.60,59.62 L 30.77,61.02 L 31.00,60.79 L 31.71,61.73 L 33.58,63.13 L 33.82,62.90 L 33.82,63.37 L 34.52,63.37 L 34.52,63.84 L 35.23,63.84 L 37.10,65.48 L 37.80,65.48 L 37.80,65.95 L 38.98,66.18 L 39.92,67.12 L 41.09,67.35 L 41.32,67.82 L 41.56,67.59 L 42.26,68.29 L 44.84,69.23 L 45.08,69.70 L 45.54,69.47 L 46.72,70.40 L 47.19,70.17 L 48.83,71.11 L 49.06,70.87 L 49.30,71.34 L 49.77,71.11 L 52.58,72.28 L 53.05,72.05 L 53.28,72.51 L 54.92,72.51 L 55.16,72.98 L 57.97,72.98 L 60.08,73.69 L 64.31,73.69 L 65.24,73.22 L 66.89,73.45 L 67.12,72.98 L 69.70,72.98 L 69.70,72.51 L 70.40,72.75 L 70.64,72.28 L 71.11,72.51 L 71.58,72.05 L 73.92,71.58 L 74.62,70.87 L 75.09,71.11 L 76.27,70.17 L 78.85,69.23 L 82.83,65.48 L 85.41,64.07 L 86.59,64.07 L 87.76,65.48 L 87.99,65.24 L 87.76,65.71 L 88.46,66.65 L 88.46,69.00 L 86.59,72.05 L 86.35,71.81 L 85.88,72.28 L 86.12,72.51 L 84.01,73.92 L 84.01,74.39 L 83.77,74.16 L 83.07,75.09 L 82.83,74.86 L 82.36,75.56 L 81.66,75.56 L 81.66,76.03 L 81.43,75.80 L 77.91,77.91 L 77.44,77.67 L 77.44,78.14 L 76.97,77.91 L 75.56,78.85 L 74.16,79.32 L 73.69,79.08 L 73.45,79.55 L 72.75,79.32 L 72.75,79.78 L 72.28,79.55 L 70.87,80.25 L 68.53,80.25 L 68.29,80.72 L 56.57,80.72 L 56.33,80.25 L 54.92,80.49 L 53.05,79.78 L 52.35,80.02 L 52.11,79.55 L 51.41,79.78 L 50.23,79.08 L 49.53,79.32 L 48.12,78.61 L 47.89,78.85 L 47.65,78.38 L 47.19,78.61 L 46.95,78.14 L 46.48,78.38 L 46.25,77.91 L 44.61,77.67 L 44.14,76.97 L 42.96,76.97 L 42.96,76.50 L 42.03,76.50 L 41.79,76.03 L 39.45,74.86 L 39.21,75.09 L 38.51,74.39 L 38.27,74.62 L 38.27,74.16 L 37.10,73.92 L 37.10,73.45 L 35.93,73.22 L 35.93,72.75 L 34.76,72.51 L 34.76,72.05 L 34.05,72.05 L 33.35,71.11 L 32.65,70.64 L 32.41,70.87 L 31.94,70.17 L 31.71,70.40 L 30.53,69.00 L 29.83,69.00 L 30.07,68.76 L 28.89,67.82 L 28.66,68.06 L 28.42,67.35 L 27.49,66.65 L 27.25,66.89 L 19.51,58.91 L 19.75,58.68 L 19.28,57.97 L 18.57,57.74 L 18.81,57.50 L 18.34,56.80 L 17.87,56.80 L 18.11,56.57 L 17.40,56.10 L 16.93,54.92 L 16.46,54.92 L 16.70,54.69 L 15.29,53.05 L 15.29,52.35 L 14.82,52.35 L 15.06,52.11 L 14.59,51.88 L 14.35,50.70 L 13.88,50.70 L 13.65,49.30 L 13.18,49.30 L 13.41,48.83 L 12.48,47.65 L 12.48,46.48 L 12.01,46.25 L 12.24,45.78 L 11.54,44.37 L 11.54,41.79 L 12.48,40.38 L 12.24,40.15 L 12.48,40.38 L 13.18,39.68 Z M 69.23,27.95 L 73.45,28.19 L 73.69,28.66 L 74.86,28.89 L 74.62,29.13 L 76.03,30.30 L 76.27,30.07 L 76.03,30.30 L 76.97,31.47 L 77.20,31.24 L 76.97,31.47 L 78.14,33.58 L 78.61,35.93 L 77.67,37.80 L 77.91,38.04 L 76.50,39.21 L 76.27,39.92 L 76.03,39.68 L 74.86,40.62 L 74.39,40.38 L 73.69,40.85 L 70.87,40.62 L 70.64,40.15 L 68.06,38.98 L 67.12,37.34 L 66.65,37.34 L 66.89,37.10 L 66.18,36.40 L 66.18,35.46 L 65.71,35.23 L 65.71,32.18 L 66.18,30.30 L 68.06,28.89 L 68.06,28.42 L 68.29,28.66 L 69.23,27.95 Z" fill="#FFE600"/></svg>
  <span>morris-v</span>
</span>
</div>
</div>
<script>
function togglePwd() {
  var inp = document.getElementById('passInput');
  inp.type = (inp.type === 'password') ? 'text' : 'password';
}
var holdTimer = null;
var holdStart = 0;
var holdDuration = 3000;
var isHolding = false;
var holdTriggered = false;

function getHoldDefaultText() {
  return "🔥 HOLD FOR 3s TO FACTORY RESET";
}

function startHold(e) {
  if (e && e.type === 'mousedown' && e.button !== 0) return;
  if (e && e.cancelable) e.preventDefault();
  if (isHolding || holdTriggered) return;
  isHolding = true;
  holdStart = Date.now();
  if (navigator.vibrate) navigator.vibrate(40);

  var holdProgress = document.getElementById('holdProgressBar');
  var holdLabel = document.getElementById('holdResetLabel');
  if (holdProgress) holdProgress.style.transition = 'none';

  if (holdTimer) clearInterval(holdTimer);
  holdTimer = setInterval(function() {
    var elapsed = Date.now() - holdStart;
    var pct = Math.min(100, (elapsed / holdDuration) * 100);
    var remaining = Math.max(1, Math.ceil((holdDuration - elapsed) / 1000));

    if (holdProgress) holdProgress.style.width = pct + '%';
    if (holdLabel) {
      holdLabel.innerText = "⏳ ERASING IN " + remaining + "s...";
      holdLabel.style.color = '#ffffff';
    }

    if (elapsed >= holdDuration) {
      clearInterval(holdTimer);
      holdTimer = null;
      holdTriggered = true;
      if (holdProgress) holdProgress.style.width = '100%';
      if (holdLabel) {
        holdLabel.innerText = "🗑️ RESETTING NOW...";
      }
      if (navigator.vibrate) navigator.vibrate([80, 50, 150]);
      setTimeout(function() {
        var f = document.createElement('form');
        f.method = 'POST';
        f.action = '/reset_fabrica';
        document.body.appendChild(f);
        f.submit();
      }, 250);
    }
  }, 40);
}

function cancelHold(e) {
  if (holdTriggered) return;
  if (!isHolding) return;
  isHolding = false;
  if (holdTimer) {
    clearInterval(holdTimer);
    holdTimer = null;
  }
  var holdProgress = document.getElementById('holdProgressBar');
  var holdLabel = document.getElementById('holdResetLabel');
  if (holdProgress) {
    holdProgress.style.transition = 'width 0.2s ease-out';
    holdProgress.style.width = '0%';
    setTimeout(function() {
      if (holdProgress) holdProgress.style.transition = 'none';
    }, 220);
  }
  if (holdLabel) {
    holdLabel.innerText = getHoldDefaultText();
    holdLabel.style.color = '#ff6666';
  }
}

var btnHold = document.getElementById('btnHoldReset');
if (btnHold) {
  btnHold.addEventListener('touchstart', startHold, {passive: false});
  btnHold.addEventListener('touchend', cancelHold);
  btnHold.addEventListener('touchcancel', cancelHold);
  btnHold.addEventListener('mousedown', startHold);
  btnHold.addEventListener('mouseup', cancelHold);
  btnHold.addEventListener('mouseleave', cancelHold);
}

function flashSignature() {
  var el = document.getElementById('devSignature');
  if (!el) return;
  el.style.color = '#ffcc00';
  el.style.textShadow = '0 0 12px #ffcc00, 0 0 24px #ff8800';
  el.style.background = '#1a1300';
  el.style.transform = 'scale(1.25)';
  if (navigator.vibrate) navigator.vibrate(50);
  setTimeout(function() {
    el.style.color = '#444';
    el.style.textShadow = 'none';
    el.style.background = 'transparent';
    el.style.transform = 'scale(1)';
  }, 1200);
}
</script>
</body></html>
)rawliteral";

  return html;
}

static unsigned long portalStartTime = 0;
static bool resetPendiente = false;
static unsigned long resetPendienteMs = 0;

void iniciarPortal() {
  portalStartTime = millis();

  WiFi.setAutoReconnect(false);
  WiFi.setHostname("STPro");
  WiFi.mode(WIFI_AP_STA);
  delay(50);
  WiFi.STA.setHostname("STPro");
  WiFi.softAPsetHostname("STPro");
  WiFi.softAP("S_TOUCH_PRO_Setup");

  Serial.println("\n=======================================================");
  Serial.println("[PORTAL] Access point mode.");
  Serial.print("[PORTAL] Join the Wi-Fi 'S_TOUCH_PRO_Setup' and open: ");
  Serial.println(WiFi.softAPIP());
  extern String wifi_ssid;
  if (wifi_ssid.length() > 0) {
    Serial.println("[PORTAL] Auto-reboot in 3 min if not configured.");
  }
  Serial.println("=======================================================\n");

  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());

  serverSetup.on("/", HTTP_GET, []() {
    serverSetup.send(200, "text/html", getPortalHTML());
  });

  serverSetup.onNotFound([]() {
    serverSetup.sendHeader("Location", "http://192.168.4.1/", true);
    serverSetup.send(302, "text/plain", "");
  });

  serverSetup.on("/guardar", HTTP_POST, []() {
    String n_ssid    = serverSetup.arg("ssid");
    String n_pass    = serverSetup.arg("pass");
    String n_mdns    = serverSetup.hasArg("mdns") && serverSetup.arg("mdns") != "" ? serverSetup.arg("mdns") : "soundtouch";
    String n_account = serverSetup.hasArg("b_acc") && serverSetup.arg("b_acc") != "" ? serverSetup.arg("b_acc") : "1234567";
    String n_lang    = "en";

    guardarConfig(n_ssid, n_pass, n_mdns, "", "", n_account, n_lang);

    setInitSyncPending(true);

    String logoBadge = "<div style='display:flex;justify-content:center;margin-bottom:14px;'>" + String(STPRO_LOGO_SVG_TAG) + "</div>";
    String successHtml;
      successHtml = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>Connecting...</title><style>body{background:#0a0a0a;color:#00ff66;font-family:monospace;text-align:center;padding:40px 15px;margin:0;}.card{max-width:420px;margin:0 auto;background:#000;border:1px solid #00ff66;padding:25px;border-radius:8px;}.badge{background:#003311;color:#00ff66;border:1px solid #00ff66;padding:8px 15px;border-radius:4px;font-weight:bold;display:inline-block;margin:15px 0;font-size:14px;}.steps{background:#06111e;border:1px solid #0077aa;border-radius:6px;padding:15px;text-align:left;font-size:12px;color:#88ccff;line-height:1.6;margin:20px 0;}.url-link{color:#00ffcc;font-weight:bold;font-size:14px;text-decoration:underline;}</style></head><body><div class='card'>" + logoBadge + "<h2 style='color:#fff;margin-top:0;'>✅ WI-FI CONFIGURED</h2><div class='badge'>REBOOTING ESP32...</div><p style='color:#aaa;font-size:12px;'>The ESP32 will disconnect from Setup mode and join your local Wi-Fi network.</p><div class='steps'><b>👉 FINAL STEP:</b><br><br>1. Connect your phone or computer to your normal Wi-Fi network.<br>2. Open your favorite web browser and go to:<br><div style='text-align:center;margin:10px 0;'><span class='url-link'>http://soundtouch.local</span></div>3. On the main screen, tap the gear (⚙️) to link your Spotify account.</div></div></body></html>";

    serverSetup.send(200, "text/html", successHtml);
    delay(2000);
    ESP.restart();
  });

  auto handleResetFabrica = []() {
    Serial.println("\n[PORTAL] Factory reset requested from the portal.");
    String html;
      html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>"
             "<title>Reset Complete</title><style>body{background:#0a0a0a;color:#fff;font-family:monospace;text-align:center;padding:35px 15px;margin:0;}"
             ".card{max-width:400px;margin:0 auto;background:#000;border:1px solid #ff3344;padding:24px;border-radius:8px;box-shadow:0 0 20px rgba(255,51,68,0.2);}"
             ".badge{background:#002b11;border:1px solid #00ff66;color:#00ff66;padding:8px 12px;border-radius:4px;font-size:12px;font-weight:bold;margin:12px 0 16px 0;}"
             ".steps{background:#06111e;border:1px solid #005588;border-radius:6px;padding:14px;text-align:left;font-size:11px;color:#88ccff;line-height:1.6;}"
             "</style></head><body>"
             "<div class='card'>"
             "<div style='font-size:32px;margin-bottom:8px;'>🗑️</div>"
             "<h2 style='color:#ff3344;margin:0;'>FACTORY RESET COMPLETE</h2>"
             "<div class='badge'>✅ NVS MEMORY & WI-FI 100% ERASED</div>"
             "<div class='steps'>"
             "<div style='font-size:12px;font-weight:bold;color:#00ffcc;margin-bottom:12px;text-align:center;padding:8px;background:#032230;border:1px dashed #00aacc;border-radius:4px;'>"
             "👆 TAP \"DONE\" OR THE \"X\" ABOVE TO EXIT"
             "</div>"
             "<b>👉 NEXT STEPS:</b><br><br>"
             "1. <b>Close this window</b> by tapping <b>'Done'</b> (or the <b>'X'</b>) at the top of your screen.<br>"
             "2. The ESP32 has rebooted with no settings.<br>"
             "3. Connect to the Wi-Fi network <b>S_TOUCH_PRO_Setup</b> to set up your network from scratch."
             "</div>"
             "</div></body></html>";
    serverSetup.sendHeader("Connection", "close");
    serverSetup.send(200, "text/html", html);
    resetPendiente = true;
    resetPendienteMs = millis();
  };
  serverSetup.on("/reset_fabrica", HTTP_POST, handleResetFabrica);

  serverSetup.on("/reset_fabrica", HTTP_GET, []() {
    serverSetup.sendHeader("Location", "/confirmar_reset", true);
    serverSetup.send(302, "text/plain", "");
  });
  serverSetup.on("/confirmar_reset", HTTP_GET, []() {
    String html;
      html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>"
             "<title>Reset...</title><style>body{background:#0a0a0a;color:#fff;font-family:monospace;text-align:center;padding:40px 15px;margin:0;}"
             ".card{max-width:380px;margin:0 auto;background:#000;border:1px solid #ff4444;padding:25px;border-radius:8px;}"
             "a{display:inline-block;padding:10px 16px;margin:10px 6px;text-decoration:none;border-radius:4px;font-weight:bold;font-size:11px;}</style></head><body>"
             "<div class='card'><h2 style='color:#ff4444;margin-top:0;'>⚠️ FACTORY RESET</h2>"
             "<p style='color:#ccc;font-size:12px;'>Are you sure you want to erase all Wi-Fi networks, accounts, and presets stored in the ESP32?</p>"
             "<div style='margin-top:20px;'>"
             "<a href='/' style='background:#222;border:1px solid #555;color:#ccc;'>❌ CANCEL</a>"
             "<form method='POST' action='/reset_fabrica' style='display:inline;'><button type='submit' style='display:inline-block;padding:10px 16px;margin:10px 6px;border-radius:4px;font-weight:bold;font-size:11px;font-family:monospace;cursor:pointer;background:#ff2222;border:1px solid #ff0000;color:#fff;box-shadow:0 0 10px rgba(255,0,0,0.4);'>🔥 YES, ERASE ALL</button></form>"
             "</div></div></body></html>";
    serverSetup.send(200, "text/html", html);
  });

  serverSetup.begin();
}

void loopPortal() {
  dnsServer.processNextRequest();
  serverSetup.handleClient();

  if (resetPendiente && millis() - resetPendienteMs > 1200) {
    resetPendiente = false;
    extern void borrarMemoria();
    borrarMemoria();
    delay(400);
    ESP.restart();
  }

  extern String wifi_ssid;
  if (wifi_ssid.length() > 0 && portalStartTime > 0) {
    if (millis() - portalStartTime > 180000) {
      Serial.println("\n[PORTAL] Timeout 3m -> Restart");
      delay(500);
      ESP.restart();
    }
  }

  delay(10);
}

#endif
