#ifndef GABBO_WS_8080_H
#define GABBO_WS_8080_H

#include <WiFi.h>
#include <HTTPClient.h>
#include <lwip/sockets.h>
#include <map>

std::map<String, unsigned long> lpBlockUntilByIp;
void blockLongPressDetection(const String& ip, unsigned long ms) {
  if (ip.length() < 7) return;
  unsigned long until = millis() + ms;
  auto it = lpBlockUntilByIp.find(ip);
  if (it == lpBlockUntilByIp.end() || (long)(until - it->second) > 0) lpBlockUntilByIp[ip] = until;
}
bool isLongPressDetectionBlocked(const String& ip) {
  auto it = lpBlockUntilByIp.find(ip);
  if (it == lpBlockUntilByIp.end()) return false;
  if ((long)(millis() - it->second) < 0) return true;
  lpBlockUntilByIp.erase(it);
  return false;
}

class GabboClient {
private:
  WiFiClient client;

  void sendWsTextFrame(const String& payload) {
    size_t len = payload.length();
    uint8_t mask[4] = { 0x3A, 0x7F, 0x91, 0x4B };

    client.write((uint8_t)0x81);

    if (len < 126) {
      client.write((uint8_t)(0x80 | len));
    } else if (len <= 65535) {
      client.write((uint8_t)(0x80 | 126));
      client.write((uint8_t)((len >> 8) & 0xFF));
      client.write((uint8_t)(len & 0xFF));
    } else {

      return;
    }

    client.write(mask, 4);

    for (size_t i = 0; i < len; i++) {
      client.write((uint8_t)(payload[i] ^ mask[i % 4]));
    }
    client.flush();
  }

public:

  bool rescueSpeaker(const String& speakerIp, const String& deviceId, const String& speakerName, const String& accountId) {
    String devId = deviceId;
    String devName = speakerName;

    if (devId == "" || devId == "UNKNOWN" || devName == "" || devName == "Bose Speaker" || devName.indexOf("Bose (") != -1) {
      HTTPClient httpInfo;
      httpInfo.begin("http://" + speakerIp + ":8090/info");
      httpInfo.setTimeout(2000);
      if (httpInfo.GET() == 200) {
        String infoXml = httpInfo.getString();
        int macStart = infoXml.indexOf("deviceID=\"");
        if (macStart != -1) {
          int macEnd = infoXml.indexOf("\"", macStart + 10);
          if (macEnd != -1) devId = infoXml.substring(macStart + 10, macEnd);
        }
        int nStart = infoXml.indexOf("<name>");
        if (nStart != -1) {
          int nEnd = infoXml.indexOf("</name>", nStart + 6);
          if (nEnd != -1) {
            String exName = infoXml.substring(nStart + 6, nEnd);
            exName.trim();
            if (exName.length() > 0) devName = exName;
          }
        }
      }
      httpInfo.end();
    }
    if (devId == "" || devId == "UNKNOWN") devId = "000000000000";
    if (devName == "" || devName == "Bose Speaker") devName = "Bose SoundTouch";

    Serial.printf("[GABBO 8080] Connecting to ws://%s:8080/ (proto 'gabbo') to set up '%s' (DevID: %s)...\n",
                  speakerIp.c_str(), devName.c_str(), devId.c_str());
    client.setTimeout(4000);

    if (!client.connect(speakerIp.c_str(), 8080, 4000)) {
      Serial.println("[GABBO 8080] Could not connect to port 8080.");
      return false;
    }

    String handshake = "GET / HTTP/1.1\r\n"
                       "Host: " + speakerIp + ":8080\r\n"
                       "Upgrade: websocket\r\n"
                       "Connection: Upgrade\r\n"
                       "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
                       "Sec-WebSocket-Version: 13\r\n"
                       "Sec-WebSocket-Protocol: gabbo\r\n\r\n";
    client.print(handshake);

    unsigned long start = millis();
    bool upgraded = false;
    String resp = "";
    while (millis() - start < 3000) {
      if (client.available()) {
        char c = client.read();
        resp += c;
        if (resp.indexOf("101 Switching Protocols") != -1 && resp.endsWith("\r\n\r\n")) {
          upgraded = true;
          break;
        }
      }
      delay(10);
    }

    if (!upgraded) {
      Serial.println("[GABBO 8080] WebSocket 101 handshake failed.");
      client.stop();
      return false;
    }

    Serial.println("[GABBO 8080] Handshake 101 OK. Sending setup messages...");

    String xmlLang = "<?xml version=\"1.0\"?><msg><header deviceID=\"" + devId + "\" url=\"language\" method=\"POST\"><request requestID=\"74\"><info mainNode=\"language\" type=\"new\"/><sourceItem source=\"SETTINGS\" sourceAccount=\"" + devId + "\"/></request></header><body><sysLanguage>3</sysLanguage></body></msg>";
    Serial.println("[GABBO 8080] ↳ 1/5 Enviando sysLanguage(3)...");
    sendWsTextFrame(xmlLang);
    delay(2000);

    String xmlName = "<msg><header deviceID=\"" + devId + "\" url=\"name\" method=\"POST\"><request requestID=\"30\"></request></header><body><name>" + devName + "</name></body></msg>";
    Serial.println("[GABBO 8080] ↳ 2/5 Enviando nombre...");
    sendWsTextFrame(xmlName);
    delay(2000);

    String xmlAcc = "<msg><header deviceID=\"" + devId + "\" url=\"setMargeAccount\" method=\"POST\"><request requestID=\"31\"></request></header><body><PairDeviceWithAccount><accountId>" + accountId + "</accountId><userAuthToken>Bearer STPro</userAuthToken></PairDeviceWithAccount></body></msg>";
    Serial.println("[GABBO 8080] 3/5 Linking the Marge account...");
    sendWsTextFrame(xmlAcc);
    delay(2000);

    String xmlReady = "<msg><header deviceID=\"" + devId + "\" url=\"setup\" method=\"POST\"><request requestID=\"100\"></request></header><body><setupState state=\"SETUP_READY\"/></body></msg>";
    Serial.println("[GABBO 8080] ↳ 4/5 Marcando SETUP_READY...");
    sendWsTextFrame(xmlReady);
    delay(2000);

    String xmlLeave = "<msg><header deviceID=\"" + devId + "\" url=\"setup\" method=\"POST\"><request requestID=\"32\"></request></header><body><setupState state=\"SETUP_LEAVE\" /></body></msg>";
    Serial.println("[GABBO 8080] 5/5 Closing setup (SETUP_LEAVE)...");
    sendWsTextFrame(xmlLeave);
    delay(2000);

    client.stop();
    extern void setSpeakerLiberatedState(const String& ip_or_mac, bool liberated);
    setSpeakerLiberatedState(speakerIp, true);
    if (devId != "") setSpeakerLiberatedState(devId, true);
    Serial.printf("[GABBO 8080] Speaker '%s' setup completed.\n", devName.c_str());
    return true;
  }
};

class GabboListener {
private:
  enum WsParseState : uint8_t {
    WS_STATE_HDR0 = 0,
    WS_STATE_HDR1,
    WS_STATE_EXTLEN16_HI,
    WS_STATE_EXTLEN16_LO,
    WS_STATE_MASK,
    WS_STATE_PAYLOAD
  };

  struct SpeakerNode {
    String ip;
    WiFiClient ws;
    bool connected = false;
    unsigned long lastAttempt = 0;
    String rxBuffer;
    int lastPreset = 0;
    unsigned long lastPressTime = 0;
    uint8_t lastRawEventType = 0;
    unsigned long lastRawEventMs = 0;
    int pendingTapPreset = 0;
    unsigned long pendingTapMs = 0;
    String lastSource;
    uint8_t failedAttempts = 0;
    bool isOffline = false;
    unsigned long offlineSince = 0;

    WsParseState wsState = WS_STATE_HDR0;
    uint8_t wsOpcode = 0;
    bool wsFin = true;
    bool wsMasked = false;
    uint8_t wsMaskKey[4] = {0, 0, 0, 0};
    uint8_t wsMaskIdx = 0;
    uint16_t wsPayloadLen = 0;
    uint16_t wsPayloadRead = 0;
    String pingPayload;

    int lastVol = -1;
    bool lastMute = false;
    unsigned long lastVolMs = 0;
    bool isPlaying = false;
    unsigned long lastPlayStateMs = 0;
    unsigned long lastUserActivityMs = 0;
    unsigned long lpPressMs = 0;
    bool lpOtherEvent = false;
    unsigned long lastRxMs = 0;
    unsigned long lastPingMs = 0;
  };

  #define MAX_GABBO_NODES 12
  #define DOUBLE_TAP_WINDOW_MS 700UL
  SpeakerNode nodes[MAX_GABBO_NODES];
  int nodeCount = 0;

  void resetParserState(int idx) {
    nodes[idx].wsState = WS_STATE_HDR0;
    nodes[idx].wsOpcode = 0;
    nodes[idx].wsFin = true;
    nodes[idx].wsMasked = false;
    nodes[idx].wsMaskIdx = 0;
    nodes[idx].wsPayloadLen = 0;
    nodes[idx].wsPayloadRead = 0;
    nodes[idx].rxBuffer = "";
    nodes[idx].pingPayload = "";
  }

  void sendPong(WiFiClient& ws, const String& payload) {
    size_t len = payload.length();
    if (len > 125) len = 125;
    uint8_t mask[4] = { 0x3A, 0x7F, 0x91, 0x4B };
    ws.write((uint8_t)0x8A);
    ws.write((uint8_t)(0x80 | (uint8_t)len));
    ws.write(mask, 4);
    for (size_t i = 0; i < len; i++) {
      ws.write((uint8_t)(((uint8_t)payload[i]) ^ mask[i & 0x03]));
    }
  }

  void sendListenerText(int idx, const String& payload) {
    size_t len = payload.length();
    if (len > 1000) return;
    uint8_t buf[1012];
    size_t n = 0;
    uint8_t mask[4] = { 0x5C, 0x21, 0xE7, 0x93 };
    buf[n++] = 0x81;
    if (len < 126) { buf[n++] = (uint8_t)(0x80 | len); }
    else { buf[n++] = 0x80 | 126; buf[n++] = (uint8_t)(len >> 8); buf[n++] = (uint8_t)(len & 0xFF); }
    for (int k = 0; k < 4; k++) buf[n++] = mask[k];
    for (size_t k = 0; k < len; k++) buf[n++] = ((uint8_t)payload[k]) ^ mask[k & 3];
    nodes[idx].ws.write(buf, n);
  }

  void processGabboMessage(int i, const String& msg) {
    if (msg.length() == 0) return;
    unsigned long now = millis();
    { extern void rsOnWsMessage(const String& ip, const String& msg); rsOnWsMessage(nodes[i].ip, msg); }

    if (msg.indexOf("<nowPlayingUpdated") != -1 || msg.indexOf("<nowSelectionUpdated") != -1 ||
        msg.indexOf("<zoneUpdated") != -1 || msg.indexOf("<connectionStateUpdated") != -1) {
      extern void radarMarkDirty(const String& ip);
      radarMarkDirty(nodes[i].ip);
    }

    if (msg.indexOf("<zoneUpdated>") != -1) {
      extern void radarOnZoneUpdated(const String& ip, const String& msg);
      radarOnZoneUpdated(nodes[i].ip, msg);
    }
    nodes[i].lastRxMs = now;

    if (msg.indexOf("requestID=\"2\" msgType=\"RESPONSE\"") != -1) return;

    if (msg.indexOf("url=\"info\"") != -1 && msg.indexOf("msgType=\"RESPONSE\"") != -1) {
      extern void radarOnSpeakerInfo(const String& ip, const String& xml);
      radarOnSpeakerInfo(nodes[i].ip, msg);
      return;
    }

    if (msg.indexOf("<infoUpdated") != -1 || msg.indexOf("<presetsUpdated") != -1 ||
        msg.indexOf("<sourcesUpdated") != -1 || msg.indexOf("<connectionStateUpdated") != -1) {
      extern void onSpeakerConfigEvent(const String& ip, const String& msg);
      onSpeakerConfigEvent(nodes[i].ip, msg);
      bool needInfo = msg.indexOf("<infoUpdated") != -1 ||
                      (msg.indexOf("<connectionStateUpdated") != -1 && msg.indexOf("up=\"true\"") != -1);
      if (needInfo) {
        extern String radarMacForIp(const String& ip);
        String mac = radarMacForIp(nodes[i].ip);
        if (mac.length() >= 12) {
          sendListenerText(i, "<msg><header deviceID=\"" + mac + "\" url=\"info\" method=\"GET\"><request requestID=\"3\">"
                              "<info type=\"new\"/></request></header></msg>");
        }
      }
    }

    if (msg.indexOf("url=\"getZone\"") != -1 && msg.indexOf("msgType=\"RESPONSE\"") != -1) {
      int a = msg.indexOf("<body>");
      int b = msg.indexOf("</body>");
      if (a != -1 && b > a) {
        extern void radarApplyZoneXml(const String& reporterIp, const String& xml, bool allowShrink);
        radarApplyZoneXml(nodes[i].ip, msg.substring(a + 6, b), false);
      }
      return;
    }

    if (msg.indexOf("<userActivityUpdate") != -1) {
      nodes[i].lastUserActivityMs = now;
      extern void noteSpeakerAttentionForAlarm(const String& ip, const String& origin);
      noteSpeakerAttentionForAlarm(nodes[i].ip, "physical button");

      unsigned long gap = now - nodes[i].lpPressMs;
      if (isLongPressDetectionBlocked(nodes[i].ip)) {
        nodes[i].lpPressMs = 0;
      } else if (nodes[i].lpPressMs != 0 && !nodes[i].lpOtherEvent && gap >= 2000UL && gap <= 8000UL) {
        nodes[i].lpPressMs = 0;
        extern void onPhysicalLongPress(const String& ip);
        onPhysicalLongPress(nodes[i].ip);
      } else if (nodes[i].lpPressMs != 0 && gap < 2000UL) {

        nodes[i].lpPressMs = 0;
      } else {
        nodes[i].lpPressMs = now;
        nodes[i].lpOtherEvent = false;
      }
      return;
    }

    {
      bool benignNp = (msg.indexOf("<nowPlayingUpdated") != -1 && msg.indexOf("source=\"SPOTIFY\"") != -1 &&
                       msg.indexOf("<nowSelectionUpdated") == -1 && msg.indexOf("<volumeUpdated") == -1);
      if (!benignNp) nodes[i].lpOtherEvent = true;
    }

    if (msg.indexOf("<nowSelectionUpdated") != -1 || msg.indexOf(">PRESET_") != -1) {
      blockLongPressDetection(nodes[i].ip, 12000UL);
      extern void notePresetSelectionForZone(const String& ip);
      notePresetSelectionForZone(nodes[i].ip);
    }

    if (msg.indexOf("<volumeUpdated>") != -1 || msg.indexOf("<targetvolume>") != -1) {
      int tvStart = msg.indexOf("<targetvolume>");
      if (tvStart == -1) tvStart = msg.indexOf("<actualvolume>");
      if (tvStart != -1) {
        int tagLen = 14;
        int tvEnd = msg.indexOf("</", tvStart + tagLen);
        if (tvEnd != -1) {
          int parsedVol = msg.substring(tvStart + tagLen, tvEnd).toInt();
          if (parsedVol >= 0 && parsedVol <= 100) {
            nodes[i].lastVol = parsedVol;
            nodes[i].lastVolMs = now;
          }
        }
      }
      int muteStart = msg.indexOf("<muteenabled>");
      if (muteStart != -1) {
        int muteEnd = msg.indexOf("</muteenabled>", muteStart + 13);
        if (muteEnd != -1) {
          String mStr = msg.substring(muteStart + 13, muteEnd);
          mStr.trim();
          nodes[i].lastMute = (mStr == "true" || mStr == "1");
          nodes[i].lastVolMs = now;
        }
      }
    }

    if (msg.indexOf("<playStatus>PLAY_STATE</playStatus>") != -1) {
      nodes[i].isPlaying = true;
      nodes[i].lastPlayStateMs = now;
    } else if (msg.indexOf("<playStatus>STOP_STATE</playStatus>") != -1 ||
               msg.indexOf("<playStatus>PAUSE_STATE</playStatus>") != -1) {
      nodes[i].isPlaying = false;
    }

    if (msg.indexOf("source=\"BLUETOOTH\"") != -1 || msg.indexOf("source='BLUETOOTH'") != -1) {
      if (nodes[i].lastSource != "BLUETOOTH") {
        nodes[i].lastSource = "BLUETOOTH";
        extern void handleSpeakerSwitchedToLocalSource(const String& speakerIp);
        handleSpeakerSwitchedToLocalSource(nodes[i].ip);
      }
    } else if (msg.indexOf("source=\"AUX_INPUT\"") != -1 || msg.indexOf("source='AUX_INPUT'") != -1) {
      if (nodes[i].lastSource != "AUX_INPUT") {
        nodes[i].lastSource = "AUX_INPUT";
        extern void handleSpeakerSwitchedToLocalSource(const String& speakerIp);
        handleSpeakerSwitchedToLocalSource(nodes[i].ip);
      }
    } else if (msg.indexOf("source=\"STANDBY\"") != -1 || msg.indexOf("source='STANDBY'") != -1) {
      nodes[i].lastSource = "STANDBY";
      nodes[i].isPlaying = false;
    } else if (msg.indexOf("source=\"SPOTIFY\"") != -1 || msg.indexOf("source=\"INTERNET_RADIO\"") != -1) {
      nodes[i].lastSource = "STREAM";
    }

    int detectedPreset = 0;
    uint8_t eventType = 0;

    int nsIdx = msg.indexOf("<nowSelectionUpdated");
    if (nsIdx != -1) {
      int pIdx = msg.indexOf("<preset id=", nsIdx);
      if (pIdx != -1 && (pIdx - nsIdx) < 96) {
        char quote = msg[pIdx + 11];
        if (quote == '"' || quote == '\'') {
          int idStart = pIdx + 12;
          int idEnd = msg.indexOf(quote, idStart);
          if (idEnd != -1) {
            detectedPreset = msg.substring(idStart, idEnd).toInt();
            eventType = 1;
          }
        }
      }
    }

    if (detectedPreset == 0) {
      int kPos = msg.indexOf(">PRESET_");
      if (kPos != -1 && msg.indexOf("</key>", kPos) != -1) {
        int tagStart = msg.lastIndexOf("<key", kPos);
        if (tagStart != -1) {
          String keyTag = msg.substring(tagStart, kPos + 1);
          if (keyTag.indexOf("release") != -1) {
            char pDigit = msg[kPos + 8];
            if (pDigit >= '1' && pDigit <= '6') {
              detectedPreset = pDigit - '0';
              eventType = 2;
            }
          }
        }
      }
    }

    if (detectedPreset >= 1 && detectedPreset <= 6) {

      if (nodes[i].lastPreset == detectedPreset &&
          nodes[i].lastRawEventType != 0 &&
          nodes[i].lastRawEventType != eventType &&
          (now - nodes[i].lastRawEventMs < 250)) {
        return;
      }
      nodes[i].lastRawEventType = eventType;
      nodes[i].lastRawEventMs = now;

      extern bool isZoneEchoCandidate(const String& ip);
      bool realTouch = (nodes[i].lastUserActivityMs != 0 && (now - nodes[i].lastUserActivityMs) < 3000UL);
      if (!realTouch && isZoneEchoCandidate(nodes[i].ip)) {
        extern void addSystemLog(const String& tag, const String& msg);
        addSystemLog("PRESET", "Zone echo ignored: preset " + String(detectedPreset) + " on " + nodes[i].ip +
                     " (slave or just grouped, no physical press)");
        return;
      }
      dispatchPhysicalPreset(detectedPreset, nodes[i].ip, i);
    }
  }

  void finishWsFrame(int i) {
    uint8_t op = nodes[i].wsOpcode;
    if (op == 0x8) {
      nodes[i].ws.stop();
      nodes[i].connected = false;
      resetParserState(i);
      return;
    }
    if (op == 0x9) {
      sendPong(nodes[i].ws, nodes[i].pingPayload);
      nodes[i].pingPayload = "";
      return;
    }
    if (op == 0xA) {
      return;
    }
    if ((op == 0x1 || op == 0x0) && nodes[i].wsFin) {
      String completedMsg = nodes[i].rxBuffer;
      nodes[i].rxBuffer = "";
      nodes[i].rxBuffer.reserve(512);
      processGabboMessage(i, completedMsg);
    }
  }

public:
  void registerSpeaker(const String& ip) {
    if (ip == "" || ip == "UNKNOWN" || ip == "127.0.0.1" || ip.length() < 7) return;

    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return;
    }

    if (nodeCount < MAX_GABBO_NODES) {

      nodes[nodeCount] = SpeakerNode();
      nodes[nodeCount].ip = ip;
      nodes[nodeCount].rxBuffer.reserve(512);
      Serial.printf("[GABBO 8080] Speaker added to the listener: %s\n", ip.c_str());
      Serial.printf("[SYSTEM] Free RAM: %d KB | Largest block: %d KB\n",
                    ESP.getFreeHeap() / 1024, ESP.getMaxAllocHeap() / 1024);
      nodeCount++;
    }
  }

  void setTargetSpeaker(const String& ip) {
    registerSpeaker(ip);
  }

  void remapSpeakerIp(const String& oldIp, const String& newIp) {
    if (oldIp == "" || newIp == "" || oldIp == newIp) return;
    int oldIdx = -1;
    int newIdx = -1;
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == oldIp) oldIdx = i;
      if (nodes[i].ip == newIp) newIdx = i;
    }
    if (oldIdx != -1) {
      nodes[oldIdx].ws.stop();
      nodes[oldIdx].connected = false;
      nodes[oldIdx].lastAttempt = 0;
      resetParserState(oldIdx);
      nodes[oldIdx].lastSource = "";
      nodes[oldIdx].failedAttempts = 0;
      nodes[oldIdx].isOffline = false;
      nodes[oldIdx].offlineSince = 0;
      if (newIdx == -1) {
        nodes[oldIdx].ip = newIp;
        Serial.printf("[GABBO 8080] WebSocket listener moved from %s to new IP %s\n", oldIp.c_str(), newIp.c_str());
      } else {

        for (int j = oldIdx; j < nodeCount - 1; j++) {
          nodes[j] = nodes[j + 1];
        }
        nodeCount--;
        nodes[nodeCount] = SpeakerNode();
      }
    } else if (newIdx == -1) {
      registerSpeaker(newIp);
    }
  }

  int getSpeakerCount() const {
    return nodeCount;
  }

  String getSpeakerIp(int idx) const {
    if (idx >= 0 && idx < nodeCount) return nodes[idx].ip;
    return "";
  }

  bool getSpeakerVolumeEvent(const String& ip, int& outVol, bool& outMute, unsigned long& outVolMs) const {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip && nodes[i].lastVolMs > 0) {
        outVol = nodes[i].lastVol;
        outMute = nodes[i].lastMute;
        outVolMs = nodes[i].lastVolMs;
        return true;
      }
    }
    return false;
  }

  unsigned long getLastPlayStateMs(const String& ip) const {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return nodes[i].lastPlayStateMs;
    }
    return 0;
  }

  bool isSpeakerInPlayState(const String& ip) const {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return nodes[i].isPlaying;
    }
    return false;
  }

  bool isSpeakerConnected(const String& ip) {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return (nodes[i].connected && nodes[i].ws.connected());
    }
    return false;
  }

  String getLastSource(const String& ip) const {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return nodes[i].lastSource;
    }
    return "";
  }

  bool isSpeakerInStandby(const String& ip) const {
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].ip == ip) return (nodes[i].lastSource == "STANDBY");
    }
    return false;
  }

  void loop(const String& defaultIp = "") {
    if (nodeCount == 0 && defaultIp != "" && defaultIp != "UNKNOWN") {
      registerSpeaker(defaultIp);
    }
    if (nodeCount == 0) return;

    checkPendingTaps();

    unsigned long now = millis();

    for (int i = 0; i < nodeCount; i++) {

      if (nodes[i].isOffline && (now - nodes[i].offlineSince >= 21600000UL)) {
        Serial.printf("[GABBO 8080] Removing %s after 6 h offline.\n", nodes[i].ip.c_str());
        nodes[i].ws.stop();
        for (int j = i; j < nodeCount - 1; j++) {
          nodes[j] = nodes[j + 1];
        }
        nodeCount--;
        nodes[nodeCount] = SpeakerNode();
        i--;
        continue;
      }

      if (!nodes[i].ws.connected()) {

        if (nodes[i].connected) {
          extern void radarMarkDirty(const String& ip);
          radarMarkDirty(nodes[i].ip);
        }
        nodes[i].connected = false;
        extern bool isSpeakerConfirmedOfflineByRadar(const String& ip);
        bool radarOffline = isSpeakerConfirmedOfflineByRadar(nodes[i].ip);
        if (!radarOffline) {
          nodes[i].isOffline = false;
          nodes[i].offlineSince = 0;
          nodes[i].failedAttempts = 0;
        }
        unsigned long retryInterval = (nodes[i].isOffline && radarOffline) ? 600000UL : 8000UL;
        if (nodes[i].lastAttempt == 0 || (now - nodes[i].lastAttempt > retryInterval)) {
          nodes[i].lastAttempt = now;
          connectNode(i);
          break;
        }
        continue;
      }

      if (nodes[i].connected) {
        if (nodes[i].ws.available()) nodes[i].lastRxMs = now;
        if (nodes[i].lastRxMs == 0) nodes[i].lastRxMs = now;
        if (now - nodes[i].lastRxMs > 40000UL) {
          Serial.printf("[GABBO 8080] %s socket silent for 40 s -> reconnect\n", nodes[i].ip.c_str());
          nodes[i].ws.stop();
          nodes[i].connected = false;
          resetParserState(i);
          extern void radarMarkDirty(const String& ip);
          radarMarkDirty(nodes[i].ip);
          continue;
        }
        if (now - nodes[i].lastRxMs > 15000UL && now - nodes[i].lastPingMs > 15000UL) {
          nodes[i].lastPingMs = now;
          extern String radarMacForIp(const String& ip);
          String mac = radarMacForIp(nodes[i].ip);
          if (mac.length() >= 12) {
            sendListenerText(i, "<msg><header deviceID=\"" + mac + "\" url=\"volume\" method=\"GET\"><request requestID=\"2\">"
                                "<info type=\"new\"/></request></header></msg>");
          }
        }
      }

      while (nodes[i].ws.available()) {
        uint8_t b = (uint8_t)nodes[i].ws.read();

        switch (nodes[i].wsState) {
          case WS_STATE_HDR0: {
            nodes[i].wsFin = (b & 0x80) != 0;
            uint8_t rsv = (b & 0x70);
            uint8_t op = (b & 0x0F);

            if (rsv != 0 || (op != 0x0 && op != 0x1 && op != 0x2 && op != 0x8 && op != 0x9 && op != 0xA)) {
              Serial.printf("[GABBO 8080] WS frame out of sync on %s (hdr0=0x%02X). Reconnecting...\n", nodes[i].ip.c_str(), b);
              nodes[i].ws.stop();
              nodes[i].connected = false;
              resetParserState(i);
              break;
            }
            if (op != 0x0) {
              nodes[i].wsOpcode = op;
              if (op == 0x1) {
                nodes[i].rxBuffer = "";
              } else if (op == 0x9) {
                nodes[i].pingPayload = "";
              }
            }
            nodes[i].wsState = WS_STATE_HDR1;
            break;
          }

          case WS_STATE_HDR1: {
            nodes[i].wsMasked = (b & 0x80) != 0;
            uint8_t len7 = (b & 0x7F);
            nodes[i].wsPayloadRead = 0;
            nodes[i].wsMaskIdx = 0;

            if (len7 < 126) {
              nodes[i].wsPayloadLen = len7;
              if (nodes[i].wsPayloadLen == 0) {
                if (nodes[i].wsMasked) {
                  nodes[i].wsState = WS_STATE_MASK;
                } else {
                  finishWsFrame(i);
                  nodes[i].wsState = WS_STATE_HDR0;
                }
              } else {
                nodes[i].wsState = nodes[i].wsMasked ? WS_STATE_MASK : WS_STATE_PAYLOAD;
              }
            } else if (len7 == 126) {
              nodes[i].wsState = WS_STATE_EXTLEN16_HI;
            } else {

              Serial.printf("[GABBO 8080] Invalid 64-bit WS length from %s. Reconnecting...\n", nodes[i].ip.c_str());
              nodes[i].ws.stop();
              nodes[i].connected = false;
              resetParserState(i);
            }
            break;
          }

          case WS_STATE_EXTLEN16_HI: {
            nodes[i].wsPayloadLen = ((uint16_t)b) << 8;
            nodes[i].wsState = WS_STATE_EXTLEN16_LO;
            break;
          }

          case WS_STATE_EXTLEN16_LO: {
            nodes[i].wsPayloadLen |= (uint16_t)b;

            if (nodes[i].wsPayloadLen == 0) {
              if (nodes[i].wsMasked) {
                nodes[i].wsState = WS_STATE_MASK;
              } else {
                finishWsFrame(i);
                nodes[i].wsState = WS_STATE_HDR0;
              }
            } else {
              nodes[i].wsState = nodes[i].wsMasked ? WS_STATE_MASK : WS_STATE_PAYLOAD;
            }
            break;
          }

          case WS_STATE_MASK: {
            nodes[i].wsMaskKey[nodes[i].wsMaskIdx++] = b;
            if (nodes[i].wsMaskIdx >= 4) {
              if (nodes[i].wsPayloadLen == 0) {
                finishWsFrame(i);
                nodes[i].wsState = WS_STATE_HDR0;
              } else {
                nodes[i].wsState = WS_STATE_PAYLOAD;
              }
            }
            break;
          }

          case WS_STATE_PAYLOAD: {
            uint8_t decoded = nodes[i].wsMasked ? (b ^ nodes[i].wsMaskKey[nodes[i].wsPayloadRead & 0x03]) : b;
            nodes[i].wsPayloadRead++;

            if (nodes[i].wsOpcode == 0x1 || nodes[i].wsOpcode == 0x0) {

              if (decoded != 0x00 && nodes[i].rxBuffer.length() < 2048) {
                nodes[i].rxBuffer += (char)decoded;
              }
            } else if (nodes[i].wsOpcode == 0x9) {
              if (decoded != 0x00 && nodes[i].pingPayload.length() < 125) {
                nodes[i].pingPayload += (char)decoded;
              }
            }

            if (nodes[i].wsPayloadRead >= nodes[i].wsPayloadLen) {
              finishWsFrame(i);
              if (nodes[i].connected) {
                nodes[i].wsState = WS_STATE_HDR0;
              }
            }
            break;
          }
        }

        if (!nodes[i].connected) break;
      }
    }
  }

  void dispatchPhysicalPreset(int presetId, const String& speakerIp, int nodeIdx) {
    extern bool isDoubleTapEnabled();
    extern void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac, bool isPhysical);
    extern void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac);
    extern void triggerPresetPlayback(int presetId, String speakerIp);
    extern void registrarPresetLog(String ip, int rawP, int finalP, String tapType, String source, String title, String status);
    extern String getVirtualPreset(int num);

    unsigned long now = millis();

    extern void notePresetSelectionForZone(const String& ip);

    if (false && isDoubleTapEnabled()) {
      if (nodes[nodeIdx].pendingTapPreset == presetId && (now - nodes[nodeIdx].pendingTapMs <= DOUBLE_TAP_WINDOW_MS)) {
        nodes[nodeIdx].pendingTapPreset = 0;
        Serial.printf("\n[DOUBLE TAP] Button %d -> slot %d on %s\n", presetId, presetId * 11, speakerIp.c_str());
        executePhysicalSlot(presetId, presetId * 11, "2x Double Tap", speakerIp);
        return;
      }
      if (nodes[nodeIdx].pendingTapPreset != 0) {

        int prev = nodes[nodeIdx].pendingTapPreset;
        nodes[nodeIdx].pendingTapPreset = 0;
        executePhysicalSlot(prev, prev, "1x Simple", speakerIp);
      }
      nodes[nodeIdx].pendingTapPreset = presetId;
      nodes[nodeIdx].pendingTapMs = millis();
      notePresetSelectionForZone(speakerIp);
      Serial.printf("\n[BUTTON] Button %d on %s: waiting %lu ms for a 2nd tap\n",
                    presetId, speakerIp.c_str(), (unsigned long)DOUBLE_TAP_WINDOW_MS);
      return;
    }
    Serial.printf("\n[BUTTON] Button %d pressed on %s (single)\n", presetId, speakerIp.c_str());
    executePhysicalSlot(presetId, presetId, "1x Simple", speakerIp);
  }

  void checkPendingTaps() {
    unsigned long now = millis();
    for (int i = 0; i < nodeCount; i++) {
      if (nodes[i].pendingTapPreset != 0 && (now - nodes[i].pendingTapMs > DOUBLE_TAP_WINDOW_MS)) {
        int p = nodes[i].pendingTapPreset;
        nodes[i].pendingTapPreset = 0;
        executePhysicalSlot(p, p, "1x Simple", nodes[i].ip);
      }
    }
  }

  void executePhysicalSlot(int presetId, int targetSlot, const String& tapType, const String& speakerIp) {
    extern void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac, bool isPhysical);
    extern void registrarPresetLog(String ip, int rawP, int finalP, String tapType, String source, String title, String status);
    extern String getVirtualPreset(int num);
    extern int getPresetsMode();
    extern String getPresetBocina(String mac, int num);
    extern String getMacFromRadar(const String& ip);
    String spkMac = getMacFromRadar(speakerIp);
    String presetData = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, targetSlot) : getVirtualPreset(targetSlot);
    String src = "EMPTY", title = "Preset " + String(targetSlot);
    if (presetData.length() > 0 && presetData != "|") {
      int s1 = presetData.indexOf('|');
      if (s1 != -1) {
        src = presetData.substring(0, s1);
        String rest = presetData.substring(s1 + 1);
        int s2 = rest.indexOf('|');
        String rem = (s2 != -1) ? rest.substring(s2 + 1) : "";
        int s3 = rem.indexOf('|');
        if (s3 != -1) title = rem.substring(0, s3);
        else if (rem.length() > 0) title = rem;
      }
    }

    extern void physicalDispatchTouch(const String& ip, int slot);

    extern bool consumeLongPressSave(const String& ip, int slot);
    if (consumeLongPressSave(speakerIp, targetSlot)) {
      registrarPresetLog(speakerIp, presetId, targetSlot, tapType, "SPOTIFY", title, "SAVED (long press)");
      return;
    }
    extern void setSpeakerActivePreset(const String& ip_or_mac, int presetId);
    extern void noteCommandOrigin(const String& speakerIp, const String& origin);
    extern void notePresetSelectionForZone(const String& ip);
    extern bool speakerPresetIsNative(const String& ip, int slot);
    notePresetSelectionForZone(speakerIp);
    if (targetSlot >= 1 && targetSlot <= 6) {
      setSpeakerActivePreset(speakerIp, targetSlot);
      if (spkMac.length() >= 6) setSpeakerActivePreset(spkMac, targetSlot);
    }
    noteCommandOrigin(speakerIp, "Physical " + tapType + " (native)");
    bool nat = (targetSlot >= 1 && targetSlot <= 6) && speakerPresetIsNative(speakerIp, targetSlot);
    registrarPresetLog(speakerIp, presetId, targetSlot, tapType, src, title,
                       nat ? "NATIVE (played by the speaker itself)" : "NOT NATIVE/EMPTY (save it with a 3 s hold)");
    if (!nat) {
      extern void addSystemLog(const String& tag, const String& msg);
      addSystemLog("PRESET", "Preset " + String(targetSlot) + " on " + speakerIp +
                   " is not native or is empty: the speaker decides (the ESP32 does not trigger it)");
      return;
    }
    extern void rsOnNativePress(const String& ip, int slot);
    rsOnNativePress(speakerIp, targetSlot);
  }

private:
  void connectNode(int idx) {
    String ip = nodes[idx].ip;
    nodes[idx].ws.setTimeout(800);
    if (!nodes[idx].ws.connect(ip.c_str(), 8080, 800)) {
      nodes[idx].failedAttempts++;
      extern bool isSpeakerConfirmedOfflineByRadar(const String& ip);
      if (nodes[idx].failedAttempts >= 3 && isSpeakerConfirmedOfflineByRadar(ip) && !nodes[idx].isOffline) {
        nodes[idx].isOffline = true;
        nodes[idx].offlineSince = millis();
        Serial.printf("[GABBO 8080] %s confirmed OFFLINE by the radar. Retrying every 10 min.\n", ip.c_str());
      }
      return;
    }

    String handshake = "GET / HTTP/1.1\r\n"
                       "Host: " + ip + ":8080\r\n"
                       "Upgrade: websocket\r\n"
                       "Connection: Upgrade\r\n"
                       "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n"
                       "Sec-WebSocket-Version: 13\r\n"
                       "Sec-WebSocket-Protocol: gabbo\r\n\r\n";
    nodes[idx].ws.print(handshake);

    unsigned long start = millis();
    String resp = "";
    while (millis() - start < 1000) {
      if (nodes[idx].ws.available()) {
        char c = (char)nodes[idx].ws.read();
        resp += c;
        if (resp.indexOf("101 Switching Protocols") != -1 && resp.endsWith("\r\n\r\n")) {
          nodes[idx].connected = true;
          nodes[idx].failedAttempts = 0;
          nodes[idx].isOffline = false;
          nodes[idx].offlineSince = 0;
          resetParserState(idx);
          nodes[idx].rxBuffer.reserve(512);

          int keepAlive = 1;
          int keepIdle = 60;
          int keepInterval = 10;
          int keepCount = 3;
          nodes[idx].ws.setSocketOption(SOL_SOCKET, SO_KEEPALIVE, (const void*)&keepAlive, sizeof(keepAlive));
          nodes[idx].ws.setSocketOption(IPPROTO_TCP, TCP_KEEPIDLE, (const void*)&keepIdle, sizeof(keepIdle));
          nodes[idx].ws.setSocketOption(IPPROTO_TCP, TCP_KEEPINTVL, (const void*)&keepInterval, sizeof(keepInterval));
          nodes[idx].ws.setSocketOption(IPPROTO_TCP, TCP_KEEPCNT, (const void*)&keepCount, sizeof(keepCount));

          {
            extern String radarMacForIp(const String& ip);
            String mac = radarMacForIp(ip);
            if (mac.length() >= 12) {
              sendListenerText(idx, "<msg><header deviceID=\"" + mac + "\" url=\"getZone\" method=\"GET\"><request requestID=\"1\">"
                                    "<info type=\"new\"/></request></header></msg>");

              sendListenerText(idx, "<msg><header deviceID=\"" + mac + "\" url=\"info\" method=\"GET\"><request requestID=\"3\">"
                                    "<info type=\"new\"/></request></header></msg>");
            }
          }
          nodes[idx].lastRxMs = millis();
          nodes[idx].lastPingMs = millis();

          Serial.printf("[GABBO 8080] Listening to %s in real time (RFC6455 + TCP keepalive)\n", ip.c_str());
          Serial.printf("[SYSTEM] Free RAM: %d KB | Largest block: %d KB\n",
                        ESP.getFreeHeap() / 1024, ESP.getMaxAllocHeap() / 1024);

          extern bool isInitSyncPending();
          extern void setInitSyncPending(bool pending);

          if (isInitSyncPending()) {
            static std::vector<String> autoSyncedPresets;
            bool yaSincronizada = false;
            for (const String& s : autoSyncedPresets) {
              if (s == ip) { yaSincronizada = true; break; }
            }
            if (!yaSincronizada) {
              autoSyncedPresets.push_back(ip);
              extern bool pushAllDirectPresets(const String& speakerIp, const String& espIp, bool isInitialSync, const String& speakerMac);
              extern String getMacFromRadar(const String& ip);
              bool wasInit = isInitSyncPending();
              pushAllDirectPresets(ip, WiFi.localIP().toString(), wasInit, getMacFromRadar(ip));
              if (wasInit) {
                setInitSyncPending(false);
              }
            }
          }
          return;
        }
      }
      delay(5);
    }
    nodes[idx].ws.stop();
  }
};

extern GabboClient gabboClient;
extern GabboListener gabboListener;

#endif
