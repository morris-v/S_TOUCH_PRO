#ifndef MEMORIA_H
#define MEMORIA_H

#include <Preferences.h>
#include <HTTPClient.h>

Preferences preferencias;

String wifi_ssid = "";
String wifi_pass = "";
String mdns_name = "soundtouch";
String spot_client = "";
String spot_secret = "";

String spot_refresh = "";
String spot_access = "";
String spot_user = "";

String spot_uid = "";
unsigned long spotifyTokenExpiresAt = 0;
bool spot_1click = false;

bool spotify_reauth_needed = false;

String bose_account_id = "1234567";

bool double_tap_enabled = false;

bool weekly_reboot_enabled = false;

bool vault_synced = false;

bool clock_display_enabled = false;

String ui_language = "en";   // the public build is English-only

// Time zone (POSIX TZ string, e.g. "CST6", "EST5EDT,M3.2.0,M11.1.0", "CET-1CEST,M3.5.0,M10.5.0/3").
// Chosen in the WebApp (gear menu > Options) and used for alarms, logs and the clock display.
String tz_posix = "UTC0";

bool safe_volume_enabled = false;
int safe_volume_level = 30;

int presets_mode = 0;

String last_known_ip = "";

#include <map>
#include <vector>

std::map<String, std::vector<String>> speakerPresetsMap;

struct SpeakerAlarm {
  bool enabled = false;
  String timeStr = "07:00";
  int preset = 1;
  int volume = 25;
  int mode = 3;
  int lastTriggerMinute = -1;
  String mac = "";
  int lastFiredYday = -1;
  int autoOffMin = 30;
};

inline int sanitizeAlarmAutoOff(int m) {
  return (m == 0 || m == 15 || m == 30 || m == 60) ? m : 30;
}

std::map<String, SpeakerAlarm> speakerAlarms;
void loadSpeakerAlarms();
void saveSpeakerAlarms();

bool alarm_enabled = false;
String alarm_time = "07:00";
int alarm_preset = 1;
int alarm_volume = 25;
String alarm_speaker = "";
int alarm_mode = 3;

bool init_sync_pending = false;

String liberated_speakers_list = "";

String synced_speakers_list = "";

String preset_speaker_macs = "";

String last_esp_ip = "";
bool esp_ip_changed_pending = false;
String speaker_mac_ip_map = "";

inline String escapeJsonString(const String& s) {
  String out = "";
  out.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"') out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (c == '\n') out += " ";
    else if (c == '\r') continue;
    else if ((unsigned char)c < 0x20) out += ' ';
    else out += c;
  }
  return out;
}

inline String escapeXmlString(const String& s) {
  String out = "";
  out.reserve(s.length() + 12);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '&') out += "&amp;";
    else if (c == '<') out += "&lt;";
    else if (c == '>') out += "&gt;";
    else if (c == '"') out += "&quot;";
    else if (c == '\'') out += "&apos;";
    else out += c;
  }
  return out;
}

const int PRESET_IDS[12] = { 1, 2, 3, 4, 5, 6, 11, 22, 33, 44, 55, 66 };
String v_presets[12];

int getPresetIndex(int num) {
  for (int i = 0; i < 12; i++) {
    if (PRESET_IDS[i] == num) return i;
  }
  return -1;
}

void initMemoria() {
  preferencias.begin("stpro", false);

  wifi_ssid          = preferencias.getString("ssid", "");
  wifi_pass          = preferencias.getString("pass", "");
  mdns_name          = preferencias.getString("mdns", "soundtouch");
  spot_client        = preferencias.getString("s_client", "");
  spot_secret        = preferencias.getString("s_secret", "");

  spot_refresh       = preferencias.getString("s_refresh", "");
  spot_access        = preferencias.getString("s_access", "");
  spot_user          = preferencias.getString("s_user", "");
  spot_uid           = preferencias.getString("s_uid", "");
  bose_account_id    = preferencias.getString("b_acc", "1234567");
  double_tap_enabled = preferencias.getBool("dt_en", false);

  weekly_reboot_enabled     = preferencias.getBool("wk_reboot", false);
  vault_synced          = preferencias.getBool("v_sync", false);
  clock_display_enabled = preferencias.getBool("clock_disp", false);
  spot_1click           = preferencias.getBool("s_1click", false);

  alarm_enabled         = preferencias.getBool("al_en", false);
  alarm_time            = preferencias.getString("al_time", "07:00");
  alarm_preset          = preferencias.getInt("al_pre", 1);
  alarm_volume          = preferencias.getInt("al_vol", 25);
  alarm_speaker         = preferencias.getString("al_spk", "");
  alarm_mode            = preferencias.getInt("al_mode", 3);

  init_sync_pending       = preferencias.getBool("init_sync_p", false);
  liberated_speakers_list = preferencias.getString("lib_spks", "");
  synced_speakers_list    = preferencias.getString("synced_spks", "");
  preset_speaker_macs     = preferencias.getString("spk_macs", "");
  last_esp_ip             = preferencias.getString("esp_ip", "");
  speaker_mac_ip_map      = preferencias.getString("spk_mac_ip", "");

  for (int i = 0; i < 12; i++) {
    String key = "pr_" + String(PRESET_IDS[i]);
    v_presets[i] = preferencias.getString(key.c_str(), "");
  }

  loadSpeakerAlarms();

  ui_language = "en";
  tz_posix    = preferencias.getString("tz", "UTC0");
  if (tz_posix.length() == 0) tz_posix = "UTC0";

  safe_volume_enabled = preferencias.getBool("safe_vol_en", false);
  safe_volume_level   = preferencias.getInt("safe_vol_lvl", 30);
  presets_mode        = preferencias.getInt("pr_mode", 0);
  last_known_ip       = preferencias.getString("last_ip", "");

  Serial.println("[MEM] Settings loaded from NVS");
  if (wifi_ssid.length() > 0) {
    Serial.println("[MEM] Saved Wi-Fi: " + wifi_ssid);
  }
  Serial.printf("[MEM] Clock display: %s | Weekly reboot: %s | Time zone: %s\n",
                clock_display_enabled ? "ON" : "OFF", weekly_reboot_enabled ? "ON" : "OFF", tz_posix.c_str());
  Serial.printf("[MEM] Safe volume: %s (limit %d%%) | Presets: %s\n",
                safe_volume_enabled ? "ON" : "OFF", safe_volume_level,
                (presets_mode == 1) ? "PER SPEAKER" : "SHARED (whole house)");

  int actAlarms = 0;
  for (auto const& pair : speakerAlarms) {
    if (pair.second.enabled) actAlarms++;
  }
  Serial.printf("[MEM] Speaker alarms enabled: %d of %d\n", actAlarms, (int)speakerAlarms.size());
}

// NTP + local time zone. Called at boot, after every Wi-Fi reconnection and when the zone changes.
void applyTimeZone() {
  // NTP servers by IP, no DNS lookup: the first connection after boot makes the ESP32 core clear the DNS cache without
  // the lwIP lock. If the NTP lookup was still pending, the firmware crashed (assert udp_new_ip_type) and rebooted.
  configTzTime(tz_posix.c_str(), "216.239.35.0", "216.239.35.4", "162.159.200.1"); // time.google.com x2, time.cloudflare.com
  Serial.println("[NTP] Time zone: " + tz_posix);
}

String getTimeZone() { return tz_posix; }

void setTimeZone(String tz) {
  tz.trim();
  if (tz.length() == 0 || tz.length() > 60) return;
  tz_posix = tz;
  preferencias.putString("tz", tz_posix);
  applyTimeZone();
}

bool isVaultSynced() {
  return vault_synced || (spot_refresh != "");
}

void setVaultSynced(bool synced) {
  vault_synced = synced;
  preferencias.putBool("v_sync", synced);
}

bool isClockDisplayEnabled() {
  return clock_display_enabled;
}

void setClockDisplayEnabled(bool enabled) {
  clock_display_enabled = enabled;
  preferencias.putBool("clock_disp", enabled);
}

String getUiLanguage() {
  return "en";
}

String uiMsg(const char* /*legacy*/, const char* en) {
  return String(en);
}

void setUiLanguage(String) {
  ui_language = "en";
}

inline String normalizeMacStr(String mac) {
  mac.replace(":", "");
  mac.trim();
  mac.toUpperCase();
  return mac;
}

String getStoredIpForMac(const String& mac) {
  String cleanMac = normalizeMacStr(mac);
  if (cleanMac.length() < 6 || cleanMac == "UNKNOWN") return "";
  int start = 0;
  while (start < (int)speaker_mac_ip_map.length()) {
    int end = speaker_mac_ip_map.indexOf('|', start);
    if (end == -1) end = speaker_mac_ip_map.length();
    String entry = speaker_mac_ip_map.substring(start, end);
    int eq = entry.indexOf('=');
    if (eq != -1) {
      if (entry.substring(0, eq) == cleanMac) {
        return entry.substring(eq + 1);
      }
    }
    start = end + 1;
  }
  return "";
}

String getStoredMacForIp(const String& ip) {
  if (ip.length() < 7) return "";
  int start = 0;
  while (start < (int)speaker_mac_ip_map.length()) {
    int end = speaker_mac_ip_map.indexOf('|', start);
    if (end == -1) end = speaker_mac_ip_map.length();
    String entry = speaker_mac_ip_map.substring(start, end);
    int eq = entry.indexOf('=');
    if (eq != -1) {
      if (entry.substring(eq + 1) == ip) {
        return entry.substring(0, eq);
      }
    }
    start = end + 1;
  }
  return "";
}

void updateStoredMacIpMap(const String& mac, const String& ip) {
  String cleanMac = normalizeMacStr(mac);
  if (cleanMac.length() < 6 || cleanMac == "UNKNOWN" || ip.length() < 7 || ip == "0.0.0.0") return;

  String newMap = "";
  bool updated = false;
  int start = 0;
  while (start < (int)speaker_mac_ip_map.length()) {
    int end = speaker_mac_ip_map.indexOf('|', start);
    if (end == -1) end = speaker_mac_ip_map.length();
    String entry = speaker_mac_ip_map.substring(start, end);
    int eq = entry.indexOf('=');
    if (eq != -1) {
      String m = entry.substring(0, eq);
      String oldIp = entry.substring(eq + 1);
      if (m == cleanMac) {
        if (newMap.length() > 0) newMap += "|";
        newMap += cleanMac + "=" + ip;
        updated = true;
      } else if (oldIp != ip) {
        if (newMap.length() > 0) newMap += "|";
        newMap += entry;
      }
    }
    start = end + 1;
  }
  if (!updated) {
    if (newMap.length() > 0) newMap += "|";
    newMap += cleanMac + "=" + ip;
  }
  if (newMap != speaker_mac_ip_map) {
    speaker_mac_ip_map = newMap;
    preferencias.putString("spk_mac_ip", speaker_mac_ip_map);
  }
}

void saveSpeakerAlarms() {
  String stored = "";
  bool first = true;
  for (auto const& pair : speakerAlarms) {
    if (!first) stored += "|";
    first = false;
    stored += pair.first + ";" +
              (pair.second.enabled ? "1" : "0") + ";" +
              pair.second.timeStr + ";" +
              String(pair.second.preset) + ";" +
              String(pair.second.volume) + ";" +
              String(pair.second.mode) + ";" +
              pair.second.mac;
  }
  preferencias.putString("spk_alarms", stored);

  String offs = "";
  bool firstOff = true;
  for (auto const& pair : speakerAlarms) {
    if (!firstOff) offs += "|";
    firstOff = false;
    offs += pair.first + ";" + String(pair.second.autoOffMin);
  }
  preferencias.putString("spk_al_off", offs);
}

void loadSpeakerAlarms() {
  speakerAlarms.clear();
  String stored = preferencias.getString("spk_alarms", "");
  bool needsResave = false;
  if (stored.length() > 0) {
    int start = 0;
    while (start < (int)stored.length()) {
      int end = stored.indexOf('|', start);
      String entry = (end == -1) ? stored.substring(start) : stored.substring(start, end);
      entry.trim();
      if (entry.length() > 0) {
        int p1 = entry.indexOf(';');
        int p2 = (p1 != -1) ? entry.indexOf(';', p1 + 1) : -1;
        int p3 = (p2 != -1) ? entry.indexOf(';', p2 + 1) : -1;
        int p4 = (p3 != -1) ? entry.indexOf(';', p3 + 1) : -1;
        int p5 = (p4 != -1) ? entry.indexOf(';', p4 + 1) : -1;
        if (p1 != -1 && p2 != -1 && p3 != -1 && p4 != -1 && p5 != -1) {
          int p6 = entry.indexOf(';', p5 + 1);
          String ip = entry.substring(0, p1);
          SpeakerAlarm al;
          al.enabled = (entry.substring(p1 + 1, p2) == "1");
          al.timeStr = entry.substring(p2 + 1, p3);
          al.preset = entry.substring(p3 + 1, p4).toInt();
          al.volume = entry.substring(p4 + 1, p5).toInt();
          if (p6 != -1) {
            al.mode = entry.substring(p5 + 1, p6).toInt();
            al.mac = normalizeMacStr(entry.substring(p6 + 1));
          } else {
            al.mode = entry.substring(p5 + 1).toInt();
            al.mac = getStoredMacForIp(ip);
            if (al.mac.length() >= 6) needsResave = true;
          }
          al.lastTriggerMinute = -1;
          if (ip.length() > 0) {
            speakerAlarms[ip] = al;
          }
        }
      }
      if (end == -1) break;
      start = end + 1;
    }
  }

  {
    String offs = preferencias.getString("spk_al_off", "");
    int s = 0;
    while (offs.length() > 0 && s < (int)offs.length()) {
      int e = offs.indexOf('|', s);
      String it = (e == -1) ? offs.substring(s) : offs.substring(s, e);
      int sc = it.indexOf(';');
      if (sc > 0) {
        String oIp = it.substring(0, sc);
        if (speakerAlarms.find(oIp) != speakerAlarms.end()) {
          speakerAlarms[oIp].autoOffMin = sanitizeAlarmAutoOff(it.substring(sc + 1).toInt());
        }
      }
      if (e == -1) break;
      s = e + 1;
    }
  }

  if (speakerAlarms.empty() && alarm_speaker.length() > 0) {
    SpeakerAlarm legacyAl;
    legacyAl.enabled = alarm_enabled;
    legacyAl.timeStr = alarm_time;
    legacyAl.preset = alarm_preset;
    legacyAl.volume = alarm_volume;
    legacyAl.mode = alarm_mode;
    legacyAl.lastTriggerMinute = -1;
    legacyAl.mac = getStoredMacForIp(alarm_speaker);
    speakerAlarms[alarm_speaker] = legacyAl;
  }

  for (auto it = speakerAlarms.begin(); it != speakerAlarms.end(); ) {
    String curIp = it->first;
    SpeakerAlarm &al = it->second;

    if (al.mac.length() < 6) {
      al.mac = getStoredMacForIp(curIp);
      if (al.mac.length() >= 6) needsResave = true;
    }

    if (al.mac.length() < 6 && !al.enabled) {
      Serial.printf("[MEM] Removed inactive alarm without MAC at IP %s\n", curIp.c_str());
      it = speakerAlarms.erase(it);
      needsResave = true;
      continue;
    }

    if (al.mac.length() < 6) {
      bool isGhostDuplicate = false;
      for (auto const& pair : speakerAlarms) {
        if (pair.first != curIp && pair.second.mac.length() >= 6 &&
            pair.second.timeStr == al.timeStr && pair.second.preset == al.preset) {
          isGhostDuplicate = true;
          break;
        }
      }
      if (isGhostDuplicate) {
        Serial.printf("[MEM] Removed duplicate alarm without MAC at IP %s (replaced by the speaker with MAC)\n", curIp.c_str());
        it = speakerAlarms.erase(it);
        needsResave = true;
        continue;
      }
    }
    ++it;
  }

  if (needsResave) {
    saveSpeakerAlarms();
  }
}

bool getSpeakerAlarm(String ip, SpeakerAlarm &outAl) {
  if (ip.length() == 0) return false;
  if (speakerAlarms.find(ip) != speakerAlarms.end()) {
    outAl = speakerAlarms[ip];
    return true;
  }

  extern String getMacFromRadar(const String& ip);
  String mac = normalizeMacStr(getMacFromRadar(ip));
  if (mac.length() < 6) mac = getStoredMacForIp(ip);
  if (mac.length() >= 6) {
    for (auto const& pair : speakerAlarms) {
      if (pair.second.mac == mac) {
        outAl = pair.second;
        return true;
      }
    }
  }
  return false;
}

void purgeOrphanAlarms(const std::vector<String>& liveIps) {
  (void)liveIps;

  return;
}

struct SystemLogEntry {
  unsigned long timeSec;
  String tag;
  String msg;
  time_t epoch;
};

#if defined(CONFIG_IDF_TARGET_ESP32C3)
#define MAX_SYSTEM_LOGS 50
#else
#define MAX_SYSTEM_LOGS 80
#endif
SystemLogEntry systemLogs[MAX_SYSTEM_LOGS];
int systemLogCount = 0;

void addSystemLog(const String& tag, const String& msg) {
  unsigned long nowSec = millis() / 1000;
  time_t nowEpoch = time(nullptr);
  if (nowEpoch < 1700000000) nowEpoch = 0;
  if (systemLogCount < MAX_SYSTEM_LOGS) {
    systemLogs[systemLogCount] = { nowSec, tag, msg, nowEpoch };
    systemLogCount++;
  } else {
    for (int i = 0; i < MAX_SYSTEM_LOGS - 1; i++) {
      systemLogs[i] = systemLogs[i + 1];
    }
    systemLogs[MAX_SYSTEM_LOGS - 1] = { nowSec, tag, msg, nowEpoch };
  }
}

String getSystemLogsJson() {
  String json = "[";
  for (int i = systemLogCount - 1; i >= 0; i--) {
    if (i < systemLogCount - 1) json += ",";
    String clk = "";
    if (systemLogs[i].epoch > 0) {
      struct tm tmLog;
      time_t ep = systemLogs[i].epoch;
      localtime_r(&ep, &tmLog);
      char buf[20];
      snprintf(buf, sizeof(buf), "%02d-%02d %02d:%02d:%02d", tmLog.tm_mon + 1, tmLog.tm_mday,
               tmLog.tm_hour, tmLog.tm_min, tmLog.tm_sec);
      clk = buf;
    }
    json += "{\"sec\":" + String(systemLogs[i].timeSec) +
            ",\"clk\":\"" + clk + "\"" +
            ",\"tag\":\"" + escapeJsonString(systemLogs[i].tag) + "\"" +
            ",\"msg\":\"" + escapeJsonString(systemLogs[i].msg) + "\"}";
  }
  json += "]";
  return json;
}

struct ActivityLogEntry {
  unsigned long timeSec;
  unsigned long firstSec;
  time_t epoch;
  String tag;
  String msg;
  uint16_t count;
};
#if defined(CONFIG_IDF_TARGET_ESP32C3)
#define MAX_ACTIVITY_LOGS 40
#else
#define MAX_ACTIVITY_LOGS 50
#endif
ActivityLogEntry activityLogs[MAX_ACTIVITY_LOGS];
int activityLogCount = 0;

void addActivityLog(const String& tag, const String& msg) {
  unsigned long nowSec = millis() / 1000;
  time_t ep = time(nullptr);
  if (ep < 1700000000) ep = 0;
  if (activityLogCount > 0) {
    ActivityLogEntry& last = activityLogs[activityLogCount - 1];
    if (last.tag == tag && last.msg == msg && (nowSec - last.timeSec) < 60) {
      if (last.count < 9999) last.count++;
      last.timeSec = nowSec;
      last.epoch = ep;
      return;
    }
  }
  ActivityLogEntry e = { nowSec, nowSec, ep, tag, msg, 1 };
  if (activityLogCount < MAX_ACTIVITY_LOGS) {
    activityLogs[activityLogCount++] = e;
  } else {
    for (int i = 0; i < MAX_ACTIVITY_LOGS - 1; i++) activityLogs[i] = activityLogs[i + 1];
    activityLogs[MAX_ACTIVITY_LOGS - 1] = e;
  }
}

void clearSystemLogs() {
  for (int i = 0; i < systemLogCount; i++) systemLogs[i] = { 0, "", "", 0 };
  systemLogCount = 0;
}
void clearActivityLogs() {
  for (int i = 0; i < activityLogCount; i++) activityLogs[i] = { 0, 0, 0, "", "", 0 };
  activityLogCount = 0;
}

String getActivityLogsJson() {
  String json = "[";
  for (int i = activityLogCount - 1; i >= 0; i--) {
    if (i < activityLogCount - 1) json += ",";
    String clk = "";
    if (activityLogs[i].epoch > 0) {
      struct tm tmA; time_t ep = activityLogs[i].epoch; localtime_r(&ep, &tmA);
      char buf[20];
      snprintf(buf, sizeof(buf), "%02d-%02d %02d:%02d:%02d", tmA.tm_mon + 1, tmA.tm_mday, tmA.tm_hour, tmA.tm_min, tmA.tm_sec);
      clk = buf;
    }
    String m = activityLogs[i].msg;
    if (activityLogs[i].count > 1) {
      m += " (x" + String(activityLogs[i].count) + " in " + String(activityLogs[i].timeSec - activityLogs[i].firstSec) + " s)";
    }
    json += "{\"sec\":" + String(activityLogs[i].timeSec) + ",\"clk\":\"" + clk + "\",\"tag\":\"" +
            escapeJsonString(activityLogs[i].tag) + "\",\"msg\":\"" + escapeJsonString(m) + "\"}";
  }
  json += "]";
  return json;
}

std::map<String, String> lastCmdOriginByIp;
std::map<String, unsigned long> lastCmdOriginMsByIp;
void noteCommandOrigin(const String& speakerIp, const String& origin) {
  if (speakerIp.length() < 7) return;
  lastCmdOriginByIp[speakerIp] = origin;
  lastCmdOriginMsByIp[speakerIp] = millis();
}
String getCommandOrigin(const String& speakerIp) {
  auto it = lastCmdOriginByIp.find(speakerIp);
  if (it == lastCmdOriginByIp.end()) return "?";
  if (millis() - lastCmdOriginMsByIp[speakerIp] > 60000UL) return "?";
  return it->second;
}

struct WebClientSeen {
  String ip;
  unsigned long lastMs;
  String lastSpeaker;
};
#define MAX_WEB_CLIENTS 6
WebClientSeen webClients[MAX_WEB_CLIENTS];
void noteWebClient(const String& clientIp, const String& speakerIp, bool isUserCommand) {
  if (clientIp.length() < 7) return;
  unsigned long now = millis();
  int idx = -1, freeIdx = -1, oldestIdx = 0;
  int activeOthers = 0;
  String othersList = "";
  for (int i = 0; i < MAX_WEB_CLIENTS; i++) {
    bool alive = webClients[i].ip.length() > 0 && (now - webClients[i].lastMs < 120000UL);
    if (webClients[i].ip == clientIp) { idx = i; continue; }
    if (!alive) { if (freeIdx == -1) freeIdx = i; continue; }
    activeOthers++;
    if (othersList.length() > 0) othersList += ", ";
    othersList += webClients[i].ip + (webClients[i].lastSpeaker.length() ? (" -> " + webClients[i].lastSpeaker) : "");
    if (webClients[i].lastMs < webClients[oldestIdx].lastMs) oldestIdx = i;
  }
  bool isNew = (idx == -1) || (now - webClients[idx].lastMs >= 120000UL);
  if (idx == -1) idx = (freeIdx != -1) ? freeIdx : oldestIdx;
  webClients[idx].ip = clientIp;
  webClients[idx].lastMs = now;
  if (isUserCommand && speakerIp.length() >= 7) webClients[idx].lastSpeaker = speakerIp;
  if (isNew) {
    addActivityLog("CLIENT", "Phone " + clientIp + " opened the WebApp" +
                 (activeOthers > 0 ? (" | others active: " + othersList) : " (only one active)"));
  } else if (isUserCommand && activeOthers > 0) {

    for (int i = 0; i < MAX_WEB_CLIENTS; i++) {
      if (i == idx || webClients[i].ip.length() == 0) continue;
      if (now - webClients[i].lastMs < 60000UL && webClients[i].lastSpeaker == speakerIp && speakerIp.length() >= 7) {
        static unsigned long lastClashLogMs = 0;
        if (lastClashLogMs == 0 || now - lastClashLogMs > 60000UL) {
          lastClashLogMs = now;
          addActivityLog("CLIENT", "⚠️ 2 phones on " + speakerIp + ": " + clientIp + " and " + webClients[i].ip);
        }
        break;
      }
    }
  }
}

struct HealthAlertSlot {
  String msg;
  time_t epoch;
  unsigned long upSec;
  uint32_t bootId;
  uint16_t count;
};
HealthAlertSlot healthRed = { "", 0, 0, 0, 0 };
HealthAlertSlot healthYellow = { "", 0, 0, 0, 0 };
static uint32_t healthBootId = 0;

void loadHealthAlerts() {
  healthBootId = esp_random();
  healthRed.msg      = preferencias.getString("hr_msg", "");
  healthRed.epoch    = (time_t)preferencias.getULong("hr_t", 0);
  healthRed.count    = preferencias.getUShort("hr_n", 0);
  healthYellow.msg   = preferencias.getString("hy_msg", "");
  healthYellow.epoch = (time_t)preferencias.getULong("hy_t", 0);
  healthYellow.count = preferencias.getUShort("hy_n", 0);
}

void raiseHealthAlert(uint8_t level, const String& msg) {
  HealthAlertSlot& s = (level >= 2) ? healthRed : healthYellow;
  unsigned long nowSec = millis() / 1000;

  bool sameRecent = (s.msg == msg && s.bootId == healthBootId && (nowSec - s.upSec) < 60);
  time_t ep = time(nullptr);
  if (ep < 1700000000) ep = 0;
  s.msg = msg;
  s.epoch = ep;
  s.upSec = nowSec;
  s.bootId = healthBootId;
  if (sameRecent) return;
  if (s.count < 9999) s.count++;
  const char* kM = (level >= 2) ? "hr_msg" : "hy_msg";
  const char* kT = (level >= 2) ? "hr_t" : "hy_t";
  const char* kN = (level >= 2) ? "hr_n" : "hy_n";
  preferencias.putString(kM, msg);
  preferencias.putULong(kT, (unsigned long)ep);
  preferencias.putUShort(kN, s.count);
}

void expireYellowAlertIfOld() {
  if (healthYellow.msg.length() == 0) return;
  extern bool isN7FlagEnabled(int idx);
  if (!isN7FlagEnabled(7 )) return;
  const unsigned long SIX_H = 6UL * 3600UL;
  unsigned long nowSec = millis() / 1000;
  time_t now = time(nullptr);
  bool old;
  if (healthYellow.epoch >= 1700000000 && now >= 1700000000) old = (unsigned long)(now - healthYellow.epoch) >= SIX_H;
  else if (healthYellow.bootId == healthBootId) old = (nowSec - healthYellow.upSec) >= SIX_H;
  else old = nowSec >= SIX_H;
  if (!old) return;
  String m = healthYellow.msg;
  healthYellow = { "", 0, 0, 0, 0 };
  preferencias.remove("hy_msg"); preferencias.remove("hy_t"); preferencias.remove("hy_n");
  addSystemLog("ALERT", "Yellow alert cleared automatically (not repeated for 6 h): " + m);
}

void clearYellowAlertIf(const String& msg) {
  if (healthYellow.msg.length() == 0 || healthYellow.msg != msg) return;
  healthYellow = { "", 0, 0, 0, 0 };
  preferencias.remove("hy_msg"); preferencias.remove("hy_t"); preferencias.remove("hy_n");
  addSystemLog("ALERT", "Yellow alert cleared automatically (recovered): " + msg);
}

void resetHealthAlerts() {
  healthRed = { "", 0, 0, 0, 0 };
  healthYellow = { "", 0, 0, 0, 0 };
  preferencias.remove("hr_msg"); preferencias.remove("hr_t"); preferencias.remove("hr_n");
  preferencias.remove("hy_msg"); preferencias.remove("hy_t"); preferencias.remove("hy_n");
}

static String fmtHealthClock(time_t ep) {
  if (ep < 1700000000) return "";
  struct tm tmH; localtime_r(&ep, &tmH);
  char b[20];
  snprintf(b, sizeof(b), "%02d-%02d %02d:%02d", tmH.tm_mon + 1, tmH.tm_mday, tmH.tm_hour, tmH.tm_min);
  return String(b);
}

String getHealthAlertsJsonFields() {
  unsigned long nowSec = millis() / 1000;
  auto ago = [&](const HealthAlertSlot& s) -> long {
    return (s.msg.length() > 0 && s.bootId == healthBootId) ? (long)(nowSec - s.upSec) : -1L;
  };
  int level = healthRed.msg.length() ? 2 : (healthYellow.msg.length() ? 1 : 0);
  String j = "\"alert_level\":" + String(level) + ",";
  j += "\"alert_red_msg\":\"" + escapeJsonString(healthRed.msg) + "\",";
  j += "\"alert_red_clk\":\"" + fmtHealthClock(healthRed.epoch) + "\",";
  j += "\"alert_red_ago\":" + String(ago(healthRed)) + ",";
  j += "\"alert_red_n\":" + String(healthRed.count) + ",";
  j += "\"alert_yellow_msg\":\"" + escapeJsonString(healthYellow.msg) + "\",";
  j += "\"alert_yellow_clk\":\"" + fmtHealthClock(healthYellow.epoch) + "\",";
  j += "\"alert_yellow_ago\":" + String(ago(healthYellow)) + ",";
  j += "\"alert_yellow_n\":" + String(healthYellow.count) + ",";
  return j;
}

void remapSpeakerAlarmIp(const String& oldIp, const String& newIp) {
  if (oldIp == "" || newIp == "" || oldIp == newIp) return;
  if (speakerAlarms.find(oldIp) != speakerAlarms.end()) {
    speakerAlarms[newIp] = speakerAlarms[oldIp];
    speakerAlarms.erase(oldIp);
    if (alarm_speaker == oldIp) {
      alarm_speaker = newIp;
      preferencias.putString("al_spk", alarm_speaker);
    }
    saveSpeakerAlarms();
    Serial.printf("[ALARM] Alarm moved from IP %s to new IP %s after a DHCP change.\n", oldIp.c_str(), newIp.c_str());
  }
}

void reconcileSpeakerDhcpByMac(const String& mac, const String& newIp, const String& spkName) {
  String cleanMac = normalizeMacStr(mac);
  if (cleanMac.length() < 6 || cleanMac == "UNKNOWN" || newIp.length() < 7 || newIp == "0.0.0.0") return;

  String storedOldIp = getStoredIpForMac(cleanMac);
  updateStoredMacIpMap(cleanMac, newIp);

  if (speakerAlarms.find(newIp) != speakerAlarms.end()) {
    String existingMac = speakerAlarms[newIp].mac;
    if (existingMac.length() >= 6 && existingMac != cleanMac) {

      String parkKey = (storedOldIp.length() >= 7 && storedOldIp != newIp && speakerAlarms.find(storedOldIp) == speakerAlarms.end())
                       ? storedOldIp : ("MAC_" + existingMac);
      speakerAlarms[parkKey] = speakerAlarms[newIp];
      speakerAlarms.erase(newIp);
      Serial.printf("[DHCP] IP conflict: %s now belongs to %s (%s). Alarm of %s kept under [%s].\n",
                    newIp.c_str(), spkName.c_str(), cleanMac.c_str(), existingMac.c_str(), parkKey.c_str());
      addSystemLog("DHCP", "🔀 DHCP IP conflict: " + newIp + " reassigned to " + cleanMac + ". Alarm of " + existingMac + " kept.");
    } else if (existingMac.length() < 6) {

      bool cleanMacHasOtherAlarm = false;
      for (auto const& pair : speakerAlarms) {
        if (pair.first != newIp && pair.second.mac == cleanMac) {
          cleanMacHasOtherAlarm = true;
          break;
        }
      }
      if (!cleanMacHasOtherAlarm) {
        speakerAlarms[newIp].mac = cleanMac;
        saveSpeakerAlarms();
      }
    }
  }

  String migratedFromIp = "";
  for (auto it = speakerAlarms.begin(); it != speakerAlarms.end(); ++it) {
    if (it->first != newIp && (it->second.mac == cleanMac || it->first == ("MAC_" + cleanMac) || (storedOldIp != "" && it->first == storedOldIp))) {
      migratedFromIp = it->first;
      SpeakerAlarm migratedAl = it->second;
      migratedAl.mac = cleanMac;
      speakerAlarms[newIp] = migratedAl;
      speakerAlarms.erase(it);
      if (alarm_speaker == migratedFromIp || alarm_speaker == storedOldIp) {
        alarm_speaker = newIp;
        preferencias.putString("al_spk", alarm_speaker);
      }
      saveSpeakerAlarms();
      break;
    }
  }

  String effectiveOldIp = (migratedFromIp != "") ? migratedFromIp : ((storedOldIp != "" && storedOldIp != newIp) ? storedOldIp : "");
  if (effectiveOldIp != "" && effectiveOldIp != newIp) {
    String label = (spkName != "") ? spkName : "Bose SoundTouch";
    Serial.printf("[DHCP] Speaker '%s' (%s) moved from %s to %s. Settings and alarms updated.\n",
                  label.c_str(), cleanMac.c_str(), effectiveOldIp.c_str(), newIp.c_str());
    addSystemLog("DHCP", "🔄 Speaker '" + label + "' (" + cleanMac + ") moved from " + effectiveOldIp + " to " + newIp + ". Settings and alarms updated.");
  }
}

void checkEspIpGuardian(const String& currentEspIp) {
  if (currentEspIp.length() < 7 || currentEspIp == "0.0.0.0") return;
  if (last_esp_ip == "") {
    last_esp_ip = currentEspIp;
    preferencias.putString("esp_ip", last_esp_ip);
    return;
  }
  if (last_esp_ip != currentEspIp) {
    String oldEspIp = last_esp_ip;
    Serial.printf("\n[DHCP] The ESP32 IP changed from %s to %s. Updating the speakers...\n",
                  oldEspIp.c_str(), currentEspIp.c_str());
    addSystemLog("DHCP", "⚠️ The ESP32 IP changed from " + oldEspIp + " to " + currentEspIp + ". Updating the speakers...");
    esp_ip_changed_pending = true;
    last_esp_ip = currentEspIp;
    preferencias.putString("esp_ip", last_esp_ip);
  }
}

bool isEspIpChangedPending() {
  return esp_ip_changed_pending;
}

void setEspIpChangedPending(bool pending) {
  esp_ip_changed_pending = pending;
}

void setSpeakerAlarmConfig(String ip, bool enabled, String timeStr, int preset, int volume, int mode = 3, String macOverride = "", int autoOffMin = -1) {
  if (ip.length() == 0) return;
  extern String getMacFromRadar(const String& ip);
  String mac = normalizeMacStr(macOverride);
  if (mac.length() < 6) mac = normalizeMacStr(getMacFromRadar(ip));
  if (mac.length() < 6) mac = getStoredMacForIp(ip);

  if (mac.length() < 6 && ip.length() >= 7 && ip != "0.0.0.0" && ip.indexOf('.') != -1) {
    HTTPClient httpInfo;
    httpInfo.begin("http://" + ip + ":8090/info");
    httpInfo.setTimeout(350);
    if (httpInfo.GET() == 200) {
      String inf = httpInfo.getString();
      int mIdx = inf.indexOf("deviceID=\"");
      if (mIdx != -1) {
        int mEnd = inf.indexOf("\"", mIdx + 10);
        if (mEnd != -1) {
          String mc = inf.substring(mIdx + 10, mEnd);
          mc.replace(":", "");
          mc.toUpperCase();
          mac = mc;
          updateStoredMacIpMap(mac, ip);
        }
      }
    }
    httpInfo.end();
  }

  String newTimeStr = (timeStr.length() >= 5) ? timeStr : "07:00";
  int keepFiredYday = -1;
  for (auto const& pair : speakerAlarms) {
    if ((pair.first == ip || (mac.length() >= 6 && pair.second.mac == mac)) && pair.second.timeStr == newTimeStr) {
      keepFiredYday = pair.second.lastFiredYday;
      break;
    }
  }

  int keepAutoOff = 30;
  for (auto const& pair : speakerAlarms) {
    if (pair.first == ip || (mac.length() >= 6 && pair.second.mac == mac)) { keepAutoOff = pair.second.autoOffMin; break; }
  }
  int finalAutoOff = (autoOffMin < 0) ? keepAutoOff : sanitizeAlarmAutoOff(autoOffMin);

  if (mac.length() >= 6) {
    for (auto it = speakerAlarms.begin(); it != speakerAlarms.end(); ) {
      if (it->first != ip && (it->second.mac == mac || it->first == ("MAC_" + mac))) {
        it = speakerAlarms.erase(it);
      } else {
        ++it;
      }
    }
  }

  SpeakerAlarm al;
  al.enabled = enabled;
  al.timeStr = (timeStr.length() >= 5) ? timeStr : "07:00";
  al.preset = (preset >= 1 && preset <= 6) ? preset : 1;
  al.volume = (volume >= 10 && volume <= 100) ? volume : 25;
  al.mode = (mode >= 1 && mode <= 3) ? mode : 3;
  al.lastTriggerMinute = -1;
  al.lastFiredYday = keepFiredYday;
  al.mac = mac;
  al.autoOffMin = finalAutoOff;
  speakerAlarms[ip] = al;
  saveSpeakerAlarms();

  alarm_enabled = enabled;
  alarm_time = al.timeStr;
  alarm_preset = al.preset;
  alarm_volume = al.volume;
  alarm_speaker = ip;
  alarm_mode = al.mode;
  preferencias.putBool("al_en", alarm_enabled);
  preferencias.putString("al_time", alarm_time);
  preferencias.putInt("al_pre", alarm_preset);
  preferencias.putInt("al_vol", alarm_volume);
  preferencias.putString("al_spk", alarm_speaker);
  preferencias.putInt("al_mode", alarm_mode);

  const char* modeLabels[4] = { "OFF", "ONCE", "MON-FRI", "DAILY" };
  Serial.printf("[MEM] Speaker alarm [%s | MAC:%s]: %s | %s | Mode: %s | Preset %d | Vol %d%%\n",
                ip.c_str(), mac.c_str(), enabled ? "ON" : "OFF", al.timeStr.c_str(), modeLabels[al.mode], al.preset, al.volume);
  addSystemLog("ALARM", "Alarm " + String(enabled ? "ENABLED" : "DISABLED") + " (" + ip + (mac.length() >= 6 ? " [" + mac + "]" : "") + "): " + al.timeStr + " | Mode: " + String(modeLabels[al.mode]) +
                " | Auto-off: " + (al.autoOffMin > 0 ? (String(al.autoOffMin) + " min") : String("never")));
}

void disableSpeakerAlarm(String ip) {
  if (ip.length() == 0) return;
  extern String getMacFromRadar(const String& ip);
  String mac = normalizeMacStr(getMacFromRadar(ip));
  if (mac.length() < 6) mac = getStoredMacForIp(ip);

  bool found = false;
  if (speakerAlarms.find(ip) != speakerAlarms.end()) {
    speakerAlarms[ip].enabled = false;
    found = true;
  }
  if (mac.length() >= 6) {
    for (auto &pair : speakerAlarms) {
      if (pair.second.mac == mac) {
        pair.second.enabled = false;
        found = true;
      }
    }
  }
  if (found) {
    saveSpeakerAlarms();
    if (alarm_speaker == ip) {
      alarm_enabled = false;
      preferencias.putBool("al_en", false);
    }
    Serial.printf("[MEM] Alarm disabled for speaker [%s]\n", ip.c_str());
    addSystemLog("ALARM", "Alarm DISABLED for " + ip);
  }
}

void deleteSpeakerAlarm(String ip, String macHint = "") {
  if (ip.length() == 0 && macHint.length() < 6) return;
  extern String getMacFromRadar(const String& ip);
  String mac = normalizeMacStr(macHint);
  if (mac.length() < 6 && ip.length()) mac = normalizeMacStr(getMacFromRadar(ip));
  if (mac.length() < 6 && ip.length()) mac = getStoredMacForIp(ip);
  bool found = false;
  for (auto it = speakerAlarms.begin(); it != speakerAlarms.end(); ) {
    if ((ip.length() && it->first == ip) || (mac.length() >= 6 && (it->second.mac == mac || it->first == ("MAC_" + mac)))) {
      it = speakerAlarms.erase(it);
      found = true;
    } else {
      ++it;
    }
  }
  if (alarm_speaker == ip) {
    alarm_enabled = false;
    preferencias.putBool("al_en", false);
  }
  if (found) saveSpeakerAlarms();
  addSystemLog("ALARM", "Alarm DELETED for " + ip + (mac.length() >= 6 ? " [" + mac + "]" : "") + (found ? "" : " (there was none)"));
}

bool isSpeakerAlarmActive(String ip, String mac = "") {
  if (ip.length() > 0 && speakerAlarms.find(ip) != speakerAlarms.end()) {
    if (speakerAlarms[ip].enabled) return true;
  }
  String cleanMac = normalizeMacStr(mac);
  if (cleanMac.length() >= 6) {
    for (auto const& pair : speakerAlarms) {
      if (pair.second.mac == cleanMac && pair.second.enabled) return true;
    }
  }
  return false;
}

String getSpeakerAlarmsJson() {
  String json = "{";
  bool first = true;
  for (auto const& pair : speakerAlarms) {
    if (!first) json += ",";
    first = false;
    json += "\"" + escapeJsonString(pair.first) + "\":{";
    json += "\"enabled\":" + String(pair.second.enabled ? "true" : "false") + ",";
    json += "\"time\":\"" + escapeJsonString(pair.second.timeStr) + "\",";
    json += "\"preset\":" + String(pair.second.preset) + ",";
    json += "\"volume\":" + String(pair.second.volume) + ",";
    json += "\"mode\":" + String(pair.second.mode) + ",";
    json += "\"auto_off\":" + String(pair.second.autoOffMin) + ",";
    json += "\"mac\":\"" + escapeJsonString(pair.second.mac) + "\"";
    json += "}";
  }
  json += "}";
  return json;
}

void disableAlarm() {
  if (alarm_speaker.length() > 0) {
    disableSpeakerAlarm(alarm_speaker);
  } else {
    alarm_enabled = false;
    preferencias.putBool("al_en", false);
  }
  Serial.println("[MEM] One-time alarm completed and removed.");
}

void setAlarmConfig(bool enabled, String timeStr, int preset, int volume, String speakerIp, int mode = 3) {
  setSpeakerAlarmConfig(speakerIp, enabled, timeStr, preset, volume, mode);
}

unsigned long presetsRev = 1;

void guardarVirtualPreset(int num, String uriAndName, String source, int volume = 0) {
  int idx = getPresetIndex(num);
  if (idx == -1) return;
  presetsRev++;

  String val = source + "|" + uriAndName;
  if (volume > 0) {
    val += "|" + String(volume);
  }

  String key = "pr_" + String(num);
  preferencias.putString(key.c_str(), val);
  v_presets[idx] = val;
  Serial.printf("[MEM] Preset %d saved (%s): %s\n", num, source.c_str(), val.c_str());
}

String getVirtualPreset(int num) {
  int idx = getPresetIndex(num);
  if (idx == -1) return "";
  return v_presets[idx];
}

bool borrarVirtualPreset(int num) {
  int idx = getPresetIndex(num);
  if (idx == -1) return false;
  presetsRev++;
  String key = "pr_" + String(num);
  preferencias.remove(key.c_str());
  v_presets[idx] = "";
  Serial.printf("[MEMORY] Preset %d deleted (universal)\n", num);
  return true;
}

bool isSafeVolumeEnabled() {
  return safe_volume_enabled;
}

int getSafeVolumeLevel() {
  return safe_volume_level;
}

void setSafeVolumeConfig(bool enabled, int level) {
  safe_volume_enabled = enabled;
  safe_volume_level = (level >= 10 && level <= 60) ? level : 30;
  preferencias.putBool("safe_vol_en", safe_volume_enabled);
  preferencias.putInt("safe_vol_lvl", safe_volume_level);
  Serial.printf("[MEM] Safe volume: %s | Level: %d%%\n",
                safe_volume_enabled ? "ON" : "OFF", safe_volume_level);
}

bool isN7FlagEnabled(int idx);
int getPresetsModeRaw() {
  return presets_mode;
}
int getPresetsMode() {
  return 1;
}

void setPresetsMode(int mode) {
  presets_mode = (mode == 1) ? 1 : 0;
  preferencias.putInt("pr_mode", presets_mode);
  Serial.printf("[MEM] Presets mode: %s\n",
                (presets_mode == 1) ? "PER SPEAKER" : "SHARED (whole house)");
}

inline String getSpeakerMacSuffix(String mac) {
  mac.replace(":", "");
  mac.toUpperCase();
  if (mac.length() >= 6) {
    return mac.substring(mac.length() - 6);
  }
  return mac;
}

inline String getSpeakerPresetKey(String mac, int slot) {
  String sfx = getSpeakerMacSuffix(mac);
  return "p_" + sfx + "_" + String(slot);
}

inline void registerSpeakerMacForPresets(const String& mac) {
  String sfx = getSpeakerMacSuffix(mac);
  if (sfx.length() < 4 || sfx == "UNKNOWN") return;
  String wrapped = "," + preset_speaker_macs + ",";
  if (wrapped.indexOf("," + sfx + ",") == -1) {
    if (preset_speaker_macs.length() > 0) preset_speaker_macs += ",";
    preset_speaker_macs += sfx;
    preferencias.putString("spk_macs", preset_speaker_macs);
  }
}

void guardarPresetBocina(String mac, int num, String uriAndName, String source, int volume = 0) {
  presetsRev++;
  if (mac.length() == 0 || mac == "UNKNOWN") {
    guardarVirtualPreset(num, uriAndName, source, volume);
    return;
  }
  int idx = getPresetIndex(num);
  if (idx == -1) return;

  String val = source + "|" + uriAndName;
  if (volume > 0) {
    val += "|" + String(volume);
  }

  String key = getSpeakerPresetKey(mac, num);
  preferencias.putString(key.c_str(), val);
  registerSpeakerMacForPresets(mac);

  String cleanM = mac;
  cleanM.replace(":", "");
  cleanM.toUpperCase();
  if (speakerPresetsMap.find(cleanM) == speakerPresetsMap.end()) {
    speakerPresetsMap[cleanM].resize(12, "");
  }
  speakerPresetsMap[cleanM][idx] = val;
  Serial.printf("[MEM] Preset %d for speaker [%s] saved (%s): %s\n",
                num, cleanM.c_str(), source.c_str(), val.c_str());
}

bool borrarPresetBocina(String mac, int num) {
  presetsRev++;
  if (mac.length() == 0 || mac == "UNKNOWN") return borrarVirtualPreset(num);
  int idx = getPresetIndex(num);
  if (idx == -1) return false;
  String key = getSpeakerPresetKey(mac, num);
  preferencias.remove(key.c_str());
  String cleanM = mac;
  cleanM.replace(":", "");
  cleanM.toUpperCase();
  if (speakerPresetsMap.find(cleanM) != speakerPresetsMap.end() && speakerPresetsMap[cleanM].size() > (size_t)idx) {
    speakerPresetsMap[cleanM][idx] = "";
  }
  Serial.printf("[MEM] Preset %d of speaker [%s] deleted\n", num, cleanM.c_str());
  return true;
}

String getPresetBocina(String mac, int num) {
  int idx = getPresetIndex(num);
  if (idx == -1) return "";
  if (mac.length() == 0 || mac == "UNKNOWN") return getVirtualPreset(num);

  String cleanM = mac;
  cleanM.replace(":", "");
  cleanM.toUpperCase();

  if (speakerPresetsMap.find(cleanM) != speakerPresetsMap.end()) {
    if (speakerPresetsMap[cleanM].size() > (size_t)idx && speakerPresetsMap[cleanM][idx].length() > 0) {
      return speakerPresetsMap[cleanM][idx];
    }
  }

  String key = getSpeakerPresetKey(mac, num);
  String val = preferencias.getString(key.c_str(), "");
  if (val.length() > 0) {
    if (speakerPresetsMap.find(cleanM) == speakerPresetsMap.end()) {
      speakerPresetsMap[cleanM].resize(12, "");
    }
    speakerPresetsMap[cleanM][idx] = val;
    return val;
  }

  return getVirtualPreset(num);
}

void setDoubleTapEnabled(bool enabled) {
  double_tap_enabled = enabled;
  preferencias.putBool("dt_en", enabled);
  Serial.printf("[MEMORY] Double tap set to: %s\n", enabled ? "ON" : "OFF");
}

bool isDoubleTapEnabled() {
  return double_tap_enabled;
}

#define N7_FLAG_LONGPRESS    0
#define N7_FLAG_REPOINT      1
#define N7_FLAG_SPOTIFY_TRUE 2
#define N7_FLAG_FAST_PRESET  3
#define N7_FLAG_AUTO_PREPARE 4
#define N7_FLAG_SPOTIFY_RETRY 5
#define N7_FLAG_AUTO_UPGRADE 6
#define N7_FLAG_YELLOW_AUTOCLEAR 7
#define N7_FLAG_COUNT        8
static const char* N7_FLAG_KEYS[N7_FLAG_COUNT]  = { "n7_lp", "n7_rep", "n7_spt", "n7_fast", "n8_autoprep", "n9_sretry", "n9_upg", "n9_yclr" };
static const char* N7_FLAG_NAMES[N7_FLAG_COUNT] = { "long_press", "auto_repoint", "spotify_true", "fast_preset", "auto_prepare", "spotify_retry", "auto_upgrade", "yellow_autoclear" };

static bool N7_FLAG_DEFAULTS[N7_FLAG_COUNT]     = { true, true, true, true, false, true, true, true };
static bool n7FlagValues[N7_FLAG_COUNT];
static bool n7FlagsLoaded = false;

void loadN7Flags() {
  for (int i = 0; i < N7_FLAG_COUNT; i++) n7FlagValues[i] = preferencias.getBool(N7_FLAG_KEYS[i], N7_FLAG_DEFAULTS[i]);
  n7FlagsLoaded = true;
}
bool isStproServerMaster();
void setStproServerMaster(bool on);
bool isN7FlagEnabled(int idx) {
  if (idx < 0 || idx >= N7_FLAG_COUNT) return false;
  if (idx == N7_FLAG_SPOTIFY_TRUE) return true;
  if (idx == N7_FLAG_FAST_PRESET || idx == N7_FLAG_SPOTIFY_RETRY) return false;
  // The old "hold 3 s, then tap a preset within 10 s" save mode is retired: the speaker saves natively with a 3 s hold.
  if (idx == N7_FLAG_LONGPRESS) return false;
  if (idx == N7_FLAG_REPOINT || idx == N7_FLAG_AUTO_UPGRADE) return isStproServerMaster();
  if (!n7FlagsLoaded) loadN7Flags();
  return n7FlagValues[idx];
}
int n7FlagIndexByName(const String& name) {
  for (int i = 0; i < N7_FLAG_COUNT; i++) if (name == N7_FLAG_NAMES[i]) return i;
  return -1;
}
void setN7Flag(int idx, bool en) {
  if (idx < 0 || idx >= N7_FLAG_COUNT) return;
  if (idx == N7_FLAG_SPOTIFY_TRUE) en = true;
  if (idx == N7_FLAG_REPOINT || idx == N7_FLAG_AUTO_UPGRADE) { setStproServerMaster(en); return; }
  if (!n7FlagsLoaded) loadN7Flags();
  n7FlagValues[idx] = en;
  preferencias.putBool(N7_FLAG_KEYS[idx], en);
  addSystemLog("CONFIG", String("Feature '") + N7_FLAG_NAMES[idx] + "' -> " + (en ? "ON" : "OFF"));
}
String getN7FlagsJson() {
  String j = "{";
  for (int i = 0; i < N7_FLAG_COUNT; i++) {
    if (i) j += ",";
    j += "\"" + String(N7_FLAG_NAMES[i]) + "\":" + (isN7FlagEnabled(i) ? "true" : "false");
  }
  return j + "}";
}

String getCloudServerIp() {
  return preferencias.getString("cloud_ip", "");
}
void setCloudServerIp(const String& ip) {
  if (ip.length() < 7 || ip == "0.0.0.0") return;
  if (getCloudServerIp() != ip) preferencias.putString("cloud_ip", ip);
}

void noteCloudServerIpInUse(const String& ip) {
  String saved = getCloudServerIp();
  if (saved.length() < 7 || saved == ip || !isN7FlagEnabled(N7_FLAG_REPOINT)) setCloudServerIp(ip);
}

uint8_t getMargeForm() { return 0; }
void setMargeForm(uint8_t v) {
  (void)v;
  preferencias.putUChar("n9_mform", 0);
  addSystemLog("CONFIG", "Marge form: local only (s.t@IP)");
}

bool isStproServerMaster() { return preferencias.getBool("srvMst", true); }
void setStproServerMaster(bool on) {
  preferencias.putBool("srvMst", on);
  addSystemLog("CONFIG", String("Speakers use the STPro as their server -> ") + (on ? "ON (point them to the STPro automatically)" : "OFF (return them all to the factory cloud address)"));
}
bool isStproServerSeen() { return preferencias.getBool("srvSeen", false); }
void noteStproServerSeen() { if (!isStproServerSeen()) { preferencias.putBool("srvSeen", true); addSystemLog("CONFIG", "SPEAKERS & MODE panel opened: the master switch may now adopt speakers that still use the factory cloud address"); } }

static String fholdNorm(const String& k) { String s = k; s.replace(":", ""); s.trim(); s.toUpperCase(); return s; }
bool isFactoryHeld(const String& key) {
  String k = fholdNorm(key); if (k.length() == 0) return false;
  return preferencias.getString("fhold", "").indexOf("," + k + ",") != -1;
}
void setFactoryHeld(const String& key, bool on) {
  String k = fholdNorm(key); if (k.length() == 0) return;
  String s = preferencias.getString("fhold", "");
  if (s.length() == 0) s = ",";
  bool has = s.indexOf("," + k + ",") != -1;
  if (on && !has) s += k + ",";
  if (!on && has) s.replace("," + k + ",", ",");
  preferencias.putString("fhold", s.length() > 1 ? s : String(""));
}

bool isNetPoliceEnabled() { return preferencias.getBool("netPol", true); }
void setNetPoliceEnabled(bool on) { preferencias.putBool("netPol", on); addSystemLog("CONFIG", String("Network watch -> ") + (on ? "ON" : "OFF")); }

void saveWeeklyRebootConfig(bool enabled) {
  weekly_reboot_enabled = enabled;
  preferencias.putBool("wk_reboot", enabled);
  Serial.printf("[MEM] Weekly preventive reboot: %s\n", enabled ? "ON" : "OFF");
}

bool isWeeklyRebootEnabled() {
  return weekly_reboot_enabled;
}

void setInitSyncPending(bool pending) {
  init_sync_pending = pending;
  preferencias.putBool("init_sync_p", pending);
  Serial.printf("[MEM] First-time sync: %s\n", pending ? "PENDING" : "DONE");
}

bool isInitSyncPending() {
  return init_sync_pending;
}

bool isSpeakerLiberated(const String& ip_or_mac);

void setSpeakerLiberatedState(const String& ip_or_mac, bool liberated) {
  if (ip_or_mac == "" || ip_or_mac == "UNKNOWN") return;

  bool current = isSpeakerLiberated(ip_or_mac);
  if (liberated && !current) {
    if (liberated_speakers_list.length() > 0) liberated_speakers_list += ",";
    liberated_speakers_list += ip_or_mac;
    preferencias.putString("lib_spks", liberated_speakers_list);
    Serial.printf("[MEM] Speaker marked as released: %s\n", ip_or_mac.c_str());
  } else if (!liberated && current) {
    String wrapped = "," + liberated_speakers_list + ",";
    wrapped.replace("," + ip_or_mac + ",", ",");
    if (wrapped.startsWith(",")) wrapped = wrapped.substring(1);
    if (wrapped.endsWith(",")) wrapped = wrapped.substring(0, wrapped.length() - 1);
    liberated_speakers_list = wrapped;
    preferencias.putString("lib_spks", liberated_speakers_list);
    Serial.printf("[MEM] Speaker no longer released: %s\n", ip_or_mac.c_str());
  }
}

bool isSpeakerLiberated(const String& ip_or_mac) {
  if (ip_or_mac == "") return false;
  String target = "," + ip_or_mac + ",";
  String wrapped = "," + liberated_speakers_list + ",";
  return (wrapped.indexOf(target) != -1);
}

bool isSpeakerSynced(const String& mac_or_ip) {
  if (mac_or_ip == "" || mac_or_ip == "UNKNOWN") return false;
  String target = "," + mac_or_ip + ",";
  String wrapped = "," + synced_speakers_list + ",";
  return (wrapped.indexOf(target) != -1);
}

void markSpeakerSynced(const String& mac_or_ip) {
  if (mac_or_ip == "" || mac_or_ip == "UNKNOWN") return;
  if (!isSpeakerSynced(mac_or_ip)) {
    if (synced_speakers_list.length() > 0) synced_speakers_list += ",";
    synced_speakers_list += mac_or_ip;
    preferencias.putString("synced_spks", synced_speakers_list);
    Serial.printf("[MEM] Speaker marked as synced: %s\n", mac_or_ip.c_str());
  }
}

void saveLockedSpeakersNVS(const String& data) {
  preferencias.putString("lock_spks", data);
}

String getLockedSpeakersNVS() {
  return preferencias.getString("lock_spks", "");
}

void guardarConfig(String n_ssid, String n_pass, String n_mdns, String n_client, String n_secret, String n_account = "1234567", String n_lang = "") {
  preferencias.putString("ssid", n_ssid);
  preferencias.putString("pass", n_pass);
  preferencias.putString("mdns", n_mdns);
  preferencias.putString("s_client", n_client);
  preferencias.putString("s_secret", n_secret);
  preferencias.putString("b_acc", n_account);
  (void)n_lang;
  ui_language = "en";
  wifi_ssid = n_ssid;
  wifi_pass = n_pass;
  mdns_name = n_mdns;
  spot_client = n_client;
  spot_secret = n_secret;
  bose_account_id = n_account;
  Serial.println("[MEM] General settings saved.");
}

void guardarConfigSpotify(String n_client, String n_secret) {
  preferencias.putString("s_client", n_client);
  preferencias.putString("s_secret", n_secret);
  spot_client = n_client;
  spot_secret = n_secret;
  Serial.println("[MEM] Spotify app credentials saved.");
}

void guardarSpotifyUid(const String& uid) {
  if (uid == spot_uid) return;
  spot_uid = uid;
  if (uid.length() > 0) preferencias.putString("s_uid", uid);
  else preferencias.remove("s_uid");
  Serial.printf("[MEM] Spotify account ID: '%s'\n", uid.c_str());
}
void invalidarSpotifyUid() { guardarSpotifyUid(""); }

void guardarTokensSpotify(String n_refresh, String n_access, String n_user) {

  if (n_user != spot_user) invalidarSpotifyUid();
  preferencias.putString("s_refresh", n_refresh);
  preferencias.putString("s_access", n_access);
  preferencias.putString("s_user", n_user);
  spot_refresh = n_refresh;
  spot_access  = n_access;
  spot_user    = n_user;
  spotify_reauth_needed = false;
  spotifyTokenExpiresAt = millis() + (3300UL * 1000UL);
  Serial.println("[MEM] Spotify tokens saved.");
}

void guardarModoSpotify(bool is1Click) {
  preferencias.putBool("s_1click", is1Click);
  spot_1click = is1Click;
}

#include <nvs_flash.h>
#include <WiFi.h>

void desvincularSpotify() {
  preferencias.begin("stpro", false);
  preferencias.remove("s_refresh");
  preferencias.remove("s_access");
  preferencias.remove("s_user");
  preferencias.remove("s_uid");
  preferencias.remove("v_sync");
  preferencias.remove("s_client");
  preferencias.remove("s_secret");
  preferencias.remove("s_1click");

  spot_refresh = "";
  spot_access  = "";
  spot_user    = "";
  spot_uid     = "";
  spot_client  = "";
  spot_secret  = "";
  spot_1click  = false;
  vault_synced = false;

  Serial.println("[SPOTIFY] Account unlinked; tokens and credentials erased.");
}

void borrarMemoria() {

  preferencias.begin("stpro", false);
  preferencias.clear();
  preferencias.end();

  WiFi.disconnect(false, true);

  Serial.println("[MEM] Factory reset done.");
}

String exportarMemoriaJson() {
  String j = "{";
  j += "\"ssid\":\"" + escapeJsonString(wifi_ssid) + "\",";
  j += "\"pass\":\"" + escapeJsonString(wifi_pass) + "\",";
  j += "\"mdns\":\"" + escapeJsonString(mdns_name) + "\",";
  j += "\"s_client\":\"" + escapeJsonString(spot_client) + "\",";
  j += "\"s_secret\":\"" + escapeJsonString(spot_secret) + "\",";
  j += "\"s_refresh\":\"" + escapeJsonString(spot_refresh) + "\",";
  j += "\"s_access\":\"" + escapeJsonString(spot_access) + "\",";
  j += "\"s_user\":\"" + escapeJsonString(spot_user) + "\",";
  j += "\"b_acc\":\"" + escapeJsonString(bose_account_id) + "\",";
  j += "\"dt_en\":" + String(double_tap_enabled ? "true" : "false") + ",";
  j += "\"wk_reboot\":" + String(weekly_reboot_enabled ? "true" : "false") + ",";
  j += "\"v_sync\":" + String(vault_synced ? "true" : "false") + ",";
  j += "\"clock_disp\":" + String(clock_display_enabled ? "true" : "false") + ",";
  j += "\"s_1click\":" + String(spot_1click ? "true" : "false") + ",";
  j += "\"al_en\":" + String(alarm_enabled ? "true" : "false") + ",";
  j += "\"al_time\":\"" + escapeJsonString(alarm_time) + "\",";
  j += "\"al_pre\":" + String(alarm_preset) + ",";
  j += "\"al_vol\":" + String(alarm_volume) + ",";
  j += "\"al_spk\":\"" + escapeJsonString(alarm_speaker) + "\",";
  j += "\"al_mode\":" + String(alarm_mode) + ",";
  String storedAlarms = preferencias.getString("spk_alarms", "");
  j += "\"spk_alarms\":\"" + escapeJsonString(storedAlarms) + "\",";
  j += "\"spk_al_off\":\"" + escapeJsonString(preferencias.getString("spk_al_off", "")) + "\",";
  j += "\"ui_lang\":\"" + escapeJsonString(ui_language) + "\",";
  j += "\"tz\":\"" + escapeJsonString(tz_posix) + "\",";
  j += "\"safe_vol_en\":" + String(safe_volume_enabled ? "true" : "false") + ",";
  j += "\"safe_vol_lvl\":" + String(safe_volume_level) + ",";
  j += "\"pr_mode\":" + String(presets_mode) + ",";
  j += "\"last_ip\":\"" + escapeJsonString(last_known_ip) + "\",";
  j += "\"lib_spks\":\"" + escapeJsonString(liberated_speakers_list) + "\",";
  j += "\"synced_spks\":\"" + escapeJsonString(synced_speakers_list) + "\",";
  j += "\"spk_macs\":\"" + escapeJsonString(preset_speaker_macs) + "\",";
  j += "\"spk_mac_ip\":\"" + escapeJsonString(speaker_mac_ip_map) + "\",";
  j += "\"presets\":[";
  for (int i = 0; i < 12; i++) {
    if (i > 0) j += ",";
    j += "\"" + escapeJsonString(v_presets[i]) + "\"";
  }
  j += "],";

  String allMacSources = preset_speaker_macs + "," + liberated_speakers_list + "," + synced_speakers_list;
  for (auto const& kv : speakerPresetsMap) {
    allMacSources += "," + kv.first;
  }
  std::vector<String> uniqueSuffixes;
  int mStart = 0;
  while (mStart < (int)allMacSources.length()) {
    int mEnd = allMacSources.indexOf(',', mStart);
    if (mEnd == -1) mEnd = allMacSources.length();
    String token = allMacSources.substring(mStart, mEnd);
    token.trim();
    if (token.length() >= 6 && token.indexOf('.') == -1 && token != "UNKNOWN") {
      String sfx = getSpeakerMacSuffix(token);
      bool found = false;
      for (const String& ex : uniqueSuffixes) {
        if (ex == sfx) { found = true; break; }
      }
      if (!found) uniqueSuffixes.push_back(sfx);
    }
    mStart = mEnd + 1;
  }

  j += "\"spk_presets\":[";
  bool firstSpkPr = true;
  for (const String& sfx : uniqueSuffixes) {
    for (int i = 0; i < 12; i++) {
      String k = "p_" + sfx + "_" + String(PRESET_IDS[i]);
      String val = preferencias.getString(k.c_str(), "");
      if (val.length() > 0 && val != "|") {
        if (!firstSpkPr) j += ",";
        firstSpkPr = false;
        j += "\"" + escapeJsonString(k + "=" + val) + "\"";
      }
    }
  }
  j += "]";
  j += "}";
  return j;
}

static String _getJsonStr(const String& json, const String& key) {
  int kIdx = json.indexOf("\"" + key + "\"");
  if (kIdx == -1) return "";
  int colon = json.indexOf(':', kIdx);
  if (colon == -1) return "";
  int q1 = json.indexOf('"', colon);
  if (q1 == -1) return "";
  int q2 = q1 + 1;
  while (q2 < (int)json.length()) {
    if (json[q2] == '"' && json[q2 - 1] != '\\') break;
    q2++;
  }
  if (q2 >= (int)json.length()) return "";
  String res = json.substring(q1 + 1, q2);
  res.replace("\\\"", "\"");
  res.replace("\\\\", "\\");
  return res;
}

static bool _getJsonBool(const String& json, const String& key, bool defVal = false) {
  int kIdx = json.indexOf("\"" + key + "\"");
  if (kIdx == -1) return defVal;
  int colon = json.indexOf(':', kIdx);
  if (colon == -1) return defVal;
  String sub = json.substring(colon + 1, min((int)json.length(), colon + 10));
  sub.trim();
  if (sub.startsWith("true") || sub.startsWith("1")) return true;
  if (sub.startsWith("false") || sub.startsWith("0")) return false;
  return defVal;
}

static int _getJsonInt(const String& json, const String& key, int defVal = 0) {
  int kIdx = json.indexOf("\"" + key + "\"");
  if (kIdx == -1) return defVal;
  int colon = json.indexOf(':', kIdx);
  if (colon == -1) return defVal;
  int comma = json.indexOf(',', colon);
  int brace = json.indexOf('}', colon);
  int endPos = (comma != -1 && (brace == -1 || comma < brace)) ? comma : brace;
  if (endPos == -1) endPos = json.length();
  String valStr = json.substring(colon + 1, endPos);
  valStr.trim();
  valStr.replace("\"", "");
  return valStr.toInt();
}

bool importarMemoriaJson(const String& json) {
  if (json.length() < 20) return false;
  preferencias.begin("stpro", false);

  String s_ssid = _getJsonStr(json, "ssid");
  String s_pass = _getJsonStr(json, "pass");
  String s_mdns = _getJsonStr(json, "mdns");
  String s_client = _getJsonStr(json, "s_client");
  String s_secret = _getJsonStr(json, "s_secret");
  String s_refresh = _getJsonStr(json, "s_refresh");
  String s_access = _getJsonStr(json, "s_access");
  String s_user = _getJsonStr(json, "s_user");
  String s_bacc = _getJsonStr(json, "b_acc");
  String s_lang = _getJsonStr(json, "ui_lang");
  String s_last_ip = _getJsonStr(json, "last_ip");
  String s_spk_alarms = _getJsonStr(json, "spk_alarms");
  String s_lib_spks = _getJsonStr(json, "lib_spks");
  String s_synced_spks = _getJsonStr(json, "synced_spks");
  String s_spk_macs = _getJsonStr(json, "spk_macs");
  String s_spk_mac_ip = _getJsonStr(json, "spk_mac_ip");

  if (s_ssid != "") preferencias.putString("ssid", s_ssid);
  if (s_pass != "") preferencias.putString("pass", s_pass);
  if (s_mdns != "") preferencias.putString("mdns", s_mdns);
  if (s_client != "") preferencias.putString("s_client", s_client);
  if (s_secret != "") preferencias.putString("s_secret", s_secret);
  if (s_refresh != "") preferencias.putString("s_refresh", s_refresh);
  if (s_access != "") preferencias.putString("s_access", s_access);
  if (s_user != "") preferencias.putString("s_user", s_user);
  if (s_bacc != "") preferencias.putString("b_acc", s_bacc);
  if (s_lang != "") preferencias.putString("ui_lang", s_lang);
  { String s_tz = _getJsonStr(json, "tz"); if (s_tz != "") preferencias.putString("tz", s_tz); }
  if (s_last_ip != "") preferencias.putString("last_ip", s_last_ip);
  if (s_spk_alarms != "") preferencias.putString("spk_alarms", s_spk_alarms);
  {
    String s_al_off = _getJsonStr(json, "spk_al_off");
    if (s_al_off != "") preferencias.putString("spk_al_off", s_al_off);
  }
  if (s_lib_spks != "") preferencias.putString("lib_spks", s_lib_spks);
  if (s_synced_spks != "") preferencias.putString("synced_spks", s_synced_spks);
  if (s_spk_macs != "") preferencias.putString("spk_macs", s_spk_macs);
  if (s_spk_mac_ip != "") preferencias.putString("spk_mac_ip", s_spk_mac_ip);

  preferencias.putBool("dt_en", _getJsonBool(json, "dt_en", false));
  preferencias.putBool("wk_reboot", _getJsonBool(json, "wk_reboot", false));
  weekly_reboot_enabled = preferencias.getBool("wk_reboot", false);
  preferencias.putBool("v_sync", _getJsonBool(json, "v_sync", false));
  preferencias.putBool("clock_disp", _getJsonBool(json, "clock_disp", false));
  preferencias.putBool("s_1click", _getJsonBool(json, "s_1click", false));
  preferencias.putBool("al_en", _getJsonBool(json, "al_en", false));
  preferencias.putString("al_time", _getJsonStr(json, "al_time"));
  preferencias.putInt("al_pre", _getJsonInt(json, "al_pre", 1));
  preferencias.putInt("al_vol", _getJsonInt(json, "al_vol", 25));
  preferencias.putString("al_spk", _getJsonStr(json, "al_spk"));
  preferencias.putInt("al_mode", _getJsonInt(json, "al_mode", 3));
  preferencias.putBool("safe_vol_en", _getJsonBool(json, "safe_vol_en", false));
  preferencias.putInt("safe_vol_lvl", _getJsonInt(json, "safe_vol_lvl", 30));
  preferencias.putInt("pr_mode", _getJsonInt(json, "pr_mode", 0));

  int pArrayIdx = json.indexOf("\"presets\":[");
  if (pArrayIdx != -1) {
    int start = pArrayIdx + 11;
    int endArr = json.indexOf(']', start);
    if (endArr != -1) {
      String arrContent = json.substring(start, endArr);
      int pIdx = 0;
      int search = 0;
      while (search < (int)arrContent.length() && pIdx < 12) {
        int q1 = arrContent.indexOf('"', search);
        if (q1 == -1) break;
        int q2 = q1 + 1;
        while (q2 < (int)arrContent.length()) {
          if (arrContent[q2] == '"' && arrContent[q2 - 1] != '\\') break;
          q2++;
        }
        if (q2 >= (int)arrContent.length()) break;
        String pVal = arrContent.substring(q1 + 1, q2);
        pVal.replace("\\\"", "\"");
        pVal.replace("\\\\", "\\");
        String key = "pr_" + String(PRESET_IDS[pIdx]);
        preferencias.putString(key.c_str(), pVal);
        pIdx++;
        search = q2 + 1;
      }
    }
  }

  speakerPresetsMap.clear();
  int spArrayIdx = json.indexOf("\"spk_presets\":[");
  if (spArrayIdx != -1) {
    int start = spArrayIdx + 15;
    int endArr = json.indexOf(']', start);
    if (endArr != -1) {
      String arrContent = json.substring(start, endArr);
      int search = 0;
      while (search < (int)arrContent.length()) {
        int q1 = arrContent.indexOf('"', search);
        if (q1 == -1) break;
        int q2 = q1 + 1;
        while (q2 < (int)arrContent.length()) {
          if (arrContent[q2] == '"' && arrContent[q2 - 1] != '\\') break;
          q2++;
        }
        if (q2 >= (int)arrContent.length()) break;
        String entry = arrContent.substring(q1 + 1, q2);
        entry.replace("\\\"", "\"");
        entry.replace("\\\\", "\\");
        int eq = entry.indexOf('=');
        if (eq > 2) {
          String k = entry.substring(0, eq);
          String v = entry.substring(eq + 1);
          preferencias.putString(k.c_str(), v);
          int u1 = k.indexOf('_');
          int u2 = k.indexOf('_', u1 + 1);
          if (u1 != -1 && u2 != -1) {
            String sfx = k.substring(u1 + 1, u2);
            registerSpeakerMacForPresets(sfx);
          }
        }
        search = q2 + 1;
      }
    }
  }

  Serial.println("[MEM] Settings (including per-speaker presets) imported.");
  initMemoria();
  return true;
}

#endif
