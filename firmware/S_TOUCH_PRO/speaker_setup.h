#ifndef SPEAKER_SETUP_H
#define SPEAKER_SETUP_H

#include <WiFi.h>
#include <WiFiUdp.h>
#include <HTTPClient.h>
#include <vector>

extern String wifi_ssid;
extern String wifi_pass;
extern void addSystemLog(const String& tag, const String& msg);

struct SpkSetupState {
  bool pending = false;
  bool running = false;
  String apSsid, newName, lang = "4";
  String step = "";
  int result = 0;
  String devId, lanIp;
  unsigned long lanAt = 0;
  uint8_t lanStage = 0;
  unsigned long lanT0 = 0;
};
SpkSetupState spkSetup;

bool spkSetupRecentFor(const String& ip, const String& mac) {
  if (spkSetup.lanT0 == 0 || millis() - spkSetup.lanT0 > 900000UL) return false;
  String m = mac; m.replace(":", ""); m.toUpperCase();
  return (spkSetup.devId.length() && m == spkSetup.devId) || (spkSetup.lanIp.length() && ip == spkSetup.lanIp);
}

static void spkStep(const String& s) {
  spkSetup.step = s;
  Serial.println("[SETUP] " + s);
  addSystemLog("SETUP", s);
}

class SetupWs {
public:
  WiFiClient c;
  String devId;
  int reqId = 100;
  bool open(const String& ip) {
    c.setTimeout(4000);
    if (!c.connect(ip.c_str(), 8080, 5000)) return false;
    c.print("GET / HTTP/1.1\r\nHost: " + ip + ":8080\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
            "Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Protocol: gabbo\r\n\r\n");
    String r; unsigned long t = millis();
    while (millis() - t < 4000) {
      while (c.available()) { r += (char)c.read(); if (r.endsWith("\r\n\r\n")) return r.indexOf(" 101") != -1; }
      delay(5);
    }
    return false;
  }
  void sendText(const String& p) {
    size_t len = p.length();
    uint8_t mask[4] = { 0x12, 0x34, 0x56, 0x78 };
    std::vector<uint8_t> b; b.reserve(len + 8);
    b.push_back(0x81);
    if (len < 126) b.push_back(0x80 | len);
    else { b.push_back(0x80 | 126); b.push_back(len >> 8); b.push_back(len & 0xFF); }
    for (int k = 0; k < 4; k++) b.push_back(mask[k]);
    for (size_t k = 0; k < len; k++) b.push_back(((uint8_t)p[k]) ^ mask[k & 3]);
    c.write(b.data(), b.size());
  }

  String readFrame(unsigned long ms) {
    unsigned long t = millis();
    auto rd = [&](uint8_t& out) -> bool {
      while (!c.available()) { if (millis() - t > ms || !c.connected()) return false; delay(2); }
      out = c.read(); return true;
    };
    uint8_t h0, h1;
    if (!rd(h0) || !rd(h1)) return "";
    uint32_t len = h1 & 0x7F;
    if (len == 126) { uint8_t a, b2; if (!rd(a) || !rd(b2)) return ""; len = (a << 8) | b2; }
    else if (len == 127) { for (int k = 0; k < 8; k++) { uint8_t x; if (!rd(x)) return ""; } return ""; }
    bool masked = h1 & 0x80; uint8_t m[4] = {0, 0, 0, 0};
    if (masked) for (int k = 0; k < 4; k++) if (!rd(m[k])) return "";
    String s; s.reserve(len < 4096 ? len : 4096);
    for (uint32_t k = 0; k < len; k++) { uint8_t x; if (!rd(x)) return ""; x ^= m[k & 3]; if (x && s.length() < 6000) s += (char)x; }
    if ((h0 & 0x0F) == 0x9) return " ";
    return s;
  }

  String request(const String& url, const String& method, const String& body, unsigned long waitMs) {
    int id = ++reqId;
    sendText("<msg><header deviceID=\"" + devId + "\" url=\"" + url + "\" method=\"" + method + "\"><request requestID=\"" +
             String(id) + "\"><info type=\"new\"/></request></header>" + (body.length() ? "<body>" + body + "</body>" : String("")) + "</msg>");
    unsigned long t = millis();
    String tag = "requestID=\"" + String(id) + "\"";
    while (millis() - t < waitMs) {
      String f = readFrame(waitMs - (millis() - t));
      if (f.length() == 0) { if (!c.connected()) break; continue; }
      if (f.indexOf(tag) != -1) return f;
    }
    return "";
  }
  void close() { c.stop(); }
};

static String xmlEsc(const String& in) {
  String s = in; s.replace("&", "&amp;"); s.replace("<", "&lt;"); s.replace(">", "&gt;"); s.replace("\"", "&quot;"); s.replace("'", "&apos;");
  return s;
}

String speakerSetupScanJson() {
  int n = WiFi.scanNetworks(false, false);
  String j = "[";
  bool first = true;
  for (int i = 0; i < n; i++) {
    String s = WiFi.SSID(i);
    if (!s.startsWith("Bose ")) continue;
    if (!first) j += ","; first = false;
    j += "{\"ssid\":\"" + s + "\",\"rssi\":" + String(WiFi.RSSI(i)) + "}";
  }
  WiFi.scanDelete();
  return j + "]";
}

static bool spkBackHome() {
  WiFi.setAutoReconnect(true);
  WiFi.disconnect(false);
  delay(200);
  WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 30000UL) delay(250);
  if (WiFi.status() != WL_CONNECTED) return false;
  extern String mdns_name;
  MDNS.end();
  MDNS.begin(mdns_name.c_str());
  return true;
}

void runSpeakerApSetup() {
  spkSetup.pending = false;
  spkSetup.running = true;
  spkSetup.result = 0;
  spkSetup.devId = ""; spkSetup.lanIp = "";
  String err = "";
  String homeIp = WiFi.localIP().toString();

  int apCh = 0; uint8_t apBssid[6]; bool haveBssid = false; String apEnc = "?";
  {
    int n = WiFi.scanNetworks(false, false);
    for (int i = 0; i < n; i++) {
      if (WiFi.SSID(i) != spkSetup.apSsid) continue;
      apCh = WiFi.channel(i);
      memcpy(apBssid, WiFi.BSSID(i), 6); haveBssid = true;
      wifi_auth_mode_t m = WiFi.encryptionType(i);
      apEnc = (m == WIFI_AUTH_OPEN) ? "abierta" : ("cifrada tipo " + String((int)m));
      break;
    }
    WiFi.scanDelete();
  }
  spkStep("Leaving the home network (" + homeIp + ") and joining '" + spkSetup.apSsid + "' (channel " + String(apCh) + ", " + apEnc + ")");
  WiFi.setAutoReconnect(false);
  WiFi.disconnect(false);
  delay(500);
  if (haveBssid) WiFi.begin(spkSetup.apSsid.c_str(), NULL, apCh, apBssid, true);
  else WiFi.begin(spkSetup.apSsid.c_str());
  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 40000UL) delay(250);
  SetupWs ws;
  if (WiFi.status() != WL_CONNECTED) err = "could not join the speaker network (status " + String((int)WiFi.status()) + ", " + apEnc + ")";
  String gw = WiFi.gatewayIP().toString();
  if (err == "") {
    spkStep("On the speaker network (speaker at " + gw + ", ESP " + WiFi.localIP().toString() + ")");
    String info;
    for (int k = 0; k < 6 && info == ""; k++) {
      HTTPClient h; h.setConnectTimeout(3000); h.setTimeout(5000);
      h.begin("http://" + gw + ":8090/info");
      if (h.GET() == 200) info = h.getString();
      h.end();
      if (info == "") delay(2000);
    }
    int a = info.indexOf("deviceID=\"");
    if (a != -1) spkSetup.devId = info.substring(a + 10, info.indexOf('"', a + 10));
    if (spkSetup.devId == "") err = "the speaker did not answer /info at " + gw;
  }
  if (err == "") {
    HTTPClient h; h.setConnectTimeout(3000); h.setTimeout(5000);
    h.begin("http://" + gw + ":8090/capabilities");
    String cap = (h.GET() == 200) ? h.getString() : "";
    h.end();
    if (cap.indexOf("<dualMode>true</dualMode>") == -1) err = "model without dualMode (form-based setup not supported yet)";
  }
  if (err == "" && !ws.open(gw)) err = "could not open the speaker socket 8080";
  if (err == "") {
    ws.devId = spkSetup.devId;
    spkStep("Socket open with " + spkSetup.devId + ": SETUP_START");
    ws.request("setup", "POST", "<setupState state=\"SETUP_START\" />", 10000);
    spkStep("Idioma " + spkSetup.lang);
    ws.request("language", "POST", "<sysLanguage>" + spkSetup.lang + "</sysLanguage>", 10000);

    String sec = "";
    for (int k = 0; k < 3 && sec == ""; k++) {
      spkStep("Speaker is scanning for networks (attempt " + String(k + 1) + ")");
      String r = ws.request("performWirelessSiteSurvey", "GET", "<PerformWirelessSiteSurvey timeout=\"" + String(8 + k) + "\" />", 25000);
      int p = r.indexOf("ssid=\"" + xmlEsc(wifi_ssid) + "\"");
      if (p != -1) {
        int ts = r.indexOf("<type>", p), te = r.indexOf("</type>", ts);
        if (ts != -1 && te != -1) sec = r.substring(ts + 6, te);
        else sec = "wpa_or_wpa2";
      }
    }
    if (sec == "") { sec = "wpa_or_wpa2"; spkStep("The speaker did not see '" + wifi_ssid + "' in its scan; trying anyway (wpa_or_wpa2)"); }
    spkStep("Sending network '" + wifi_ssid + "' (" + sec + ") to the speaker; this can take up to 90 s");
    String prof = "<AddWirelessProfile timeout=\"90\"><profile ssid=\"" + xmlEsc(wifi_ssid) + "\" ";
    if (sec != "none") prof += "password=\"" + xmlEsc(wifi_pass) + "\" securityType=\"" + xmlEsc(sec) + "\" ";
    prof += "></profile></AddWirelessProfile>";
    String r = ws.request("addWirelessProfile", "POST", prof, 95000);
    int e1 = r.indexOf("<error>");
    if (r == "") err = "the speaker did not answer after the network was sent (AUTHENTICATION_TIMEOUT)";
    else if (e1 != -1) err = "the speaker rejected the network: " + r.substring(e1 + 7, r.indexOf("</error>", e1));
  }
  if (err == "") {

    unsigned long t2 = millis();
    while (millis() - t2 < 60000UL && spkSetup.lanIp == "") {
      String r = ws.request("info", "GET", "", 8000);
      int a = r.indexOf("<ipAddress>");
      while (a != -1) {
        String ip = r.substring(a + 11, r.indexOf("</ipAddress>", a));
        if (ip.length() >= 7 && ip != gw && !ip.startsWith("192.168.1.") && !ip.startsWith("192.0.2.")) { spkSetup.lanIp = ip; break; }
        a = r.indexOf("<ipAddress>", a + 11);
      }
      if (spkSetup.lanIp == "") delay(4000);
    }
    spkStep("Network accepted" + (spkSetup.lanIp.length() ? (": the speaker will use IP " + spkSetup.lanIp) : String(" (IP not reported yet)")) + ". SETUP_WIFI_LEAVE");
    ws.request("setup", "POST", "<setupState state=\"SETUP_WIFI_LEAVE\" />", 15000);
  }
  ws.close();
  bool home = spkBackHome();
  if (!home) { delay(3000); home = spkBackHome(); }
  if (err != "") {
    spkSetup.result = -1;
    spkStep("❌ " + err + (home ? ". The STPro is back on the home network." : ". The STPro could NOT rejoin the home network (the supervisor keeps trying)."));
    spkSetup.running = false;
    return;
  }
  spkStep(String(home ? "✅ STPro back on the home network (" + WiFi.localIP().toString() + ")" : "⚠️ STPro not on the home network yet") +
          ". Looking for speaker " + spkSetup.devId + " on the network...");
  spkSetup.lanStage = 1; spkSetup.lanT0 = millis(); spkSetup.lanAt = millis() + 5000UL;
}

void loopSpeakerSetupLan() {
  if (spkSetup.lanStage == 0 || (long)(millis() - spkSetup.lanAt) < 0) return;
  if (WiFi.status() != WL_CONNECTED) { spkSetup.lanAt = millis() + 3000UL; return; }
  if (spkSetup.lanStage == 1) {
    String ip = spkSetup.lanIp;
    bool ok = false;
    if (ip.length() >= 7) {
      HTTPClient h; h.setConnectTimeout(1500); h.setTimeout(2500);
      h.begin("http://" + ip + ":8090/info");
      ok = (h.GET() == 200 && h.getString().indexOf(spkSetup.devId) != -1);
      h.end();
    }
    if (!ok) {
      extern String discoverSpeakerIpByMac(const String& targetMac);
      String f = discoverSpeakerIpByMac(spkSetup.devId);
      if (f.length() >= 7) { ip = f; ok = true; }
    }
    if (!ok) {
      if (millis() - spkSetup.lanT0 > 180000UL) {
        spkSetup.result = -1; spkSetup.running = false; spkSetup.lanStage = 0;
        spkStep("❌ The speaker did not appear on the home network within 3 min (wrong password? check its light)");
        return;
      }
      spkSetup.lanAt = millis() + 8000UL;
      return;
    }
    spkSetup.lanIp = ip;
    extern void registerRadarSpeaker(const String& ip, const String& name, const String& mac);
    registerRadarSpeaker(ip, "", spkSetup.devId);
    if (spkSetup.newName.length()) {

      int c = -1;
      for (int k = 0; k < 3 && c != 200; k++) {
        if (k) delay(3000);
        HTTPClient h; h.setConnectTimeout(2000); h.setTimeout(8000);
        h.begin("http://" + ip + ":8090/name");
        h.addHeader("Content-Type", "text/xml");
        c = h.POST("<name>" + xmlEsc(spkSetup.newName) + "</name>");
        h.end();
      }
      spkStep("Speaker found at " + ip + ". Name '" + spkSetup.newName + "' -> " + (c == 200 ? "OK" : ("HTTP " + String(c))));
    } else spkStep("Speaker found at " + ip);
    spkSetup.lanStage = 2; spkSetup.lanAt = millis() + 2000UL;
    return;
  }
  if (spkSetup.lanStage == 2) {
    extern void queueMiniBosePrepare(const String& ip);
    queueMiniBosePrepare(spkSetup.lanIp);
    spkStep("Preparing " + spkSetup.lanIp + ": speaker account + point it to the STPro (it reboots for ~1-2 min; presets come back automatically)");
    spkSetup.result = 1; spkSetup.running = false; spkSetup.lanStage = 0;
  }
}

String speakerSetupStatusJson() {
  String s = spkSetup.step; s.replace("\\", "\\\\"); s.replace("\"", "\\\"");
  return "{\"running\":" + String((spkSetup.running || spkSetup.pending || spkSetup.lanStage) ? "true" : "false") +
         ",\"result\":" + String(spkSetup.result) + ",\"step\":\"" + s + "\",\"ip\":\"" + spkSetup.lanIp +
         "\",\"dev\":\"" + spkSetup.devId + "\"}";
}

bool spkSetupHandleAction(const String& action) {
  if (action == "setup_scan") { serverApp.send(200, "application/json", speakerSetupScanJson()); return true; }
  if (action == "setup_status") { serverApp.send(200, "application/json", speakerSetupStatusJson()); return true; }
  if (action == "setup_start") {
    String ap = serverApp.arg("ap");
    if (!ap.startsWith("Bose ")) { serverApp.send(400, "text/plain", "ERROR: not a speaker setup network"); return true; }
    if (spkSetup.running || spkSetup.pending || spkSetup.lanStage) { serverApp.send(409, "text/plain", "ERROR: a setup is already running"); return true; }
    if (wifi_ssid.length() == 0) { serverApp.send(400, "text/plain", "ERROR: the STPro has no home network saved"); return true; }
    spkSetup.apSsid = ap;
    spkSetup.newName = serverApp.arg("name"); spkSetup.newName.trim();
    spkSetup.lang = serverApp.hasArg("lang") ? serverApp.arg("lang") : String("4");
    spkSetup.result = 0;
    spkSetup.step = "Queued: the STPro leaves the home network in 2 s";
    spkSetup.pending = true;
    spkSetup.lanAt = millis() + 2000UL;
    serverApp.send(200, "text/plain", "OK");
    addSystemLog("SETUP", "Set up new speaker '" + ap + "'" + (spkSetup.newName.length() ? (" as '" + spkSetup.newName + "'") : String("")));
    return true;
  }
  return false;
}

void speakerSetupTick() {
  if (spkSetup.pending && (long)(millis() - spkSetup.lanAt) >= 0) runSpeakerApSetup();
}

static WiFiUDP ssdpBg;
static bool ssdpBgOpen = false;
static unsigned long ssdpBgLastSend = 0;
static std::vector<String> ssdpBgQueue;

// A device that does not answer /info may still be booting: retry after 5 s, 15 s and 60 s, then every 10 min.
// A device that answers but is not a SoundTouch speaker is asked again only after 10 min.
struct SsdpTried { String ip; unsigned long at; uint8_t fails; };
static SsdpTried ssdpBgTried[10];

static SsdpTried* ssdpBgFindTried(const String& ip) {
  for (auto& t : ssdpBgTried) if (t.ip == ip) return &t;
  return nullptr;
}
static bool ssdpBgRecentlyTried(const String& ip, unsigned long now) {
  SsdpTried* t = ssdpBgFindTried(ip);
  if (!t) return false;
  unsigned long wait = (t->fails <= 1) ? 5000UL : (t->fails == 2) ? 15000UL : (t->fails == 3) ? 60000UL : 600000UL;
  return now - t->at < wait;
}
static void ssdpBgNoteTry(const String& ip, unsigned long now, bool longWait) {
  SsdpTried* t = ssdpBgFindTried(ip);
  if (!t) {
    t = &ssdpBgTried[0];
    for (auto& c : ssdpBgTried) {
      if (c.ip.length() == 0) { t = &c; break; }
      if (now - c.at > now - t->at) t = &c;
    }
    t->ip = ip; t->fails = 0;
  }
  t->at = now;
  if (longWait) t->fails = 4;
  else if (t->fails < 4) t->fails++;
}

// Short search burst when the WebApp is opened or comes back: 4 requests, 1.2 s apart (Wi-Fi may drop multicast).
// It only schedules them; loopSsdpDiscovery() sends them and reads the answers.
static uint8_t ssdpBurstLeft = 0;
void ssdpKickDiscovery() {
  static unsigned long lastKick = 0;
  unsigned long now = millis();
  if (lastKick != 0 && now - lastKick < 8000UL) return;
  lastKick = now;
  ssdpBurstLeft = 4;
}

void loopSsdpDiscovery() {
  if (spkSetup.running || spkSetup.pending || WiFi.status() != WL_CONNECTED) return;
  unsigned long now = millis();
  if (!ssdpBgOpen) { ssdpBgOpen = ssdpBg.begin(1902); if (!ssdpBgOpen) return; }

  extern volatile unsigned long lastWebActivityTime;
  unsigned long every = (now - lastWebActivityTime < 30000UL) ? 20000UL : 60000UL;
  if (ssdpBurstLeft > 0) every = 1200UL;
  if (ssdpBgLastSend == 0 || now - ssdpBgLastSend >= every) {
    ssdpBgLastSend = now;
    if (ssdpBurstLeft > 0) ssdpBurstLeft--;
    ssdpBg.beginPacket(IPAddress(239, 255, 255, 250), 1900);
    ssdpBg.print("M-SEARCH * HTTP/1.1\r\nHost: 239.255.255.250:1900\r\nMan: \"ssdp:discover\"\r\nMX: 1\r\n"
                 "ST: urn:schemas-upnp-org:device:MediaRenderer:1\r\n\r\n");
    ssdpBg.endPacket();
  }

  for (int n = 0; n < 8; n++) {
    int sz = ssdpBg.parsePacket();
    if (!sz) break;
    String ip = ssdpBg.remoteIP().toString();
    ssdpBg.flush();
    if (ip == WiFi.localIP().toString()) continue;
    bool known = false;
    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].ip == ip) { // still without its name = ask it too
        known = !radarSpeakers[i].isOffline && radarSpeakers[i].name.length() && radarSpeakers[i].name != "Bose SoundTouch";
        break;
      }
    }
    if (known || ssdpBgRecentlyTried(ip, now)) continue;
    bool q = false;
    for (const String& s : ssdpBgQueue) if (s == ip) { q = true; break; }
    if (!q && ssdpBgQueue.size() < 8) ssdpBgQueue.push_back(ip);
  }

  if (ssdpBgQueue.empty()) return;
  String ip = ssdpBgQueue.front();
  ssdpBgQueue.erase(ssdpBgQueue.begin());
  HTTPClient h; h.setConnectTimeout(1000); h.setTimeout(1500);
  h.begin("http://" + ip + ":8090/info");
  int c = h.GET();
  String info = (c == 200) ? h.getString() : String("");
  h.end();
  int a = info.indexOf("deviceID=\"");
  if (a == -1) {
    ssdpBgNoteTry(ip, now, c > 0);
    return;
  }
  if (SsdpTried* t = ssdpBgFindTried(ip)) { t->ip = ""; t->fails = 0; }
  String mac = info.substring(a + 10, info.indexOf('"', a + 10));
  String name = "";
  int n1 = info.indexOf("<name>"), n2 = info.indexOf("</name>");
  if (n1 != -1 && n2 > n1) name = info.substring(n1 + 6, n2);
  if (name.length() == 0 || name == "Bose SoundTouch") ssdpBgNoteTry(ip, now, true); // that is its real name: do not keep asking
  registerRadarSpeaker(ip, name, mac);
  addSystemLog("RADAR", "🔎 Speaker found on the network (SSDP): '" + name + "' " + ip);
}

#endif
