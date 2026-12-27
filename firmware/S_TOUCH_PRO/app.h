#ifndef APP_H
#define APP_H

#include "version.h"
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <Update.h>
#include <vector>
#include <esp_ota_ops.h>

uint32_t stproOtaMaxBytes() {
  const esp_partition_t* p = esp_ota_get_next_update_partition(NULL);
  return p ? p->size : 0;
}
String stproBinName() {
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  return String("ST_Pro_") + STPRO_VERSION + "_ESP32C3_SuperMini.bin";
#elif defined(CONFIG_IDF_TARGET_ESP32S3)
  return String("ST_Pro_") + STPRO_VERSION + "_ESP32S3.bin";
#else
  return String("ST_Pro_") + STPRO_VERSION + "_" + ESP.getChipModel() + ".bin";
#endif
}

struct AlarmRampState {
  String speakerIp;
  int currentVol = 25;
  int targetVol = 40;
  unsigned long startMs = 0;
  unsigned long lastStepMs = 0;
  bool armed = true;
  int lastPostedVol = -1;
  unsigned long lastPostMs = 0;
};

std::vector<AlarmRampState> activeAlarmRamps;

inline bool isAlarmFiringOrRamping(const String& ip) {
  for (const auto& r : activeAlarmRamps) {
    if (r.speakerIp == ip) return true;
  }
  return false;
}

WebServer serverApp(80);

const char html_logs_viewer[] PROGMEM = R"stlogs(<!DOCTYPE html>
<html lang="en"><head><meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover">
<title>S_TOUCH_PRO Log</title>
<style>
body{background:#040608;color:#00e5ff;font-family:monospace;margin:0;padding:12px;}
h2{font-size:14px;margin:0 0 8px 0;color:#00ff66;}
.bar{display:flex;flex-wrap:wrap;gap:6px;margin-bottom:8px;}
.bar button,.bar a{flex:1 1 45%;background:#000;border:1px solid #00e5ff;color:#00e5ff;padding:10px 6px;font-family:monospace;font-size:12px;font-weight:bold;border-radius:5px;text-align:center;text-decoration:none;}
#btnCopy{border-color:#00ff66;color:#00ff66;flex:1 1 100%;font-size:14px;}
#wa{border-color:#25d366;color:#25d366;}
textarea{width:100%;height:70vh;box-sizing:border-box;background:#000;color:#cfe;border:1px solid #224;border-radius:5px;font-size:11px;padding:8px;}
#msg{font-size:12px;min-height:16px;margin:4px 0;color:#ffcc00;}
</style></head><body>
<h2 id="ttl">📋 LOG S_TOUCH_PRO</h2>
<div class="bar">
<button id="btnCopy" onclick="copyAll()">📋 COPY ALL</button>
<a id="wa" href="#" onclick="return shareWa()">WhatsApp</a>
<a id="mail" href="#" onclick="return shareMail()">Email</a>
<button id="btnRe" onclick="load()">🔄 Refresh</button>
<button id="btnBack" onclick="location.href='/'">⬅ Back</button>
<button id="btnClear" onclick="clearLogs()" style="flex:1 1 100%;border-color:#ff8844;color:#ff8844;">🗑️ CLEAR LOG</button>
</div>
<div id="msg"></div>
<textarea id="ta" readonly>Loading...</textarea>
<script>

async function clearLogs() {
  const q = 'Clear the WHOLE log (system, activity and presets)?\n\nIf you need it, use COPY ALL first. The traffic light is not affected.';
  if (!confirm(q)) return;
  try { await fetch('bose.php?action=clear_logs&t=' + Date.now()); } catch(e) {}
  await load();
  document.getElementById('msg').innerText = '🗑️ Log cleared.';
}
let fullText = '';
function pad(s, n) { s = String(s); while (s.length < n) s += ' '; return s; }
async function getJson(u) { try { const r = await fetch(u + (u.indexOf('?') >= 0 ? '&' : '?') + 't=' + Date.now()); return await r.json(); } catch(e) { return null; } }
async function load() {
  const ta = document.getElementById('ta');
  ta.value = 'Loading...';
  const [si, lg, pl, ac] = await Promise.all([getJson('api/sysinfo'), getJson('api/logs'), getJson('bose.php?action=preset_logs'), getJson('api/activity')]);
  let t = 'S_TOUCH_PRO ' + ((si && (si.firmware_version || si.version)) || '') + ' - LOG\n';
  t += ('Captured: ') + new Date().toLocaleString() + '\n';
  if (si) {
    t += 'ESP32: ' + (si.ip || '') + ' (' + (si.chip_model || '') + ') | uptime ' + (si.uptime || '') + ' | RAM ' + (si.free_heap || 0) + ' KB (min ' + (si.min_heap || 0) + ') | WiFi ' + (si.wifi_rssi || 0) + ' dBm "' + (si.ssid || '') + '" ch ' + (si.channel || '') + '\n';
    t += 'Spotify: ' + (si.spot_user || '') + ' | ID ' + (si.spot_uid || '-') + ' | token ' + (si.spot_token_refresh || '-') + (si.spot_reauth ? ' | LINK EXPIRED' : '') + '\n';
    const lvl = si.alert_level || 0;
    t += ('Traffic light: ') + (lvl === 2 ? 'RED' : (lvl === 1 ? 'YELLOW' : 'GREEN')) + '\n';
    if (si.alert_red_msg) t += '  RED: ' + si.alert_red_msg + ' (' + (si.alert_red_clk || '?') + ', x' + si.alert_red_n + ')\n';
    if (si.alert_yellow_msg) t += '  YELLOW: ' + si.alert_yellow_msg + ' (' + (si.alert_yellow_clk || '?') + ', x' + si.alert_yellow_n + ')\n';
  }
  t += '\n== ' + ('SYSTEM LOG (newest first)') + ' ==\n';
  if (Array.isArray(lg)) lg.forEach(e => { t += '[' + (e.clk || ('s' + e.sec)) + '] ' + pad(e.tag || '', 9) + ' ' + (e.msg || '') + '\n'; });
  else t += '(no data)\n';
  t += '\n== ' + ('ACTIVITY (keys, seek, phones)') + ' ==\n';
  if (Array.isArray(ac)) ac.forEach(e => { t += '[' + (e.clk || ('s' + e.sec)) + '] ' + pad(e.tag || '', 9) + ' ' + (e.msg || '') + '\n'; });
  else t += '(no data)\n';
  t += '\n== PRESETS ==\n';
  if (Array.isArray(pl)) pl.forEach(p => { t += '[s' + p.timeSec + '] ' + p.ip + ' ' + p.tap + ' ' + p.raw + '->' + p.final + ' ' + p.source + ' "' + p.title + '" ' + p.status + '\n'; });
  else t += '(no data)\n';
  fullText = t;
  ta.value = t;
  document.getElementById('msg').innerText = '';
}
function copyAll() {
  const ta = document.getElementById('ta');
  const done = (ok) => {
    document.getElementById('msg').innerText = ok
      ? ('✅ Copied. Paste it in WhatsApp or email.')
      : ('⚠️ Long-press the text > Select All > Copy.');
  };
  if (navigator.clipboard && window.isSecureContext) {
    navigator.clipboard.writeText(fullText).then(() => done(true)).catch(() => done(legacyCopy(ta)));
  } else {
    done(legacyCopy(ta));
  }
}
function legacyCopy(ta) {
  let ok = false;
  try {
    ta.readOnly = false;
    ta.focus();
    ta.setSelectionRange(0, ta.value.length);
    ok = document.execCommand('copy');
  } catch(e) { ok = false; }
  ta.readOnly = true;
  return ok;
}
function shortText(max) {
  if (fullText.length <= max) return fullText;
  return fullText.substring(0, max) + ('\n...(cut; use COPY ALL for everything)');
}
function shareWa() { location.href = 'https://wa.me/?text=' + encodeURIComponent(shortText(3500)); return false; }
function shareMail() { location.href = 'mailto:?subject=' + encodeURIComponent('Log S_TOUCH_PRO') + '&body=' + encodeURIComponent(shortText(1800)); return false; }
load();
</script></body></html>)stlogs";

#include "silent_stream.h"
#include "marge_cloud_server.h"
#include "bose_api.h"
#include "speaker_setup.h"
#include "web_ui.h"

#ifndef STPRO_WEBUI_GZIP
  #define STPRO_WEBUI_GZIP 1
#endif
#if STPRO_WEBUI_GZIP
#include "web_ui_gz.h"
constexpr bool stproStrEq(const char* a, const char* b) { return *a == *b && (*a == 0 || stproStrEq(a + 1, b + 1)); }
static_assert(stproStrEq(STPRO_WEBUI_GZ_VERSION, STPRO_VERSION),
              "web_ui_gz.h is from another version: run tools/generate_webui_gz before compiling");
#endif

void sendStproWebApp() {
  registrarActividadWeb();
  serverApp.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
  serverApp.sendHeader("Pragma", "no-cache");
  serverApp.sendHeader("Expires", "0");
#if STPRO_WEBUI_GZIP

  String ae = serverApp.header("Accept-Encoding");
  ae.toLowerCase();
  if (ae.indexOf("gzip") == -1) {
    serverApp.send(200, "text/html; charset=utf-8",
      "<!DOCTYPE html><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
      "<body style='background:#000;color:#0f0;font-family:monospace;padding:20px'>"
      "<h3>S_TOUCH_PRO " STPRO_VERSION "</h3>"

      "<p>This browser does not accept compressed pages (gzip). Please use an up-to-date Safari, Chrome, Edge or Firefox.</p>"
      "<p><a style='color:#0ff' href='/update'>/update</a></p></body>");
    return;
  }
  serverApp.sendHeader("Content-Encoding", "gzip");
  serverApp.send_P(200, "text/html", (const char*)html_stpro_gz, html_stpro_gz_len);
#else
  serverApp.send_P(200, "text/html", html_stpro, sizeof(html_stpro) - 1);
#endif
}

void iniciarApp() {
  if (MDNS.begin(mdns_name.c_str())) {
    Serial.println("[MDNS] Started: http://" + mdns_name + ".local");
  }

  {
    extern void loadHealthAlerts();
    loadHealthAlerts();
    addSystemLog("SYSTEM", "Boot: firmware " STPRO_VERSION);

    extern String getCloudServerIp();
    String cloudIp = getCloudServerIp();
    String nowIp = WiFi.localIP().toString();
    if (cloudIp.length() > 0 && nowIp != "0.0.0.0" && cloudIp != nowIp) {
      addSystemLog("CLOUD", "⚠️ The ESP32 IP changed from " + cloudIp + " to " + nowIp +
                   (isN7FlagEnabled(N7_FLAG_REPOINT)
                      ? String(": automatic re-pointing is on (starts in 2 min, one idle speaker at a time).")
                      : String(": speakers that use the STPro as server must be re-pointed (gear > Speakers & mode).")));
    }
  }

  gabboListener.registerSpeaker(last_known_ip);
  seedRadarFromNvs();

  if (spot_refresh != "" || spot_access != "") {
    Serial.println("[SPOTIFY] Checking saved tokens...");
    if (spot_refresh != "") {
      if (refrescarSpotifyToken()) {
        Serial.println("[SPOTIFY] Token refreshed.");
      } else {
        Serial.println("[SPOTIFY] Could not refresh the token at boot (will retry when Spotify is used).");
      }
    }
  } else {
    Serial.println("[SPOTIFY] No Spotify account linked.");
  }

  serverApp.on("/", HTTP_GET, []() { sendStproWebApp(); });
  serverApp.on("/index.html", HTTP_GET, []() { sendStproWebApp(); });

  serverApp.on("/radar.php", HTTP_GET, handleRadar);
  serverApp.on("/bose.php", HTTP_ANY, handleBose);
  serverApp.on("/bose", HTTP_ANY, handleBose);
  serverApp.on("/spotify_api.php", HTTP_GET, handleSpotifyAPI);

  serverApp.on("/silencio", HTTP_GET, []() {
    serveSilentMp3(serverApp);
  });
  serverApp.on("/silent.mp3", HTTP_GET, []() {
    serveSilentMp3(serverApp);
  });

  serverApp.on("/station.mp3", HTTP_GET, []() {
    String u = serverApp.arg("u"), n = serverApp.arg("n"), i = serverApp.arg("i");
    if (!(u.startsWith("http://") || u.startsWith("https://"))) { serverApp.send(404, "text/plain", "NO STATION"); return; }
    if (!(i.startsWith("http://") || i.startsWith("https://"))) i = "";
    sendStationJson(serverApp, n.length() ? n : String("Radio"), u, i);
  });

  serverApp.on("/get_config", HTTP_GET, []() {
    registrarActividadWeb();
    extern bool isVaultSynced();
    extern bool isClockDisplayEnabled();
    extern bool alarm_enabled;
    extern String alarm_time;
    extern int alarm_preset;
    extern int alarm_volume;
    extern String alarm_speaker;
    extern int alarm_mode;
    extern bool getSpeakerAlarm(String ip, SpeakerAlarm &outAl);
    extern String getSpeakerAlarmsJson();

    String requestedSpk = serverApp.hasArg("speaker") ? serverApp.arg("speaker") : "";
    bool spkAlarmEn = alarm_enabled;
    String spkAlarmTime = alarm_time;
    int spkAlarmPre = alarm_preset;
    int spkAlarmVol = alarm_volume;
    int spkAlarmMode = alarm_mode;
    int spkAlarmAutoOff = 30;

    if (requestedSpk.length() > 0) {
      SpeakerAlarm outAl;
      if (getSpeakerAlarm(requestedSpk, outAl)) {
        spkAlarmEn = outAl.enabled;
        spkAlarmTime = outAl.timeStr;
        spkAlarmPre = outAl.preset;
        spkAlarmVol = outAl.volume;
        spkAlarmMode = outAl.mode;
        spkAlarmAutoOff = outAl.autoOffMin;
      } else {
        spkAlarmEn = false;
        spkAlarmTime = "07:00";
        spkAlarmPre = 1;
        spkAlarmVol = 25;
        spkAlarmMode = 3;
      }
    }

    time_t nowSec = time(nullptr);
    bool ntpOk = (nowSec > 1700000000);

    String myIP = WiFi.localIP().toString();
    String json = "{";
    json += "\"client\":\"" + escapeJsonString(spot_1click ? "" : spot_client) + "\",";
    json += "\"secret\":\"" + String(spot_1click ? "" : (spot_secret.length() > 0 ? "********" : "")) + "\",";
    json += "\"is_1click\":" + String(spot_1click ? "true" : "false") + ",";
    extern String getTimeZone();
    json += "\"tz\":\"" + escapeJsonString(getTimeZone()) + "\",";
    json += "\"oauth_redirect\":\"" STPRO_OAUTH_REDIRECT "\",";
    json += "\"quick_available\":" + String(String(STPRO_PUBLIC_SPOTIFY_CLIENT_ID).length() > 0 ? "true" : "false") + ",";
    json += "\"user\":\"" + escapeJsonString(spot_user) + "\",";
    json += "\"uid\":\"" + escapeJsonString(spot_uid) + "\",";
    json += "\"linked\":" + String(spot_refresh != "" ? "true" : "false") + ",";
    extern bool spotify_reauth_needed;
    json += "\"spot_reauth\":" + String(spotify_reauth_needed ? "true" : "false") + ",";
    json += "\"vault_synced\":" + String(isVaultSynced() ? "true" : "false") + ",";
    json += "\"clock_display\":" + String(isClockDisplayEnabled() ? "true" : "false") + ",";
    extern bool isWeeklyRebootEnabled();
    json += "\"wk_reboot\":" + String(isWeeklyRebootEnabled() ? "true" : "false") + ",";
    json += "\"version\":\"" STPRO_VERSION "\",";
    json += "\"alarm_enabled\":" + String(spkAlarmEn ? "true" : "false") + ",";
    json += "\"alarm_time\":\"" + escapeJsonString(spkAlarmTime) + "\",";
    json += "\"alarm_preset\":" + String(spkAlarmPre) + ",";
    json += "\"alarm_volume\":" + String(spkAlarmVol) + ",";
    json += "\"alarm_speaker\":\"" + escapeJsonString(requestedSpk) + "\",";
    json += "\"alarm_mode\":" + String(spkAlarmMode) + ",";
    json += "\"alarm_auto_off\":" + String(spkAlarmAutoOff) + ",";
    json += "\"spk_alarms\":" + getSpeakerAlarmsJson() + ",";
    extern String getUiLanguage();
    json += "\"ui_lang\":\"" + escapeJsonString(getUiLanguage()) + "\",";
    extern bool isSafeVolumeEnabled();
    extern int getSafeVolumeLevel();
    extern int getPresetsMode();
    json += "\"safe_vol_en\":" + String(isSafeVolumeEnabled() ? "true" : "false") + ",";
    json += "\"safe_vol_lvl\":" + String(getSafeVolumeLevel()) + ",";
    extern int getPresetsModeRaw();
    json += "\"presets_mode\":" + String(getPresetsModeRaw()) + ",";
    json += "\"bose_presets\":" + String(STPRO_BOSE_ONLY ? "true" : "false") + ",";
    json += "\"ntp_ok\":" + String(ntpOk ? "true" : "false") + ",";
    json += "\"ip\":\"" + escapeJsonString(myIP) + "\",";
    json += "\"mdns\":\"" + escapeJsonString(mdns_name) + "\"";
    json += "}";
    serverApp.send(200, "application/json", json);
  });

  serverApp.on("/save_safe_volume", HTTP_GET, []() {
    registrarActividadWeb();
    bool en = serverApp.hasArg("enabled") ? (serverApp.arg("enabled") == "1" || serverApp.arg("enabled") == "true") : false;
    int lvl = serverApp.hasArg("level") ? serverApp.arg("level").toInt() : 30;
    extern void setSafeVolumeConfig(bool enabled, int level);
    setSafeVolumeConfig(en, lvl);
    if (en) {
      extern void applySafeVolumeToStandbySpeakers(int safeLvl);
      applySafeVolumeToStandbySpeakers(lvl);
    }
    serverApp.send(200, "text/plain", "OK");
  });

  serverApp.on("/save_presets_mode", HTTP_GET, []() {
    registrarActividadWeb();
    int mode = serverApp.hasArg("mode") ? serverApp.arg("mode").toInt() : 0;
    extern void setPresetsMode(int mode);
    setPresetsMode(mode);
    serverApp.send(200, "text/plain", "OK");
  });

  serverApp.on("/save_weekly_reboot", HTTP_GET, []() {
    registrarActividadWeb();
    bool en = serverApp.hasArg("enabled") ? (serverApp.arg("enabled") == "1" || serverApp.arg("enabled") == "true") : false;
    extern void saveWeeklyRebootConfig(bool enabled);
    saveWeeklyRebootConfig(en);
    serverApp.send(200, "text/plain", "OK");
  });

  serverApp.on("/api/sysinfo", HTTP_GET, []() {
    registrarActividadWeb();
    unsigned long seg = millis() / 1000;
    unsigned long dias = seg / 86400;
    unsigned long hrs = (seg % 86400) / 3600;
    unsigned long mins = (seg % 3600) / 60;
    unsigned long s = seg % 60;

    char uptimeStr[32];
    if (dias > 0) {
      snprintf(uptimeStr, sizeof(uptimeStr), "%lud %luh %lum", dias, hrs, mins);
    } else {
      snprintf(uptimeStr, sizeof(uptimeStr), "%luh %lum %lus", hrs, mins, s);
    }

    int rssi = WiFi.RSSI();
    int rssiPct = 0;
    if (rssi <= -100) rssiPct = 0;
    else if (rssi >= -50) rssiPct = 100;
    else rssiPct = 2 * (rssi + 100);

    uint32_t flashMb = ESP.getFlashChipSize() / (1024 * 1024);

    String json = "{";
    json += "\"free_heap\":" + String(ESP.getFreeHeap() / 1024) + ",";
    json += "\"min_heap\":" + String(ESP.getMinFreeHeap() / 1024) + ",";
    json += "\"min_free_heap\":" + String(ESP.getMinFreeHeap() / 1024) + ",";
    json += "\"max_alloc\":" + String(ESP.getMaxAllocHeap() / 1024) + ",";
    json += "\"temp_c\":" + String(temperatureRead(), 1) + ",";
    json += "\"cpu_mhz\":" + String(ESP.getCpuFreqMHz()) + ",";
    extern uint8_t getCpuUsagePercent();
    json += "\"cpu_usage\":" + String(getCpuUsagePercent()) + ",";
    json += "\"flash_size_mb\":" + String(flashMb) + ",";
    json += "\"wifi_rssi\":" + String(rssi) + ",";
    json += "\"wifi_pct\":" + String(rssiPct) + ",";
    json += "\"wifi_ssid\":\"" + escapeJsonString(WiFi.SSID()) + "\",";
    json += "\"ssid\":\"" + escapeJsonString(WiFi.SSID()) + "\",";
    json += "\"wifi_ch\":" + String(WiFi.channel()) + ",";
    json += "\"channel\":" + String(WiFi.channel()) + ",";
    json += "\"uptime_sec\":" + String(seg) + ",";
    json += "\"uptime\":\"" + String(uptimeStr) + "\",";
    json += "\"spot_user\":\"" + escapeJsonString(spot_user) + "\",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
    json += "\"mdns\":\"" + escapeJsonString(mdns_name) + "\",";
    json += "\"chip_model\":\"" + String(ESP.getChipModel()) + "\",";
    json += "\"firmware_version\":\"" STPRO_VERSION "\",";

    json += "\"ota_max\":" + String(stproOtaMaxBytes()) + ",";
    json += "\"bin_name\":\"" + stproBinName() + "\",";
    extern bool spotify_reauth_needed;
    json += "\"spot_reauth\":" + String(spotify_reauth_needed ? "true" : "false") + ",";

    {
      extern time_t lastSpotifyTokenRefreshEpoch;
      String tr = "";
      if (lastSpotifyTokenRefreshEpoch > 1700000000) {
        struct tm tmR; time_t ep = lastSpotifyTokenRefreshEpoch; localtime_r(&ep, &tmR);
        char b[20]; snprintf(b, sizeof(b), "%02d-%02d %02d:%02d:%02d", tmR.tm_mon + 1, tmR.tm_mday, tmR.tm_hour, tmR.tm_min, tmR.tm_sec);
        tr = b;
      }
      json += "\"spot_token_refresh\":\"" + tr + "\",";
    }
    extern String spot_uid;
    json += "\"spot_uid\":\"" + escapeJsonString(spot_uid) + "\",";
    extern String getHealthAlertsJsonFields();
    json += getHealthAlertsJsonFields();
    json += "\"version\":\"" STPRO_VERSION "\"";
    json += "}";
    serverApp.send(200, "application/json", json);
  });

  serverApp.on("/logs", HTTP_GET, []() {
    registrarActividadWeb();
    serverApp.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
    serverApp.send_P(200, "text/html; charset=utf-8", html_logs_viewer, sizeof(html_logs_viewer) - 1);
  });

  serverApp.on("/api/activity", HTTP_GET, []() {
    extern String getActivityLogsJson();
    serverApp.send(200, "application/json", getActivityLogsJson());
  });

  serverApp.on("/api/logs", HTTP_GET, []() {
    registrarActividadWeb();
    extern String getSystemLogsJson();
    serverApp.send(200, "application/json", getSystemLogsJson());
  });

  serverApp.on("/api/reboot", HTTP_POST, []() {
    registrarActividadWeb();
    serverApp.send(200, "application/json", "{\"status\":\"OK\"}");
    delay(600);
    ESP.restart();
  });

  serverApp.on("/api/export_nvs", HTTP_GET, []() {
    registrarActividadWeb();
    extern String exportarMemoriaJson();
    serverApp.send(200, "application/json", exportarMemoriaJson());
  });

  serverApp.on("/api/import_nvs", HTTP_POST, []() {
    registrarActividadWeb();
    if (!serverApp.hasArg("plain")) {
      serverApp.send(400, "application/json", "{\"error\":\"" + String("Missing JSON body") + "\"}");
      return;
    }
    String body = serverApp.arg("plain");
    extern bool importarMemoriaJson(const String& json);
    if (importarMemoriaJson(body)) {
      serverApp.send(200, "application/json", "{\"status\":\"OK\",\"msg\":\"" + String("Memory cloned successfully. Rebooting...") + "\"}");
      delay(1200);
      ESP.restart();
    } else {
      serverApp.send(500, "application/json", "{\"error\":\"" + String("Failed to import NVS data") + "\"}");
    }
  });

  serverApp.on("/update", HTTP_GET, []() {
    registrarActividadWeb();
    extern String getUiLanguage();
    bool isEn = (getUiLanguage() == "en");

    uint32_t otaMax = stproOtaMaxBytes();
    String desc = "Wi-Fi firmware update (" + String(ESP.getChipModel()) + ")<br>File for this unit: <b>" + stproBinName() +
                  "</b><br>OTA slot: " + String(otaMax / 1024) + " KB. A larger .bin must be flashed over USB.";
    String btnVal = "⚡ UPDATE FIRMWARE";
    String backTxt = "⬅ Back to Main App";
    String html = "<!DOCTYPE html><html><head><meta charset='utf-8'><title>SoundTouch Pro OTA " STPRO_VERSION "</title>"
                  "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                  "<style>body{background:#040608;color:#00e5ff;font-family:monospace;padding:20px;text-align:center}"
                  ".box{max-width:400px;margin:30px auto;background:#081018;border:1px solid #00e5ff;border-radius:8px;padding:20px;box-shadow:0 0 15px rgba(0,229,255,0.2)}"
                  "input[type=file]{background:#000;border:1px solid #0077b6;color:#fff;padding:8px;border-radius:4px;width:100%;box-sizing:border-box;margin-bottom:15px}"
                  "input[type=submit],button{background:#00e5ff;color:#000;border:none;padding:10px 20px;font-weight:bold;border-radius:4px;cursor:pointer;width:100%;font-size:14px}"
                  "a{color:#00e5ff;text-decoration:none;display:inline-block;margin-top:15px}</style></head><body>"
                  "<div class='box'><h2>📦 SOUNDTOUCH PRO OTA " STPRO_VERSION "</h2><p style='color:#aaa;font-size:12px;'>" + desc + "</p>"
                  "<form id='f' method='POST' action='/update' enctype='multipart/form-data' onsubmit='return up(event)'>"
                  "<input type='file' id='bin' name='update' accept='.bin' required><br>"
                  "<input type='submit' id='go' value='" + btnVal + "'>"
                  "</form>"

                  "<div id='pw' style='display:none;margin-top:14px;'>"
                  "<div style='background:#000;border:1px solid #0077b6;border-radius:4px;height:18px;overflow:hidden;'>"
                  "<div id='pb' style='height:100%;width:0%;background:#00e5ff;transition:width .2s;'></div></div>"
                  "<div id='pt' style='margin-top:6px;font-size:13px;color:#fff;'>0%</div></div>"
                  "<br><a href='/'>" + backTxt + "</a></div>"
                  "<script>"
                  "var EN=" + String("true") + ";var OTAMAX=" + String(otaMax) + ";"
                  "function up(ev){ev.preventDefault();var f=document.getElementById('bin').files[0];if(!f)return false;"
                  "if(OTAMAX>0&&f.size>OTAMAX){alert('This .bin ('+Math.round(f.size/1024)+' KB) does not fit in the OTA slot ('+Math.round(OTAMAX/1024)+' KB). Flash it over USB.');return false;}"
                  "var go=document.getElementById('go');go.disabled=true;go.style.opacity='0.5';"
                  "document.getElementById('pw').style.display='block';"
                  "var pb=document.getElementById('pb'),pt=document.getElementById('pt');"
                  "var fd=new FormData();fd.append('update',f,f.name);"
                  "var x=new XMLHttpRequest();x.open('POST','/update',true);"
                  "x.upload.onprogress=function(e){if(e.lengthComputable){var p=Math.round(e.loaded*100/e.total);pb.style.width=p+'%';"
                  "pt.innerText=p+'%  ('+Math.round(e.loaded/1024)+' / '+Math.round(e.total/1024)+' KB)';"
                  "if(p>=100)pt.innerText='100% - writing to flash, please wait...';}};"
                  "x.onload=function(){if(x.status==200){pb.style.background='#00ff66';"
                  "pt.innerText='✅ Done. The ESP32 is rebooting; returning to the app in 10 s...';"
                  "setTimeout(function(){location.href='/';},10000);}"
                  "else{pb.style.background='#ff3344';pt.innerText='❌ '+x.responseText;go.disabled=false;go.style.opacity='1';}};"
                  "x.onerror=function(){pb.style.background='#ffcc00';"
                  "pt.innerText='⚠️ Connection lost (the ESP32 may be rebooting). Returning in 10 s...';"
                  "setTimeout(function(){location.href='/';},10000);};"
                  "x.send(fd);return false;}"
                  "</script></body></html>";
    serverApp.send(200, "text/html", html);
  });

  serverApp.on("/update", HTTP_POST, []() {
    registrarActividadWeb();
    serverApp.sendHeader("Connection", "close");
    if (!Update.hasError()) {
      serverApp.send(200, "text/plain", "OK - SUCCESS");
      serverApp.client().flush();
      Serial.println("[OTA] Update to " STPRO_VERSION " complete. Rebooting in 2.5 s...");
      delay(2500);
      ESP.restart();
    } else {

      String errDetail = String("FAIL: ") + String(Update.errorString()) + " [Chip: " + String(ESP.getChipModel()) +
                         " | OTA slot " + String(stproOtaMaxBytes() / 1024) + " KB | expected file " + stproBinName() + "]";
      if (Update.getError() == UPDATE_ERROR_SPACE)
        errDetail = "FAIL: the .bin does not fit in the OTA slot (" + String(stproOtaMaxBytes() / 1024) + " KB). Flash it over USB.";
      serverApp.send(500, "text/plain", errDetail);
      Serial.printf("[OTA] Firmware update error: %s\n", errDetail.c_str());
    }
  }, []() {
    HTTPUpload& upload = serverApp.upload();
    if (upload.status == UPLOAD_FILE_START) {
      Serial.printf("[OTA] Receiving firmware: %s (chip: %s)\n", upload.filename.c_str(), ESP.getChipModel());
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.end(true)) {
        Serial.printf("[OTA] Firmware image written: %u bytes.\n", upload.totalSize);
      } else {
        Update.printError(Serial);
      }
    }
  });

  serverApp.on("/save_alarm", HTTP_GET, []() {
    registrarActividadWeb();
    bool en = serverApp.hasArg("enabled") ? (serverApp.arg("enabled") == "1" || serverApp.arg("enabled") == "true") : false;
    String timeStr = serverApp.hasArg("time") ? serverApp.arg("time") : "07:00";
    int preset = serverApp.hasArg("preset") ? serverApp.arg("preset").toInt() : 1;
    int vol = serverApp.hasArg("volume") ? serverApp.arg("volume").toInt() : 25;
    String spk = serverApp.hasArg("speaker") ? serverApp.arg("speaker") : "";
    int mode = serverApp.hasArg("mode") ? serverApp.arg("mode").toInt() : 3;
    String macArg = serverApp.hasArg("mac") ? serverApp.arg("mac") : "";
    int autoOff = serverApp.hasArg("auto_off") ? serverApp.arg("auto_off").toInt() : -1;
    if (spk == "" || spk == "auto") {
      extern String last_known_ip;
      spk = last_known_ip;
    }
    extern void setSpeakerAlarmConfig(String ip, bool enabled, String timeStr, int preset, int volume, int mode, String macOverride, int autoOffMin);
    extern void disableSpeakerAlarm(String ip);
    extern void deleteSpeakerAlarm(String ip, String macHint);
    if (serverApp.hasArg("delete") && serverApp.arg("delete") == "1") {
      deleteSpeakerAlarm(spk, macArg);
    } else if (en) {
      setSpeakerAlarmConfig(spk, true, timeStr, preset, vol, mode, macArg, autoOff);
    } else {
      disableSpeakerAlarm(spk);
    }
    serverApp.send(200, "application/json", "{\"status\":\"ok\"}");
  });

  serverApp.on("/save_clock_display", HTTP_GET, []() {
    registrarActividadWeb();
    bool en = serverApp.hasArg("enabled") ? (serverApp.arg("enabled") == "1" || serverApp.arg("enabled") == "true") : true;
    extern void setClockDisplayEnabled(bool enabled);
    setClockDisplayEnabled(en);
    serverApp.send(200, "application/json", "{\"status\":\"ok\"}");
  });

  // ------------------------------------------------------------------------------------------
  // SPOTIFY SIGN-IN
  //   /spotify_login            -> your own Spotify app (Client ID, with or without Client Secret)
  //   /spotify_login?mode=quick -> the built-in "1-Click" Client ID (STPRO_PUBLIC_SPOTIFY_CLIENT_ID)
  // Without a Client Secret the PKCE flow is used (code_verifier kept only in the ESP32).
  // Spotify redirects to the static bridge page (STPRO_OAUTH_REDIRECT, GitHub Pages), which only
  // forwards ?code=... back to this ESP32 (its local address travels inside "state").
  // The code is exchanged here, directly with accounts.spotify.com.
  // ------------------------------------------------------------------------------------------
  serverApp.on("/spotify_login", HTTP_GET, []() {
    registrarActividadWeb();
    bool quick = serverApp.hasArg("mode") && serverApp.arg("mode") == "quick";
    String clientId = quick ? String(STPRO_PUBLIC_SPOTIFY_CLIENT_ID) : spot_client;
    if (clientId == "") {
      serverApp.send(400, "text/html",
        "<body style='background:#000;color:#ff4444;font-family:monospace;padding:20px;'><h2>CONFIGURATION MISSING</h2>"
        "<p>Save your Spotify Client ID in the gear menu (Spotify section) before linking.</p></body>");
      return;
    }
    bool usePkce = quick || spot_secret == "";

    // state = base64url("http://<esp-ip>|<random nonce>"): the bridge page reads the address,
    // and the callback only accepts the exact state issued here (CSRF protection).
    char nonce[17];
    snprintf(nonce, sizeof(nonce), "%08lx%08lx", (unsigned long)esp_random(), (unsigned long)esp_random());
    String origin = "http://" + WiFi.localIP().toString();
    String state = base64::encode(origin + "|" + String(nonce));
    state.replace("+", "-"); state.replace("/", "_"); state.replace("=", "");
    preferencias.putString("s_state", state);

    String url = "https://accounts.spotify.com/authorize?client_id=" + urlEncode(clientId) +
                 "&response_type=code&redirect_uri=" + urlEncode(STPRO_OAUTH_REDIRECT) +
                 // "streaming" is required: without it the ZeroConf addUser (accesstoken) does not hand the
                 // session to the speaker (eSDK stays empty and presets hang in BUFFERING).
                 "&scope=user-read-playback-state%20user-modify-playback-state%20streaming%20playlist-read-private" +
                 "&show_dialog=true&state=" + state;
    if (usePkce) {
      String verifier = spotifyPkceNewVerifier();
      preferencias.putString("s_pkce", verifier);
      preferencias.putString("s_pkce_id", clientId);
      preferencias.putBool("s_pkce_q", quick);
      url += "&code_challenge_method=S256&code_challenge=" + spotifyPkceChallenge(verifier);
    } else {
      preferencias.remove("s_pkce");
    }
    serverApp.sendHeader("Location", url, true);
    serverApp.send(302, "text/plain", "");
  });

  serverApp.on("/spotify_callback", HTTP_GET, []() {
    registrarActividadWeb();
    String n_code = serverApp.arg("code");
    n_code.trim();
    if (serverApp.hasArg("error")) {
      addSystemLog("SPOTIFY", "Sign-in cancelled or refused by Spotify: " + serverApp.arg("error"));
      serverApp.send(400, "text/plain", "Spotify sign-in was cancelled or refused: " + serverApp.arg("error"));
      return;
    }
    if (n_code.length() == 0) {
      serverApp.send(400, "text/plain", "Missing parameters");
      return;
    }
    String expectedState = preferencias.getString("s_state", "");
    if (expectedState.length() == 0 || serverApp.arg("state") != expectedState) {
      addSystemLog("SPOTIFY", "Sign-in rejected: state does not match (start it again from the WebApp)");
      serverApp.send(400, "text/plain", "Sign-in session expired or invalid. Start it again from the WebApp (gear menu > Spotify).");
      return;
    }
    preferencias.remove("s_state");

    String verifier = preferencias.getString("s_pkce", "");
    String pkceClient = preferencias.getString("s_pkce_id", "");
    bool quick = preferencias.getBool("s_pkce_q", false);
    bool usePkce = verifier.length() > 0;
    if (!usePkce && (spot_client.length() == 0 || spot_secret.length() == 0)) {
      serverApp.send(400, "text/plain", "Start the sign-in from the WebApp (gear menu > Spotify).");
      return;
    }

    WiFiClientSecure cs; cs.setInsecure();
    HTTPClient hx; hx.setTimeout(8000);
    hx.begin(cs, "https://accounts.spotify.com/api/token");
    hx.addHeader("Content-Type", "application/x-www-form-urlencoded");
    String body = "grant_type=authorization_code&code=" + urlEncode(n_code) +
                  "&redirect_uri=" + urlEncode(STPRO_OAUTH_REDIRECT);
    if (usePkce) {
      body += "&client_id=" + urlEncode(pkceClient) + "&code_verifier=" + urlEncode(verifier);
    } else {
      hx.addHeader("Authorization", "Basic " + base64::encode(spot_client + ":" + spot_secret));
    }
    int c = hx.POST(body);
    String js = (c == 200) ? hx.getString() : "";
    hx.end();
    auto jget = [&](const String& k) -> String {
      int p = js.indexOf("\"" + k + "\""); if (p == -1) return "";
      int q1 = js.indexOf('"', js.indexOf(':', p) + 1); int q2 = js.indexOf('"', q1 + 1);
      return (q1 == -1 || q2 == -1) ? "" : js.substring(q1 + 1, q2);
    };
    String n_access = jget("access_token");
    String n_refresh = jget("refresh_token");
    if (n_access == "" || n_refresh == "") {
      addSystemLog("SPOTIFY", "Code exchange failed (HTTP " + String(c) + ")");
      serverApp.send(400, "text/plain", "Spotify rejected the code (check the Client ID/Secret and that the Redirect URI is exactly " STPRO_OAUTH_REDIRECT ")");
      return;
    }
    preferencias.remove("s_pkce");
    preferencias.remove("s_pkce_id");
    preferencias.remove("s_pkce_q");
    if (usePkce) {
      // remember which Client ID issued the tokens: refreshes must use the same one
      guardarConfigSpotify(pkceClient, quick ? String("") : spot_secret);
    }
    guardarModoSpotify(quick);
    addSystemLog("SPOTIFY", String("Account linked (") + (quick ? "1-Click" : (usePkce ? "own app, PKCE" : "own app, Client Secret")) + ")");

    extern void invalidarSpotifyUid();
    invalidarSpotifyUid();
    guardarTokensSpotify(n_refresh, n_access, "Spotify");
    extern void setVaultSynced(bool synced);
    setVaultSynced(true);
    serverApp.send(200, "text/html; charset=utf-8",
      "<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>Spotify OK</title></head>"
      "<body style='background:#0a0a0a; color:#0f0; text-align:center; font-family:monospace; padding:50px;'>"
      "<h2>S_TOUCH_PRO " STPRO_VERSION " IS LINKED WITH SPOTIFY</h2><p>The access tokens are stored only in the ESP32.</p><br><br>"
      "<a href='/' style='color:#0f0; border:1px solid #0f0; padding:15px; text-decoration:none;'>RETURN TO APP</a></body></html>");
  });

  MargeCloudServer::registerRoutes(serverApp);

  serverApp.onNotFound([]() {
    String uri = serverApp.uri();
    HTTPMethod method = serverApp.method();
    String espIp = WiFi.localIP().toString();
    String clientIp = serverApp.client().remoteIP().toString();
    String methodStr = (method == HTTP_GET) ? "GET" : (method == HTTP_POST) ? "POST" : (method == HTTP_PUT) ? "PUT" : (method == HTTP_DELETE) ? "DELETE" : "OTHER";

    if (!uri.startsWith("/events") && !uri.startsWith("/v1/scmudc") && !uri.startsWith("/stats")) {
      Serial.printf("[HTTP IN] %s %s from %s\n", methodStr.c_str(), uri.c_str(), clientIp.c_str());
    }

    if (uri.startsWith("/marge/")) {
      int d = uri.indexOf("/device/");
      if (d == -1) d = uri.indexOf("/devices/");
      if (d != -1) {
        int s = uri.indexOf('/', d + 1) + 1;
        int e = uri.indexOf('/', s);
        String id = uri.substring(s, e == -1 ? uri.length() : e);
        id.toUpperCase();
        bool hex12 = (id.length() == 12);
        for (unsigned int k = 0; hex12 && k < id.length(); k++) if (!isxdigit(id[k])) hex12 = false;
        if (hex12) {
          bool alive = false;
          for (int i = 0; i < radarSpeakerCount; i++)
            if (radarSpeakers[i].mac == id && radarSpeakers[i].ip == clientIp) { alive = !radarSpeakers[i].isOffline; break; }
          if (!alive) {
            registerRadarSpeaker(clientIp, "", id);
            { extern void ssdpKickDiscovery(); ssdpKickDiscovery(); }
            addSystemLog("RADAR", "🔎 Speaker " + id + " reported itself to Marge from " + clientIp + " -> added to the radar");
          }
        }
      }
    }

    if (uri.startsWith("/preset/") && uri.endsWith(".mp3")) { serveSilentMp3(serverApp); return; }

    if (isSpotifyTrueTarget(clientIp)) {
      noteSpotifyTrueRequest(methodStr, uri);

      serverApp.sendHeader("auth_token", "stpro-auth");

      if ((uri.startsWith("/auth/") || uri.indexOf("/oauth/device/") != -1) && uri.indexOf("/token") != -1) {

        asegurarSpotifyToken();
        long tokRemain = (long)(spotifyTokenExpiresAt - millis()) / 1000L;
        if (spot_access.length() && tokRemain < 900) {
          spotifyTokenExpiresAt = millis();
          asegurarSpotifyToken();
          tokRemain = (long)(spotifyTokenExpiresAt - millis()) / 1000L;
        }
        long tokExp = tokRemain - 120;
        if (tokExp < 60) tokExp = 60;
        String j = "{\"access_token\":\"" + spot_access + "\",\"token_type\":\"Bearer\",\"expires_in\":" + String(tokExp) + "}";
        serverApp.sendHeader("Content-Type", "application/json");
        serverApp.send(spot_access.length() ? 200 : 503, "application/json", spot_access.length() ? j : String("{}"));
        String inBody = serverApp.arg("plain");
        if (inBody.length() > 160) inBody = inBody.substring(0, 160);

        static std::map<String, unsigned long> tokLogMs;
        unsigned long& tl = tokLogMs[clientIp];
        if (!spot_access.length() || tl == 0 || millis() - tl > 3600000UL) {
          tl = millis();
          addSystemLog("CLOUD", "🧪 Native Spotify: token sent to " + clientIp + " (" + methodStr + " " + uri + ") -> " +
                       (spot_access.length() ? ("OK, valid " + String(tokExp / 60) + " min") : String("no token")) + " | body: " + inBody +
                       " (next ones not logged for 60 min)");
        }
        return;
      }

      if (uri.indexOf("streaming_token") != -1) {

        serverApp.sendHeader("auth_token", "stpro-auth");
        serverApp.sendHeader("Authorization", "stpro-auth");
        String x = "{\"auth_token\":\"stpro-auth\",\"token\":\"stpro-auth\",\"url\":\"http://" + espIp + "/auth\"}";
        serverApp.send(200, "application/json", x);
        addSystemLog("CLOUD", "🧪 Spotify nativo: streaming_token (JSON auth_token) entregado a " + clientIp);
        return;
      }
      if (false) {
        String x = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                   "<AuthServerInfo><url>http://" + espIp + "/auth</url><token>stpro-auth</token></AuthServerInfo>";

        serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
        serverApp.send(200, "application/xml", x);
        addSystemLog("CLOUD", "🧪 Spotify nativo: AuthServerInfo (streaming_token) entregado a " + clientIp + " -> url http://" + espIp + "/auth");
        return;
      }

      if (method == HTTP_POST && uri.indexOf("/device") != -1 && uri.indexOf("/presets") == -1 &&
          uri.indexOf("/recent") == -1 && uri.indexOf("streaming_token") == -1) {
        serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
        serverApp.send(201, "application/vnd.bose.streaming-v1.2+xml",
                       "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?><adddeviceresponse><margetoken>stpro-auth</margetoken></adddeviceresponse>");
        addSystemLog("CLOUD", "🧪 Native Spotify: device registration (" + uri + ") -> margetoken sent to " + clientIp);
        return;
      }

      if (uri.indexOf("provider_settings") != -1) {
        serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
        serverApp.send(200, "application/vnd.bose.streaming-v1.2+xml",
                       "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?><providerSettings></providerSettings>");
        return;
      }

      if (method == HTTP_POST && uri.indexOf("/recent") != -1) {
        String body = serverApp.arg("plain");
        serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
        serverApp.send(201, "application/vnd.bose.streaming-v1.2+xml", body.length() ? body : String("<?xml version=\"1.0\" encoding=\"UTF-8\" ?><recent/>"));
        return;
      }
      if (uri.indexOf("authserver") != -1 || uri.indexOf("authServer") != -1 || uri.indexOf("auth_server") != -1) {
        String x = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                   "<authServerInfoResponse><authServerInfo><url>http://" + espIp + "/auth</url>"
                   "<token>stpro-auth</token></authServerInfo></authServerInfoResponse>";
        serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
        serverApp.send(200, "application/xml", x);
        addSystemLog("CLOUD", "🧪 Spotify nativo: AuthServerInfo entregado a " + clientIp + " (" + uri + ")");
        return;
      }
    }

    if (uri == "/marge" || uri == "/marge/") {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><marge><status>success</status></marge>");
      return;
    }

    if (uri.indexOf("power_on") != -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", "<status>success</status>");
      extern void queueZeroConfPrime(const String& ip);
      queueZeroConfPrime(clientIp);
      return;
    }

    if (uri.indexOf("/bmx") != -1 && uri.indexOf("token") == -1) {
      extern bool bmxRegistryDelivered;
      bmxRegistryDelivered = true;
      String json = "{\n"
                    "  \"_links\": { \"bmx_services_availability\": { \"href\": \"../servicesAvailability\" } },\n"
                    "  \"askAgainAfter\": 604800000,\n"
                    "  \"bmx_services\": [\n"
                    "    {\n"
                    "      \"id\": { \"name\": \"LOCAL_INTERNET_RADIO\", \"value\": 11 },\n"
                    "      \"baseUrl\": \"http://" + espIp + "/radio\",\n"
                    "      \"_links\": { \"bmx_token\": { \"href\": \"/token\" }, \"self\": { \"href\": \"/\" } },\n"
                    "      \"askAdapter\": false,\n"
                    "      \"authenticationModel\": { \"anonymousAccount\": { \"autoCreate\": true, \"enabled\": true } },\n"
                    "      \"streamTypes\": [\"liveRadio\"],\n"
                    "      \"assets\": { \"name\": \"Hybrid Radio\" }\n"
                    "    }\n"
                    "  ]\n"
                    "}";
      serverApp.sendHeader("Content-Type", "application/json");
      serverApp.send(200, "application/json", json);
      return;
    }

    if (uri.indexOf("streaming_token") != -1) {
      extern bool bmxRegistryDelivered;
      bmxRegistryDelivered = true;
      String xmlToken = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                        "<token>\n"
                        "    <accessToken>stpro-token-" + String(millis() / 1000) + "</accessToken>\n"
                        "    <tokenType>Bearer</tokenType>\n"
                        "    <expiresIn>86400</expiresIn>\n"
                        "</token>";
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", xmlToken);
      Serial.printf("[CLOUD] Streaming token XML sent to %s\n", clientIp.c_str());
      return;
    }

    if (uri.indexOf("token") != -1) {
      serverApp.sendHeader("Content-Type", "application/json");
      serverApp.send(200, "application/json", "{\"token\":\"hybrid_token_ok\",\"expiresIn\":86400,\"access_token\":\"hybrid_token_ok\",\"token_type\":\"Bearer\"}");
      Serial.println("[CLOUD] BMX token (JSON) sent.");
      return;
    }

    if (uri.indexOf("servicesAvailability") != -1) {
      serverApp.sendHeader("Content-Type", "application/json");
      serverApp.send(200, "application/json", "{\"servicesAvailability\":[{\"serviceId\":11,\"available\":true}]}");
      Serial.println("[CLOUD] ServicesAvailability sent.");
      return;
    }

    if (uri == "/radio" || uri == "/radio/") {
      serverApp.sendHeader("Content-Type", "application/json");
      serverApp.send(200, "application/json", "{\"status\":\"ok\"}");
      return;
    }

    if (method == HTTP_POST && uri.indexOf("/device") != -1 && uri.indexOf("/presets") == -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(201, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><status>success</status>");
      Serial.println("[CLOUD] Device registration answered (201 Created).");
      return;
    }

    if ((method == HTTP_POST || method == HTTP_PUT) && (uri.indexOf("preset") != -1 || uri.indexOf("Preset") != -1)) {
      String body = serverApp.arg("plain");
      Serial.printf("[PRESET HOLD] Save request from %s (URI: %s)\n", clientIp.c_str(), uri.c_str());

      int presetId = 0;
      int pIdx = body.indexOf("id=\"");
      if (pIdx == -1) pIdx = body.indexOf("id='");
      if (pIdx != -1) {
        presetId = body.substring(pIdx + 4, body.indexOf("\"", pIdx + 4)).toInt();
        if (presetId == 0) presetId = body.substring(pIdx + 4, body.indexOf("'", pIdx + 4)).toInt();
      }
      if (presetId == 0) {
        int pnIdx = body.indexOf("<presetNumber>");
        if (pnIdx != -1) {
          presetId = body.substring(pnIdx + 14, body.indexOf("</presetNumber>", pnIdx)).toInt();
        }
      }
      if (presetId == 0) {
        for (int p = 1; p <= 6; p++) {
          if (uri.endsWith("/" + String(p)) || uri.indexOf("/preset/" + String(p)) != -1 || uri.indexOf("/presets/" + String(p)) != -1) {
            presetId = p;
            break;
          }
        }
      }

      if (presetId >= 1 && presetId <= 6 && !STPRO_BOSE_ONLY) {
        presetId = 0;
      }

      extern bool isPresetPushEcho(const String& ip);
      if (presetId >= 1 && presetId <= 6 && isPresetPushEcho(clientIp)) {
        static unsigned long lastEchoLogMs = 0;
        if (millis() - lastEchoLogMs > 10000UL) {
          lastEchoLogMs = millis();
          addSystemLog("PRESET", "Preset " + String(presetId) + " notice from " + clientIp +
                       " = echo of a save made by the ESP32: ignored");
        }
        presetId = 0;
      }

      if (presetId >= 1 && presetId <= 6) {
        HTTPClient hNp;
        hNp.begin("http://" + clientIp + ":8090/nowPlaying");
        hNp.setTimeout(2500);
        if (hNp.GET() == 200) {
          String npXml = hNp.getString();
          int sIdx = npXml.indexOf("source=\"");
          String npSrc = "";
          if (sIdx != -1) {
            npSrc = npXml.substring(sIdx + 8, npXml.indexOf("\"", sIdx + 8));
          }

          String npLoc = "";
          int lIdx = npXml.indexOf("location=\"");
          if (lIdx != -1) {
            npLoc = npXml.substring(lIdx + 10, npXml.indexOf("\"", lIdx + 10));
          }

          String npName = "";
          int nIdx = npXml.indexOf("<itemName>");
          if (nIdx != -1) {
            npName = npXml.substring(nIdx + 10, npXml.indexOf("</itemName>", nIdx));
          } else {
            int tIdx = npXml.indexOf("<track>");
            if (tIdx != -1) npName = npXml.substring(tIdx + 7, npXml.indexOf("</track>", tIdx));
          }
          if (npName == "") npName = "Preset " + String(presetId);

          if (npSrc == "SPOTIFY" && npLoc.indexOf("/playback/") != -1) {
            String b64 = npLoc.substring(npLoc.lastIndexOf('/') + 1);
            while (b64.length() % 4 != 0) b64 += "=";
            unsigned char out[257]; size_t olen = 0;
            int b64rc = mbedtls_base64_decode(out, sizeof(out) - 1, &olen, (const unsigned char*)b64.c_str(), b64.length());

            if (b64rc != 0) olen = 0;
            if (olen > 0) {
              if (olen >= sizeof(out)) olen = sizeof(out) - 1;
              out[olen] = '\0';
              npLoc = String((char*)out);
            }
          }

          bool saveImgSet = false; String saveImg = "";
          {
            String espBase = "http://" + WiFi.localIP().toString() + "/";
            if (npLoc.startsWith(espBase + "station.mp3?")) {
              auto argOf = [&](const String& key) -> String {
                int a = npLoc.indexOf(key + "=");
                if (a == -1) return "";
                a += key.length() + 1;
                int b = npLoc.indexOf('&', a);
                String v = npLoc.substring(a, b == -1 ? npLoc.length() : b);
                v.replace("&amp;", "&");
                String o = "";
                for (unsigned i = 0; i < v.length(); i++) {
                  char c = v[i];
                  if (c == '%' && i + 2 < v.length()) { o += (char)strtol(v.substring(i + 1, i + 3).c_str(), nullptr, 16); i += 2; }
                  else if (c == '+') o += ' ';
                  else o += c;
                }
                return o;
              };
              String su = argOf("u"), sn = argOf("n"), si = argOf("i");
              if (su.length()) {
                npLoc = su; npSrc = "RADIO"; if (sn.length()) npName = sn;
                saveImgSet = true; saveImg = (si.startsWith("http://") || si.startsWith("https://")) ? si : "";
              }
            } else if (npLoc.startsWith(espBase + "preset/") && npLoc.endsWith(".mp3")) {
              int srcSlot = npLoc.substring((espBase + "preset/").length(), npLoc.length() - 4).toInt();
              extern int getPresetsMode();
              extern String getVirtualPreset(int num);
              extern String getPresetBocina(String mac, int num);
              extern String getMacFromRadar(const String& ip);
              String st = (getPresetsMode() == 1) ? getPresetBocina(getMacFromRadar(clientIp), srcSlot) : getVirtualPreset(srcSlot);
              String fSrc, fUri, fName;
              parsePresetFields(st, fSrc, fUri, fName);
              if (srcSlot >= 1 && fUri.length() && fUri.indexOf("/preset/") == -1) {
                npLoc = fUri; npSrc = fSrc;
                if (fName.length()) npName = fName;
                saveImgSet = true; saveImg = getPresetImageUrl(getMacFromRadar(clientIp), srcSlot);
              } else {
                addSystemLog("PRESET", "Preset " + String(presetId) + " notice from " + clientIp + ": STPro preset " +
                             String(srcSlot) + " is playing without a known stream: ignored");
                npLoc = "";
              }
            }
          }

          bool sameAsStored = false;

          if (npLoc != "" && !(npLoc.startsWith("spotify:") || npLoc.startsWith("http://") || npLoc.startsWith("https://"))) {
            addSystemLog("PRESET", "Preset " + String(presetId) + " notice from " + clientIp + " with invalid content ('" +
                         npLoc.substring(0, 40) + "'): ignored");
            npLoc = "";
          }
          if (npSrc != "" && npLoc != "") {
            extern int getPresetsMode();
            extern String getVirtualPreset(int num);
            extern String getPresetBocina(String mac, int num);
            extern String getMacFromRadar(const String& ip);
            String stored = (getPresetsMode() == 1) ? getPresetBocina(getMacFromRadar(clientIp), presetId) : getVirtualPreset(presetId);
            sameAsStored = (stored.indexOf("|" + npLoc + "|") != -1);
            if (sameAsStored) {
              addSystemLog("PRESET", "Preset " + String(presetId) + " notice from " + clientIp +
                           ": already stores '" + npName + "' -> no change");
            }
          }
          if (npSrc != "" && npLoc != "" && !sameAsStored) {

            if (saveImgSet) setPresetImageUrl(getMacFromRadar(clientIp), presetId, saveImg);
            storePresetRespectingMode(clientIp, "", presetId, npLoc, npName, npSrc, 0, false, false, true);
            addSystemLog("PRESET", "Saved from speaker " + clientIp + " (3 s hold): slot " + String(presetId) +
                         " = '" + npName + "' (" + npSrc + ")");
            Serial.printf("[PRESET HOLD] Slot %d ('%s' - %s) saved from the speaker\n",
                          presetId, npName.c_str(), npSrc.c_str());
          }
        }
        hNp.end();
      }

      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(201, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><status>success</status>");
      return;
    }

    if ((method == HTTP_DELETE || method == HTTP_PUT) && uri.indexOf("/device") != -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><status>success</status>");
      Serial.println("[CLOUD] Account delete request answered (200 OK).");
      return;
    }

    if (uri.indexOf("update") != -1 || uri.indexOf("updates") != -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?><software_update><softwareUpdateLocation></softwareUpdateLocation></software_update>");
      return;
    }

    if (uri.indexOf("provider_settings") != -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/vnd.bose.streaming-v1.2+xml", "");
      return;
    }

    if (uri.indexOf("account") != -1 && (uri.indexOf("full") != -1 || uri.indexOf("users") != -1)) {
      extern String last_known_mac;
      extern String last_known_name;
      String reqDeviceId = "";
      int devIdx = uri.indexOf("/device/");
      if (devIdx != -1) {
        int nextSlash = uri.indexOf('/', devIdx + 8);
        reqDeviceId = (nextSlash != -1) ? uri.substring(devIdx + 8, nextSlash) : uri.substring(devIdx + 8);
      }

      String devId = reqDeviceId;
      String devName = "";
      String clientIp = serverApp.client().remoteIP().toString();
      if (devId == "" && clientIp != "" && clientIp != "0.0.0.0") {
        HTTPClient hInfo;
        hInfo.setConnectTimeout(1500);
        hInfo.setTimeout(2200);
        hInfo.begin("http://" + clientIp + ":8090/info");
        if (hInfo.GET() == 200) {
          String info = hInfo.getString();
          int a = info.indexOf("deviceID=\"");
          if (a != -1) { a += 10; int b = info.indexOf('"', a); if (b != -1) devId = info.substring(a, b); }
          int n1 = info.indexOf("<name>");
          if (n1 != -1) { n1 += 6; int n2 = info.indexOf("</name>", n1); if (n2 != -1) devName = info.substring(n1, n2); }
        }
        hInfo.end();
      }

      if (devId == "" && clientIp != "") {
        devId = normalizeMacStr(getMacFromRadar(clientIp));
        if (devId.length() < 6) devId = normalizeMacStr(getStoredMacForIp(clientIp));
        if (devId.length() < 6) devId = "";
      }
      if (devName == "" && clientIp != "") {
        for (int ri = 0; ri < radarSpeakerCount; ri++) {
          if (radarSpeakers[ri].ip == clientIp && radarSpeakers[ri].name != "") { devName = radarSpeakers[ri].name; break; }
        }
      }
      if (devId == "") {
        devId = "UNKNOWN";
        Serial.printf("[CLOUD] account/full: no deviceID for %s (/info did not answer and it is not in the radar/NVS)\n", clientIp.c_str());
      }
      if (devName == "") devName = "Bose Speaker";

      String reqAcc = bose_account_id;
      {
        int ai = uri.indexOf("/account/");
        if (ai != -1) {
          int ae = uri.indexOf('/', ai + 9);
          String a = (ae != -1) ? uri.substring(ai + 9, ae) : uri.substring(ai + 9);
          bool digits = a.length() >= 4 && a.length() <= 20;
          for (unsigned q = 0; q < a.length() && digits; q++) if (!isDigit(a[q])) digits = false;
          if (digits) reqAcc = a;
        }
      }
      String fullXml = MargeCloudServer::buildAccountFullXml(reqAcc, espIp, devId, devName,
                                                             isSpotifyTrueTarget(clientIp) ? ((spot_uid.length() > 0) ? spot_uid : spot_user) : String(""));

      if (isSpotifyTrueTarget(clientIp)) {
        String spUser = (spot_uid.length() > 0) ? spot_uid : spot_user;
        String spSrc = "    <source id=\"10005\" type=\"Audio\">\n"
                       "      <credential type=\"token_version_3\">stpro-spotify</credential>\n"
                       "      <username>" + escapeXmlString(spUser) + "</username>\n"
                       "      <sourceproviderid>7</sourceproviderid>\n"
                       "    </source>\n";
        int sEnd = fullXml.indexOf("  </sources>");
        if (sEnd != -1 && spUser.length() > 0) {
          fullXml = fullXml.substring(0, sEnd) + spSrc + fullXml.substring(sEnd);
          addSystemLog("CLOUD", "🧪 Native Spotify: account/full with SPOTIFY source (user '" + spUser + "') to " + clientIp);
        } else if (spUser.length() == 0) {
          addSystemLog("CLOUD", "🧪 Native Spotify: no Spotify account linked; source not added");
        }
      }
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", fullXml);
      Serial.printf("[CLOUD] Full account profile sent to %s (DeviceID: %s)\n",
                    serverApp.client().remoteIP().toString().c_str(), devId.c_str());
      return;
    }

    if (uri.indexOf("account") != -1 || uri.indexOf("Account") != -1) {
      String xmlAcc = "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n"
                      "<margeAccount>\n"
                      "  <margeAccountUUID>" + bose_account_id + "</margeAccountUUID>\n"
                      "  <margeAuthToken>" + bose_account_id + "</margeAuthToken>\n"
                      "</margeAccount>";
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", xmlAcc);
      return;
    }

    if (uri.indexOf("sourceprovider") != -1 || uri.indexOf("sourceProviders") != -1) {
      extern bool bmxRegistryDelivered;
      bmxRegistryDelivered = true;
      String xmlSp = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                     "<sourceProviders>\n"
                     "    <sourceprovider id=\"2\">\n"
                     "        <name>INTERNET_RADIO</name>\n"
                     "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                     "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                     "    </sourceprovider>\n"
                     "    <sourceprovider id=\"7\">\n"
                     "        <name>SPOTIFY</name>\n"
                     "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                     "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                     "    </sourceprovider>\n"
                     "    <sourceprovider id=\"9\">\n"
                     "        <name>AUX</name>\n"
                     "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                     "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                     "    </sourceprovider>\n"
                     "    <sourceprovider id=\"11\">\n"
                     "        <name>LOCAL_INTERNET_RADIO</name>\n"
                     "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                     "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                     "    </sourceprovider>\n"
                     "    <sourceprovider id=\"25\">\n"
                     "        <name>TUNEIN</name>\n"
                     "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                     "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                     "    </sourceprovider>\n"
                     "</sourceProviders>";
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", xmlSp);
      Serial.println("[CLOUD] SourceProviders sent.");
      return;
    }

    if (uri.indexOf("sources") != -1 || uri.indexOf("Sources") != -1) {
      String xmlSources = "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n"
                          "<sources>\n"
                          "  <sourceItem source=\"SPOTIFY\" sourceAccount=\"" + escapeXmlString(spot_user) + "\" status=\"READY\" isLocal=\"false\" />\n"
                          "  <sourceItem source=\"INTERNET_RADIO\" sourceAccount=\"\" status=\"READY\" isLocal=\"false\" />\n"
                          "  <sourceItem source=\"LOCAL_INTERNET_RADIO\" sourceAccount=\"\" status=\"READY\" isLocal=\"false\" />\n"
                          "  <sourceItem source=\"AUX\" sourceAccount=\"\" status=\"READY\" isLocal=\"true\" />\n"
                          "</sources>";
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", xmlSources);
      return;
    }

    if (uri.indexOf("presets") != -1 || uri.indexOf("Presets") != -1) {
      String xmlPresets = "<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n<presets>";
      for (int i = 1; i <= 6; i++) {
        xmlPresets += "<preset id=\"" + String(i) + "\"><contentItem source=\"LOCAL_INTERNET_RADIO\" location=\"http://" + espIp + "/preset/" + String(i) + ".mp3\" type=\"stationurl\"><itemName>Preset " + String(i) + "</itemName></contentItem></preset>";
      }
      xmlPresets += "</presets>";
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", xmlPresets);
      return;
    }

    if (uri.indexOf("recents") != -1 || uri.indexOf("Recents") != -1) {
      serverApp.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      serverApp.send(200, "application/xml", "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><recents></recents>");
      return;
    }

    if (uri.startsWith("/events") || uri.startsWith("/v1/scmudc") || uri.startsWith("/stats") || uri.startsWith("/radio")) {
      serverApp.send(200, "text/plain", "OK");
      return;
    }

    Serial.printf("[HTTP 404] Not found: %s\n", uri.c_str());
    serverApp.send(404, "text/plain", "404 Not Found");
  });

#if STPRO_WEBUI_GZIP
  {
    static const char* hdrKeys[] = { "Accept-Encoding" };
    serverApp.collectHeaders(hdrKeys, 1);
  }
#endif
  serverApp.begin();
  Serial.println("[SERVER] HTTP server listening on port 80 (local cloud routes active).");
}

unsigned long lastAlarmCheckMs = 0;
#define ALARM_GRACE_MINUTES 3

void loopAlarmCheck() {
  unsigned long now = millis();

  for (int i = (int)activeAlarmRamps.size() - 1; i >= 0; i--) {
    AlarmRampState &ramp = activeAlarmRamps[i];

    if (ramp.armed) {
      bool playReady = gabboListener.isSpeakerInPlayState(ramp.speakerIp);
      if (playReady || (now - ramp.startMs >= 15000UL)) {
        ramp.armed = false;
        ramp.lastStepMs = now;
        ramp.lastPostMs = now;
        Serial.printf("[ALARM RAMP] Speaker %s ready (%s). Raising volume (%d%% -> %d%%).\n",
                      ramp.speakerIp.c_str(), playReady ? "PLAY_STATE" : "15 s fallback",
                      ramp.currentVol, ramp.targetVol);
      } else {
        continue;
      }
    }

    if (now - ramp.startMs >= 12000UL) {
      if ((now - ramp.startMs >= 20000UL) && gabboListener.isSpeakerInStandby(ramp.speakerIp)) {
        Serial.printf("[ALARM RAMP] Speaker %s went to STANDBY. Ramp cancelled.\n",
                      ramp.speakerIp.c_str());
        activeAlarmRamps.erase(activeAlarmRamps.begin() + i);
        continue;
      }

      int wsVol = -1;
      bool wsMute = false;
      unsigned long wsVolMs = 0;
      if (gabboListener.getSpeakerVolumeEvent(ramp.speakerIp, wsVol, wsMute, wsVolMs)) {

        if ((long)(wsVolMs - ramp.startMs) >= 8000L && (long)(wsVolMs - ramp.lastPostMs) >= 1500L) {
          if (wsMute) {
            Serial.printf("[ALARM RAMP] Mute detected on %s. Ramp cancelled.\n",
                          ramp.speakerIp.c_str());
            activeAlarmRamps.erase(activeAlarmRamps.begin() + i);
            continue;
          }
          if (wsVol >= 0 && wsVol != ramp.lastPostedVol && abs(wsVol - ramp.currentVol) > 1) {
            Serial.printf("[ALARM RAMP] Manual volume change on %s (vol=%d%%, ramp=%d%%). Ramp cancelled.\n",
                          ramp.speakerIp.c_str(), wsVol, ramp.currentVol);
            activeAlarmRamps.erase(activeAlarmRamps.begin() + i);
            continue;
          }
        }
      }
    }

    if (now - ramp.lastStepMs >= 2000) {
      ramp.lastStepMs = now;
      if (ramp.currentVol < ramp.targetVol) {
        ramp.currentVol++;
        ramp.lastPostedVol = ramp.currentVol;
        ramp.lastPostMs = millis();
        HTTPClient httpVol;
        httpVol.begin("http://" + ramp.speakerIp + ":8090/volume");
        httpVol.setTimeout(1500);
        httpVol.addHeader("Content-Type", "text/xml");
        httpVol.POST("<volume>" + String(ramp.currentVol) + "</volume>");
        httpVol.end();
        ramp.lastPostMs = millis();
        Serial.printf("[ALARM RAMP] Volume %d%% on %s\n",
                      ramp.currentVol, ramp.speakerIp.c_str());
      } else {
        Serial.printf("[ALARM RAMP] Target volume reached (%d%%) on %s\n",
                      ramp.targetVol, ramp.speakerIp.c_str());
        activeAlarmRamps.erase(activeAlarmRamps.begin() + i);
      }
    }
  }

  if (now - lastAlarmCheckMs < 3000) return;
  lastAlarmCheckMs = now;

  extern std::map<String, SpeakerAlarm> speakerAlarms;
  extern void disableSpeakerAlarm(String ip);

  if (speakerAlarms.empty()) return;

  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 10)) {
    return;
  }

  char curTimeBuf[6];
  snprintf(curTimeBuf, sizeof(curTimeBuf), "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
  String curTimeStr = String(curTimeBuf);
  int curMinuteId = timeinfo.tm_hour * 60 + timeinfo.tm_min;

  std::vector<String> alarmKeys;
  for (auto const& pair : speakerAlarms) {
    alarmKeys.push_back(pair.first);
  }

  for (const String& spkIp : alarmKeys) {
    if (speakerAlarms.find(spkIp) == speakerAlarms.end()) continue;
    SpeakerAlarm &al = speakerAlarms[spkIp];

    if (!al.enabled || al.timeStr.length() < 5) continue;

    if (curTimeStr != al.timeStr && al.lastTriggerMinute != -1) {
      al.lastTriggerMinute = -1;
    }

    if (al.mode == 2 && (timeinfo.tm_wday == 0 || timeinfo.tm_wday == 6)) {
      continue;
    }

    int alarmMinuteId = al.timeStr.substring(0, 2).toInt() * 60 + al.timeStr.substring(3, 5).toInt();
    int minutesLate = curMinuteId - alarmMinuteId;
    bool inFireWindow = (minutesLate >= 0 && minutesLate <= ALARM_GRACE_MINUTES);

    if (inFireWindow && al.lastFiredYday != timeinfo.tm_yday && curMinuteId != al.lastTriggerMinute) {
      al.lastTriggerMinute = curMinuteId;
      al.lastFiredYday = timeinfo.tm_yday;
      if (minutesLate > 0) {
        Serial.printf("[ALARM] Alarm for %s fired %d min late (tolerance window).\n",
                      spkIp.c_str(), minutesLate);
      }
      int firePreset = al.preset;
      int fireVol = al.volume;
      int fireMode = al.mode;
      String fireMac = al.mac;
      int fireAutoOff = al.autoOffMin;

      Serial.printf("\n[ALARM] Firing on %s (MAC:%s) at %s (mode %d, day %d)\n",
                    spkIp.c_str(), fireMac.c_str(), curTimeStr.c_str(), fireMode, timeinfo.tm_wday);
      extern void addSystemLog(const String& tag, const String& msg);
      addSystemLog("ALARM", "ALARM FIRED. Speaker: " + spkIp + " (" + curTimeStr + ") | Preset: " + String(firePreset) + " | Vol: " + String(fireVol) + "%");

      if (fireMode == 1) {
        extern void deleteSpeakerAlarm(String ip, String macHint);
        deleteSpeakerAlarm(spkIp, fireMac);
      }

      String targetSpk = spkIp;
      extern String getStoredIpForMac(const String& mac);
      if (fireMac.length() >= 6) {
        String latestIp = getStoredIpForMac(fireMac);
        if (latestIp.length() >= 7 && latestIp != targetSpk) {
          targetSpk = latestIp;
        }
      }
      if (targetSpk == "" || targetSpk == "auto") {
        targetSpk = last_known_ip;
      }
      if (targetSpk == "" || targetSpk == "0.0.0.0" || targetSpk.indexOf('.') == -1) {
        Serial.printf("[ALARM] No valid IP for speaker %s.\n", spkIp.c_str());
        continue;
      }

      {
        HTTPClient hn;
        hn.begin("http://" + targetSpk + ":8090/nowPlaying");
        hn.setTimeout(2000);
        String np = (hn.GET() == 200) ? hn.getString() : "";
        hn.end();
        bool yaSuena = np.length() && np.indexOf("source=\"STANDBY\"") == -1 && np.indexOf("source=\"INVALID_SOURCE\"") == -1 &&
                       (np.indexOf("<playStatus>PLAY_STATE</playStatus>") != -1 || np.indexOf("<playStatus>BUFFERING_STATE</playStatus>") != -1);
        if (yaSuena) {
          int si = np.indexOf("source=\"");
          String src = (si != -1) ? np.substring(si + 8, np.indexOf('"', si + 8)) : String("?");
          addSystemLog("ALARM", "⏭️ Alarm skipped on " + targetSpk + ": the speaker was already playing (" + src + "), someone is there");
          continue;
        }
      }

      int startVol = (fireVol > 0 && fireVol < 25) ? fireVol : 25;
      String startVolXml = "<volume>" + String(startVol) + "</volume>";
      Serial.printf("[ALARM] Setting start volume to %d%% on %s...\n", startVol, targetSpk.c_str());
      HTTPClient httpVol;
      httpVol.begin("http://" + targetSpk + ":8090/volume");
      httpVol.setTimeout(2000);
      httpVol.addHeader("Content-Type", "text/xml");
      int volCode = httpVol.POST(startVolXml);
      httpVol.end();

      if (volCode <= 0 && fireMac.length() >= 6) {
        extern String discoverSpeakerIpByMac(const String& targetMac);
        Serial.printf("[ALARM] IP %s did not answer (code %d). Looking for the speaker by MAC (%s) via SSDP...\n",
                      targetSpk.c_str(), volCode, fireMac.c_str());
        String rescuedIp = discoverSpeakerIpByMac(fireMac);
        if (rescuedIp.length() >= 7 && rescuedIp != targetSpk) {
          Serial.printf("[ALARM] Speaker found at new IP %s. Re-sending start volume %d%%...\n", rescuedIp.c_str(), startVol);
          targetSpk = rescuedIp;
          extern void reconcileSpeakerDhcpByMac(const String& mac, const String& newIp, const String& spkName);
          reconcileSpeakerDhcpByMac(fireMac, rescuedIp, "SoundTouch Alarm");
          if (speakerAlarms.find(targetSpk) != speakerAlarms.end()) {
            speakerAlarms[targetSpk].lastTriggerMinute = curMinuteId;
            speakerAlarms[targetSpk].lastFiredYday = timeinfo.tm_yday;
          }
          HTTPClient httpVol2;
          httpVol2.begin("http://" + targetSpk + ":8090/volume");
          httpVol2.setTimeout(2000);
          httpVol2.addHeader("Content-Type", "text/xml");
          httpVol2.POST(startVolXml);
          httpVol2.end();
        }
      }
      delay(300);

      extern void noteCommandOrigin(const String& speakerIp, const String& origin);
      noteCommandOrigin(targetSpk, "Alarm " + curTimeStr);
      triggerPresetPlayback(firePreset, targetSpk);
      Serial.printf("[ALARM] Preset %d started on %s\n", firePreset, targetSpk.c_str());
      extern void scheduleAlarmRetryCheck(const String& ip, int preset);
      scheduleAlarmRetryCheck(targetSpk, firePreset);
      extern void armAlarmAutoOff(const String& ip, int minutes);
      armAlarmAutoOff(targetSpk, fireAutoOff);

      if (fireVol > startVol) {
        for (int r = (int)activeAlarmRamps.size() - 1; r >= 0; r--) {
          if (activeAlarmRamps[r].speakerIp == targetSpk) {
            activeAlarmRamps.erase(activeAlarmRamps.begin() + r);
          }
        }
        AlarmRampState newRamp;
        newRamp.speakerIp = targetSpk;
        newRamp.currentVol = startVol;
        newRamp.targetVol = fireVol;
        newRamp.startMs = millis();
        newRamp.lastStepMs = newRamp.startMs;
        newRamp.armed = true;
        newRamp.lastPostedVol = startVol;
        newRamp.lastPostMs = newRamp.startMs;
        activeAlarmRamps.push_back(newRamp);
        Serial.printf("[ALARM] Volume ramp armed on %s (%d%% -> %d%%; waiting for PLAY_STATE or 15 s)\n",
                      targetSpk.c_str(), startVol, newRamp.targetVol);
      }
    }
  }
}

struct AlarmRetryCheck {
  String ip;
  int preset;
  unsigned long dueMs;
  bool retried;
  unsigned long firedMs;
};
static std::vector<AlarmRetryCheck> alarmRetryChecks;

void scheduleAlarmRetryCheck(const String& ip, int preset) {
  unsigned long n = millis();
  for (auto& c : alarmRetryChecks) {
    if (c.ip == ip) { c.preset = preset; c.dueMs = n + 45000UL; c.retried = false; c.firedMs = n; return; }
  }
  alarmRetryChecks.push_back({ ip, preset, n + 45000UL, false, n });
}

void loopAlarmRetryChecks() {
  if (alarmRetryChecks.empty()) return;
  unsigned long now = millis();
  for (size_t k = 0; k < alarmRetryChecks.size(); k++) {
    AlarmRetryCheck& c = alarmRetryChecks[k];
    if ((long)(now - c.dueMs) < 0) continue;
    String src = "", st = "";
    HTTPClient h;
    h.begin("http://" + c.ip + ":8090/nowPlaying");
    h.setTimeout(1500);
    if (h.GET() == 200) {
      String np = h.getString();
      int sI = np.indexOf("source=\"");
      if (sI != -1) src = np.substring(sI + 8, np.indexOf("\"", sI + 8));
      int pI = np.indexOf("<playStatus>");
      if (pI != -1) st = np.substring(pI + 12, np.indexOf("</playStatus>", pI));
    }
    h.end();
    bool playing = (st == "PLAY_STATE" && src != "STANDBY" && src != "INVALID_SOURCE" && src.length() > 0);

    unsigned long lastPlay = gabboListener.getLastPlayStateMs(c.ip);
    bool playedSinceFire = (lastPlay != 0 && (long)(lastPlay - c.firedMs) > 0);
    if (!playing && playedSinceFire) {
      addSystemLog("ALARM", "Alarm on " + c.ip + " played and was then stopped by the user: no 2nd attempt");
      alarmRetryChecks.erase(alarmRetryChecks.begin() + k);
      return;
    }
    extern void raiseHealthAlert(uint8_t level, const String& msg);
    if (playing) {
      if (c.retried) addSystemLog("ALARM", "✅ Alarm on " + c.ip + " playing after the 2nd attempt");
      alarmRetryChecks.erase(alarmRetryChecks.begin() + k);
    } else if (!c.retried) {
      c.retried = true;
      c.dueMs = now + 45000UL;
      addSystemLog("ALARM", "⚠️ Alarm on " + c.ip + " was NOT playing after 45 s (" + (src.length() ? src : String("no answer")) +
                   (st.length() ? ("/" + st) : String("")) + ") -> 2nd attempt with preset " + String(c.preset));
      raiseHealthAlert(1, "Alarm on " + c.ip + " needed a 2nd attempt");
      extern void noteCommandOrigin(const String& speakerIp, const String& origin);
      noteCommandOrigin(c.ip, "Alarm 2nd attempt");
      triggerPresetPlayback(c.preset, c.ip);
    } else {
      addSystemLog("ALARM", "❌ Alarm on " + c.ip + " still silent after the 2nd attempt (" +
                   (src.length() ? src : String("no answer")) + ")");
      raiseHealthAlert(2, "ALARM DID NOT PLAY on " + c.ip + " (2 attempts)");
      alarmRetryChecks.erase(alarmRetryChecks.begin() + k);
    }
    return;
  }
}

static void stpSlowLog(const char* name, unsigned long ms) {
  static unsigned long lastMs = 0;
  if (millis() - lastMs < 500UL) return;

  static std::map<String, unsigned long> perName;
  unsigned long& pn = perName[String(name)];
  if (ms < 3000UL && pn != 0 && millis() - pn < 900000UL) return;
  pn = millis();
  lastMs = millis();
  String extra = (strcmp(name, "handleClient") == 0) ? (" " + serverApp.uri()) : String("");
  addSystemLog("SLOW", String(name) + extra + " took " + String(ms) + " ms");
}
#define STP_T(name, call) do { unsigned long _t0 = millis(); call; unsigned long _d = millis() - _t0; if (_d > 1000UL) stpSlowLog(name, _d); } while (0)
void loopApp() {
  STP_T("handleClient", serverApp.handleClient());
  STP_T("loopSpeakerSetupLan", loopSpeakerSetupLan());
  STP_T("loopSsdpDiscovery", loopSsdpDiscovery());
  STP_T("loopAlarmRetryChecks", loopAlarmRetryChecks());
  STP_T("checkSleepTimer", checkSleepTimer());
  STP_T("checkPendingSpotify", checkPendingSpotify());
  extern void loopZeroConfPrime();
  STP_T("loopZeroConfPrime", loopZeroConfPrime());
  extern void loopGabboWs();
  STP_T("loopGabboWs", loopGabboWs());
  STP_T("loopAlarmCheck", loopAlarmCheck());
  extern void loopBackgroundRadar();
  STP_T("loopBackgroundRadar", loopBackgroundRadar());
  extern void loopDhcpAutoHealing();
  STP_T("loopDhcpAutoHealing", loopDhcpAutoHealing());
  extern void loopColdStartWatchdog();
  STP_T("loopColdStartWatchdog", loopColdStartWatchdog());
  extern void loopPlaybackVerify();
  STP_T("loopPlaybackVerify", loopPlaybackVerify());
  extern void loopSpotifyUid();
  STP_T("loopSpotifyUid", loopSpotifyUid());
  extern void loopSpotifyTokenWarm();
  STP_T("loopSpotifyTokenWarm", loopSpotifyTokenWarm());
  extern void loopPowerManager();
  STP_T("loopPowerManager", loopPowerManager());
  extern void loopCloudRepoint();
  STP_T("loopCloudRepoint", loopCloudRepoint());
  extern void loopMargeUpgrade();
  STP_T("loopMargeUpgrade", loopMargeUpgrade());
  extern void loopServerMaster();
  STP_T("loopServerMaster", loopServerMaster());
  extern void loopNetPolice();
  STP_T("loopNetPolice", loopNetPolice());
  {
    static unsigned long lastYellowCheck = 0;
    if (millis() - lastYellowCheck > 60000UL) { lastYellowCheck = millis(); expireYellowAlertIfOld(); }
  }
  extern void loopHandoffRecheck();
  STP_T("loopHandoffRecheck", loopHandoffRecheck());
  extern void loopResumeState();
  STP_T("loopResumeState", loopResumeState());
  extern void loopEsdkHealth();
  STP_T("loopEsdkHealth", loopEsdkHealth());
  extern void loopMiniBosePrepare();
  STP_T("loopMiniBosePrepare", loopMiniBosePrepare());

  static unsigned long lastAutoTokenCheck = 0;
  if ((long)(millis() - lastAutoTokenCheck - 60000) >= 0) {
    lastAutoTokenCheck = millis();
    if (spot_refresh != "" && (long)(millis() - spotifyTokenExpiresAt) >= 0 && WiFi.status() == WL_CONNECTED) {
      Serial.println("[SPOTIFY] Background token refresh...");
      asegurarSpotifyToken();
    }
  }
}

#endif
