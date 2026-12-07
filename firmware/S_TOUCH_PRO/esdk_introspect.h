#ifndef ESDK_INTROSPECT_H
#define ESDK_INTROSPECT_H

#include <map>

struct EsdkInfo {
  bool ok = false;
  String state, user, currentUri, trackId;
  long totalMs = 0, offsetMs = 0;
  bool isPlaying = false, received = false, shuffle = false, seek = false, resumeOk = false;
  unsigned long ms = 0;
};
static std::map<String, EsdkInfo> esdkCache;
struct EsdkAvail { int avail = -1; String reason; unsigned long ms = 0; };
static std::map<String, EsdkAvail> esdkAvailCache;
struct EsdkRssi { String txt; unsigned long ms = 0; };
static std::map<String, EsdkRssi> esdkRssiCache;

static String esdkAttr(const String& xml, int tagPos, const char* name) {
  if (tagPos < 0) return "";
  int end = xml.indexOf('>', tagPos);
  if (end == -1) end = xml.length();
  String key = String(" ") + name + "=\"";
  int a = xml.indexOf(key, tagPos);
  if (a == -1 || a > end) return "";
  a += key.length();
  int b = xml.indexOf('"', a);
  return (b == -1 || b > end) ? "" : xml.substring(a, b);
}

static long esdkToMs(const String& v, long totalRaw) {
  long n = v.toInt();
  return (totalRaw > 20000L) ? n : n * 1000L;
}

bool esdkIntrospect(const String& ip, EsdkInfo& out, unsigned long maxAgeMs = 3000UL) {
  if (ip.length() < 7) return false;
  auto it = esdkCache.find(ip);
  if (it != esdkCache.end() && it->second.ms && millis() - it->second.ms < maxAgeMs) { out = it->second; return out.ok; }
  EsdkInfo e;
  e.ms = millis();
  String acct = speakerSpotifyAccount(ip);
  if (acct.length() == 0) { esdkCache[ip] = e; out = e; return false; }
  HTTPClient h;
  h.setConnectTimeout(800);
  h.begin("http://" + ip + ":8090/introspect");
  h.addHeader("Content-Type", "text/xml");
  h.setTimeout(1500);
  int code = h.POST("<introspect source=\"SPOTIFY\" sourceAccount=\"" + escapeXml(acct) + "\"/>");
  String x = (code == 200) ? h.getString() : "";
  h.end();
  int r = x.indexOf("<spotifyAccountIntrospectResponse");
  if (r != -1) {
    e.ok = true;
    e.state = esdkAttr(x, r, "state");
    e.user = esdkAttr(x, r, "user");
    e.currentUri = esdkAttr(x, r, "currentUri");
    e.isPlaying = (esdkAttr(x, r, "isPlaying") == "true");
    e.received = (esdkAttr(x, r, "receivedPlaybackRequest") == "true");
    e.shuffle = (esdkAttr(x, r, "shuffleMode") == "ON");
    int n = x.indexOf("<nowPlaying", r);
    if (n != -1) {
      e.trackId = esdkAttr(x, n, "trackID");
      String tt = esdkAttr(x, n, "timetotal"), to = esdkAttr(x, n, "timeOffset");
      long totRaw = tt.toInt();
      e.totalMs = esdkToMs(tt, totRaw);
      e.offsetMs = esdkToMs(to, totRaw);
      e.seek = (esdkAttr(x, n, "seekSupported") == "true");
      e.resumeOk = (esdkAttr(x, n, "resumeSupported") == "true");
    }
    if (e.trackId.indexOf("spotify:track:") != 0) e.trackId = "";
  }
  esdkCache[ip] = e;
  out = e;
  return e.ok;
}

int esdkSpotifyAvailable(const String& ip, String* reason = nullptr, unsigned long maxAgeMs = 60000UL) {
  EsdkAvail& c = esdkAvailCache[ip];
  if (c.ms == 0 || millis() - c.ms >= maxAgeMs) {
    HTTPClient h;
    h.setConnectTimeout(800);
    h.begin("http://" + ip + ":8090/serviceAvailability");
    h.setTimeout(1500);
    int code = h.GET();
    String x = (code == 200) ? h.getString() : "";
    h.end();
    c.ms = millis();
    c.avail = -1; c.reason = "";
    int s = x.indexOf("type=\"SPOTIFY\"");
    if (s != -1) {
      int t = x.lastIndexOf('<', s);
      c.avail = (esdkAttr(x, t, "isAvailable") == "true") ? 1 : 0;
      c.reason = esdkAttr(x, t, "reason");
    }
  }
  if (reason) *reason = c.reason;
  return c.avail;
}

String esdkSpeakerRssi(const String& ip, unsigned long maxAgeMs = 300000UL) {
  if (ip.length() < 7) return "";
  EsdkRssi& c = esdkRssiCache[ip];
  if (c.ms && millis() - c.ms < maxAgeMs) return c.txt;
  HTTPClient h;
  h.setConnectTimeout(800);
  h.begin("http://" + ip + ":8090/netStats");
  h.setTimeout(1500);
  int code = h.GET();
  String x = (code == 200) ? h.getString() : "";
  h.end();
  c.ms = millis();
  int a = x.indexOf("<rssi>");
  if (a != -1) { a += 6; int b = x.indexOf("</rssi>", a); c.txt = (b != -1) ? x.substring(a, b) : ""; }
  else if (code == 200) c.txt = "";
  return c.txt;
}
String esdkCachedRssi(const String& ip) { auto it = esdkRssiCache.find(ip); return it == esdkRssiCache.end() ? "" : it->second.txt; }

String esdkNowPlayingTags(const String& ip, const String& npXml) {
  (void)npXml;
  esdkSpeakerRssi(ip);
  return "";
}
String esdkNowPlayingTagsFull(const String& ip, const String& npXml) {
  String t = "";
  String rs = esdkSpeakerRssi(ip);
  if (rs.length()) t += "<spkRssi>" + escapeXml(rs) + "</spkRssi>";
  if (npXml.indexOf("source=\"SPOTIFY\"") != -1) {
    EsdkInfo e;
    if (esdkIntrospect(ip, e, 2500UL)) {
      int av = esdkSpotifyAvailable(ip);
      t += "<esdk state=\"" + escapeXml(e.state) + "\" playing=\"" + String(e.isPlaying ? "true" : "false") +
           "\" offset=\"" + String(e.offsetMs / 1000) + "\" total=\"" + String(e.totalMs / 1000) +
           "\" shuffle=\"" + String(e.shuffle ? "true" : "false") + "\" avail=\"" + String(av == 0 ? "false" : "true") +
           "\" uri=\"" + escapeXml(e.currentUri) + "\"/>";
    }
  }
  return t;
}

String esdkZombieWhy(const String& ip, int* kindOut = nullptr) {
  if (kindOut) *kindOut = 0;
  String reason;
  int av = esdkSpotifyAvailable(ip, &reason, 30000UL);
  if (av == 0) { if (kindOut) *kindOut = 3; return "Speaker Spotify module NOT available" + (reason.length() ? (" (" + reason + ")") : String("")); }
  EsdkInfo e;
  if (esdkIntrospect(ip, e, 30000UL) && e.user.length() == 0) { if (kindOut) *kindOut = 1; return "empty eSDK session (introspect without user)"; }
  return "";
}

static std::map<String, uint8_t> esdkAvailFails;
static std::map<String, unsigned long> esdkLastSugMs;
void loopEsdkHealth() {
  static unsigned long last = 0;
  static int idx = 0;
  if (millis() - last < 90000UL || radarSpeakerCount <= 0) return;
  last = millis();
  extern volatile unsigned long lastWebActivityTime;
  for (int n = 0; n < radarSpeakerCount; n++) {
    idx = (idx + 1) % radarSpeakerCount;
    String ip = radarSpeakers[idx].ip;
    if (ip.length() < 7 || radarSpeakers[idx].isOffline || radarSpeakers[idx].isSlave) continue;
    esdkSpeakerRssi(ip);
    if (accountGroupKey(ip) != "HOUSE") continue;
    int kind = 0;
    String why = esdkZombieWhy(ip, &kind);
    esdkSpeakerRssi(ip);
    if (kind == 3) { if (esdkAvailFails[ip] < 250) esdkAvailFails[ip]++; } else esdkAvailFails[ip] = 0;
    if (why.length() == 0) return;
    String spk = radarSpeakers[idx].name.length() ? radarSpeakers[idx].name : ip;
    unsigned long& ls = esdkLastSugMs[ip];
    if (ls && millis() - ls < 3600000UL) return;
    ls = millis();
    addSystemLog("ESDK", "'" + spk + "': " + why + (kind == 3 ? (" x" + String(esdkAvailFails[ip])) : String("")) + " (notice only)");
    return;
  }
}

#endif
