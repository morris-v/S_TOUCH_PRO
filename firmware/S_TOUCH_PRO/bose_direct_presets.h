#ifndef BOSE_DIRECT_PRESETS_H
#define BOSE_DIRECT_PRESETS_H

#include <HTTPClient.h>
#include <WiFi.h>
#include <map>

#define PRESET_PUSH_ECHO_WINDOW_MS 45000UL
std::map<String, unsigned long> presetPushMsByIp;
void notePresetPush(const String& ip) {
  if (ip.length() >= 7) presetPushMsByIp[ip] = millis();
}
bool isPresetPushEcho(const String& ip) {
  auto it = presetPushMsByIp.find(ip);
  if (it == presetPushMsByIp.end()) return false;
  if (millis() - it->second < PRESET_PUSH_ECHO_WINDOW_MS) return true;
  presetPushMsByIp.erase(it);
  return false;
}

static String escapeXml(const String& src) {
  String out = "";
  out.reserve(src.length() + 8);
  for (size_t i = 0; i < src.length(); i++) {
    char c = src.charAt(i);
    if (c == '&') out += "&amp;";
    else if (c == '<') out += "&lt;";
    else if (c == '>') out += "&gt;";
    else if (c == '"') out += "&quot;";
    else if (c == '\'') out += "&apos;";
    else out += c;
  }
  return out;
}

bool pushDirectPreset(const String& speakerIp, int slotId, const String& itemName, const String& locationUrl, bool playChime) {
  if (slotId < 1 || slotId > 6) return false;

  unsigned long nowSec = millis() / 1000 + 1710000000;
  String url = "http://" + speakerIp + ":8090/storePreset";
  String cleanItemName = escapeXml(itemName);

  String xmlPayload = "<preset id=\"" + String(slotId) + "\" createdOn=\"" + String(nowSec) + "\" updatedOn=\"" + String(nowSec) + "\">"
                      "  <ContentItem source=\"LOCAL_INTERNET_RADIO\" type=\"stationurl\" location=\"" + locationUrl + "\" sourceAccount=\"\" isPresetable=\"true\">"
                      "    <itemName>" + cleanItemName + "</itemName>"
                      "  </ContentItem>"
                      "</preset>";

  HTTPClient http;
  http.begin(url);
  http.addHeader("Content-Type", "text/xml");
  http.setTimeout(3000);

  notePresetPush(speakerIp);
  int code = http.POST(xmlPayload);
  http.end();
  notePresetPush(speakerIp);

  if (code == 200) {
    Serial.printf("[DIRECT PRESET] Slot %d ('%s') saved to the NVRAM of %s\n", slotId, itemName.c_str(), speakerIp.c_str());

    if (playChime) {
      HTTPClient httpBeep;
      httpBeep.begin("http://" + speakerIp + ":8090/playNotification");
      httpBeep.setTimeout(1500);
      httpBeep.GET();
      httpBeep.end();
      Serial.printf("[PRESET] Confirmation chime on %s\n", speakerIp.c_str());
    }
    return true;
  } else {
    Serial.printf("[PRESET] Error saving slot %d on %s (HTTP %d)\n", slotId, speakerIp.c_str(), code);
    return false;
  }
}

bool pushDirectPreset(const String& speakerIp, int slotId, const String& itemName, const String& locationUrl) {
  return pushDirectPreset(speakerIp, slotId, itemName, locationUrl, true);
}

bool pushAllDirectPresets(const String& speakerIp, const String& espIp, bool isInitialSync = false, const String& speakerMac = "") {
  extern String getVirtualPreset(int num);
  extern String getPresetBocina(String mac, int num);
  extern int getPresetsMode();
  if (isInitialSync) {
    Serial.println("\n======================================================================");
    Serial.printf("[PRESET] Writing presets to %s...\n", speakerIp.c_str());
  } else {
    Serial.printf("[PRESET] Writing the 6 presets to %s (mode: %s)...\n",
                  speakerIp.c_str(), (getPresetsMode() == 1) ? "Independent" : "Universal");
  }

  bool allOk = true;
  for (int i = 1; i <= 6; i++) {
    String presetData = (getPresetsMode() == 1 && speakerMac.length() > 0) ? getPresetBocina(speakerMac, i) : getVirtualPreset(i);
    String name = "Preset " + String(i);

    if (presetData.length() > 0) {
      int split1 = presetData.indexOf('|');
      if (split1 != -1) {
        String rest = presetData.substring(split1 + 1);
        int split2 = rest.indexOf('|');
        if (split2 != -1) {
          String rem = rest.substring(split2 + 1);
          int split3 = rem.indexOf('|');
          name = (split3 != -1) ? rem.substring(0, split3) : rem;
        }
      }
    }

    {
      extern bool isN7FlagEnabled(int idx);
      extern bool speakerPresetIsNative(const String& ip, int slot);
      extern String speakerPresetBlock(const String& ip, int slot, unsigned long maxAgeMs);
      extern bool pushNativePresetItem(const String& ip, int slot, const String& src, const String& uri, const String& name, const String& img, bool chime);
      extern void parsePresetFields(const String& saved, String& src, String& uri, String& name);
      extern String getPresetImageUrl(const String& mac, int slot);
      if (STPRO_BOSE_ONLY && speakerPresetIsNative(speakerIp, i)) {
        String blk = speakerPresetBlock(speakerIp, i, 300000UL);
        if (blk.indexOf("/station.mp3?") != -1 && blk.indexOf("//" + espIp + "/station.mp3?") == -1) {
          String fs, fu, fn;
          parsePresetFields(presetData, fs, fu, fn);
          if (fu.startsWith("http")) pushNativePresetItem(speakerIp, i, fs, fu, fn.length() ? fn : name, getPresetImageUrl(speakerMac, i), false);
        }
        continue;
      }

      if (STPRO_BOSE_ONLY) {
        String fs, fu, fn;
        parsePresetFields(presetData, fs, fu, fn);
        extern bool isSpeakerInStandby(const String& ip);
        if (!isSpeakerInStandby(speakerIp)) { allOk = false; continue; }
        if (fu.length() && fu.indexOf("/preset/") == -1 && (fu.startsWith("spotify:") || fu.startsWith("http"))) {
          if (!pushNativePresetItem(speakerIp, i, fs, fu, fn.length() ? fn : name, getPresetImageUrl(speakerMac, i), false)) allOk = false;
          delay(200);
        }
        continue;
      }
    }

  }

  if (allOk) {
    HTTPClient httpBeep;
    httpBeep.begin("http://" + speakerIp + ":8090/playNotification");
    httpBeep.setTimeout(1500);
    httpBeep.GET();
    httpBeep.end();
    Serial.printf("[PRESET] Sync chime on %s\n", speakerIp.c_str());
  }

  if (isInitialSync) {
    if (allOk) {
      Serial.printf("[PRESET] All presets written to %s\n", speakerIp.c_str());
    } else {
      Serial.printf("[PRESET] Some presets could not be written to %s\n", speakerIp.c_str());
    }
    Serial.println("======================================================================\n");
  }

  return allOk;
}

String auditSpeakerPresets(const String& speakerIp, const String& espIp) {
  HTTPClient http;
  http.begin("http://" + speakerIp + ":8090/presets");
  http.setTimeout(3500);
  int httpCode = http.GET();

  if (httpCode != 200) {
    http.end();
    return "{\"error\":\"Could not reach the speaker on port 8090\",\"code\":" + String(httpCode) + "}";
  }

  String payload = http.getString();
  http.end();

  extern bool bmxRegistryDelivered;
  bool allSynced = true;
  bool anyHybrid = false;
  String slotsJson = "";

  for (int i = 1; i <= 6; i++) {
    if (i > 1) slotsJson += ",";

    String slotTag = "<preset id=\"" + String(i) + "\"";
    int pStart = payload.indexOf(slotTag);
    if (pStart == -1) {
      slotTag = "<preset id='" + String(i) + "'";
      pStart = payload.indexOf(slotTag);
    }

    if (pStart == -1) {
      slotsJson += "{\"id\":" + String(i) + ",\"status\":\"EMPTY\",\"name\":\"Unassigned\",\"location\":\"\",\"isHybrid\":false}";
      allSynced = false;
      continue;
    }

    int pEnd = payload.indexOf("</preset>", pStart);
    if (pEnd == -1) pEnd = payload.length();
    String block = payload.substring(pStart, pEnd);

    String name = "Preset " + String(i);
    int nStart = block.indexOf("<itemName>");
    if (nStart != -1) {
      nStart += 10;
      int nEnd = block.indexOf("</itemName>", nStart);
      if (nEnd != -1) name = block.substring(nStart, nEnd);
    }

    String location = "";
    int lStart = block.indexOf("location=\"");
    if (lStart != -1) {
      lStart += 10;
      int lEnd = block.indexOf("\"", lStart);
      if (lEnd != -1) location = block.substring(lStart, lEnd);
    }

    String source = "";
    int sStart = block.indexOf("source=\"");
    if (sStart != -1) {
      sStart += 8;
      int sEnd = block.indexOf("\"", sStart);
      if (sEnd != -1) source = block.substring(sStart, sEnd);
    }

    bool isHybrid = (location.indexOf(espIp + "/preset/" + String(i) + ".mp3") != -1);
    if (isHybrid) anyHybrid = true;
    String status = isHybrid ? "SYNCED" : (location.length() > 0 ? "EXTERNAL" : "EMPTY");
    if (!isHybrid) allSynced = false;

    extern String escapeJsonString(const String& s);
    slotsJson += "{\"id\":" + String(i) +
                 ",\"status\":\"" + escapeJsonString(status) + "\"" +
                 ",\"name\":\"" + escapeJsonString(name) + "\"" +
                 ",\"source\":\"" + escapeJsonString(source) + "\"" +
                 ",\"location\":\"" + escapeJsonString(location) + "\"" +
                 ",\"isHybrid\":" + (isHybrid ? "true" : "false") + "}";
  }

  bool cloudAuthorized = bmxRegistryDelivered || anyHybrid;
  String json = "{\"speakerIp\":\"" + escapeJsonString(speakerIp) + "\","
                "\"cloudAuthorized\":" + (cloudAuthorized ? "true" : "false") + ","
                "\"allSynced\":" + (allSynced ? "true" : "false") + ","
                "\"slots\":[" + slotsJson + "]}";
  return json;
}

#endif
