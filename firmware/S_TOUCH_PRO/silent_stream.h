#ifndef SILENT_STREAM_H
#define SILENT_STREAM_H

#include <WebServer.h>
#include <pgmspace.h>
#include <vector>
#include <map>

std::map<String, unsigned long> lastPresetSelectionByIp;
void notePresetSelection(const String& ip) {
  if (ip.length() >= 7) lastPresetSelectionByIp[ip] = millis();
}
bool hadRecentPresetSelection(const String& ip, unsigned long windowMs) {
  auto it = lastPresetSelectionByIp.find(ip);
  return (it != lastPresetSelectionByIp.end() && millis() - it->second < windowMs);
}

const uint8_t SILENT_MP3_FRAME[84] PROGMEM = {
  0xff, 0xf3, 0x44, 0xc4, 0x00, 0x00, 0x00, 0x03, 0x48, 0x00, 0x00, 0x00,
  0x00, 0x4c, 0x41, 0x4d, 0x45, 0x33, 0x2e, 0x31, 0x30, 0x30, 0xaa, 0xaa,
  0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
  0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
  0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
  0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa,
  0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa, 0xaa
};

struct PresetEvent {
  unsigned long timeSec;
  String speakerIp;
  int rawPreset;
  int finalPreset;
  String tapType;
  String source;
  String title;
  String status;
};

#define MAX_PRESET_LOGS 15
PresetEvent presetLogs[MAX_PRESET_LOGS];
int presetLogCount = 0;

void registrarPresetLog(String ip, int rawP, int finalP, String tapType, String source, String title, String status) {
  if (presetLogCount < MAX_PRESET_LOGS) {
    presetLogs[presetLogCount] = { millis() / 1000, ip, rawP, finalP, tapType, source, title, status };
    presetLogCount++;
  } else {
    for (int i = 0; i < MAX_PRESET_LOGS - 1; i++) {
      presetLogs[i] = presetLogs[i + 1];
    }
    presetLogs[MAX_PRESET_LOGS - 1] = { millis() / 1000, ip, rawP, finalP, tapType, source, title, status };
  }
}

void updatePresetLogStatus(const String& ip, const String& status) {
  unsigned long nowSec = millis() / 1000;
  for (int i = presetLogCount - 1; i >= 0; i--) {
    if (presetLogs[i].speakerIp != ip) continue;
    if (nowSec - presetLogs[i].timeSec > 90) return;
    if (presetLogs[i].status == "TRIGGERED" || presetLogs[i].status == "DISPATCHING" || presetLogs[i].status == "OK") {
      presetLogs[i].status = status;
    }
    return;
  }
}

void clearPresetLogs() {
  for (int i = 0; i < presetLogCount; i++) presetLogs[i] = { 0, "", 0, 0, "", "", "", "" };
  presetLogCount = 0;
}

String getPresetLogsJson() {
  String json = "[";
  for (int i = presetLogCount - 1; i >= 0; i--) {
    if (i < presetLogCount - 1) json += ",";
    json += "{\"timeSec\":" + String(presetLogs[i].timeSec) +
            ",\"ip\":\"" + presetLogs[i].speakerIp + "\"" +
            ",\"raw\":" + String(presetLogs[i].rawPreset) +
            ",\"final\":" + String(presetLogs[i].finalPreset) +
            ",\"tap\":\"" + presetLogs[i].tapType + "\"" +
            ",\"source\":\"" + presetLogs[i].source + "\"" +
            ",\"title\":\"" + escapeJsonString(presetLogs[i].title) + "\"" +
            ",\"status\":\"" + presetLogs[i].status + "\"}";
  }
  json += "]";
  return json;
}

extern void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac, bool isPhysical);
extern void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac);
extern void triggerPresetPlayback(int presetId, String speakerIp);
extern bool isDoubleTapEnabled();
extern String getVirtualPreset(int num);
extern String getPresetBocina(String mac, int num);
extern int getPresetsMode();
extern String getMacFromRadar(const String& ip);

void serveSilentMp3(WebServer& server) {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "0");
  server.sendHeader("icy-name", "Ready");

  uint8_t buffer[84 * 8];
  for (int i = 0; i < 8; i++) {
    memcpy_P(buffer + (i * 84), SILENT_MP3_FRAME, 84);
  }

  server.setContentLength(sizeof(buffer));
  server.send(200, "audio/mpeg", "");
  server.client().write(buffer, sizeof(buffer));
}

struct PhysicalDispatchRec {
  int slot = 0;
  unsigned long ms = 0;
  char channel = 0;
  bool paired = false;
};
std::map<String, PhysicalDispatchRec> physicalDispatchByIp;
#define PHYS_DEDUP_WINDOW_MS 30000UL

bool physicalDispatchIsDuplicate(const String& ip, int slot, char channel) {
  unsigned long n = millis();
  auto it = physicalDispatchByIp.find(ip);
  if (it != physicalDispatchByIp.end()) {
    PhysicalDispatchRec& r = it->second;
    if (r.slot == slot && r.channel != channel && !r.paired && (n - r.ms) < PHYS_DEDUP_WINDOW_MS) {
      r.paired = true;
      return true;
    }
  }
  PhysicalDispatchRec nr;
  nr.slot = slot; nr.ms = n; nr.channel = channel; nr.paired = false;
  physicalDispatchByIp[ip] = nr;
  return false;
}

void physicalDispatchTouch(const String& ip, int slot) {
  auto it = physicalDispatchByIp.find(ip);
  if (it != physicalDispatchByIp.end() && it->second.slot == slot && !it->second.paired) it->second.ms = millis();
}

extern bool isN7FlagEnabled(int idx);

String presetImageKey(const String& macIn, int slot) {
  String mac = macIn; mac.replace(":", ""); mac.toUpperCase();
  if (getPresetsMode() == 1 && mac.length() >= 6) return "ri_" + mac.substring(mac.length() - 6) + "_" + String(slot);
  return "ri_" + String(slot);
}
String getPresetImageUrl(const String& mac, int slot) {
  extern Preferences preferencias;
  String v = preferencias.getString(presetImageKey(mac, slot).c_str(), "");

  if (v.length() == 0 && getPresetsMode() == 1) v = preferencias.getString(("ri_" + String(slot)).c_str(), "");
  return v;
}
void setPresetImageUrl(const String& mac, int slot, const String& url) {
  extern Preferences preferencias;
  String k = presetImageKey(mac, slot);
  if (url.length() == 0) preferencias.remove(k.c_str());
  else preferencias.putString(k.c_str(), url);
}

void parsePresetFields(const String& saved, String& src, String& uri, String& name) {
  src = ""; uri = ""; name = "";
  int s1 = saved.indexOf('|');
  if (s1 == -1) return;
  src = saved.substring(0, s1);
  String rest = saved.substring(s1 + 1);
  int s2 = rest.indexOf('|');
  uri = (s2 != -1) ? rest.substring(0, s2) : rest;
  String rem = (s2 != -1) ? rest.substring(s2 + 1) : "";
  int s3 = rem.indexOf('|');
  name = (s3 != -1) ? rem.substring(0, s3) : rem;
}

bool isNativeRadioPreset(const String& src, const String& uri) {
  if (src == "" || src == "SPOTIFY" || src == "EMPTY" || src == "VACIO") return false;
  return uri.startsWith("http://") || uri.startsWith("https://");
}

void sendStationJson(WebServer& server, const String& name, const String& streamUrl, const String& imageUrl) {
  extern String escapeJsonString(const String& s);
  bool isPl = streamUrl.endsWith(".m3u") || streamUrl.endsWith(".pls") || streamUrl.indexOf(".m3u?") != -1 || streamUrl.indexOf(".pls?") != -1;
  String su = escapeJsonString(streamUrl);
  String j = "{\"name\":\"" + escapeJsonString(name) + "\",\"streamType\":\"liveRadio\",";
  if (imageUrl.length() > 0) j += "\"imageUrl\":\"" + escapeJsonString(imageUrl) + "\",";
  j += "\"audio\":{\"isRealtime\":true,\"hasPlaylist\":" + String(isPl ? "true" : "false") + ",\"streamUrl\":\"" + su + "\","
       "\"streams\":[{\"streamUrl\":\"" + su + "\",\"isRealtime\":true,\"hasPlaylist\":" + String(isPl ? "true" : "false") + "}]}}";
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.send(200, "application/json", j);
}

void feedActivePresetSilence() {}
void delayWithSilenceFeed(unsigned long durationMs) {
  unsigned long start = millis();
  while (millis() - start < durationMs) {
    unsigned long elapsed = millis() - start;
    unsigned long step = (durationMs - elapsed > 50) ? 50 : (durationMs - elapsed);
    if (step > 0) delay(step);
    yield();
  }
}

#endif
