#ifndef BOSE_NATIVE_PRESETS_H
#define BOSE_NATIVE_PRESETS_H

#include <map>
#include "mbedtls/base64.h"

bool isBoseNativeMode() { return STPRO_BOSE_ONLY; }

struct NativeSpkCache {
  String acct;
  unsigned long acctMs = 0;
  bool acctOk = false;
  String presetsXml;
  unsigned long presetsMs = 0;
  bool presetsOk = false;
};
static std::map<String, NativeSpkCache> nativeSpkCache;
#define NATIVE_ACCT_TTL_MS    600000UL
#define NATIVE_PRESETS_TTL_MS 300000UL

void invalidateSpeakerPresetsCache(const String& ip) {
  auto it = nativeSpkCache.find(ip);
  if (it != nativeSpkCache.end()) it->second.presetsOk = false;
}

void invalidateSpeakerAccountCache(const String& ip) {
  auto it = nativeSpkCache.find(ip);
  if (it != nativeSpkCache.end()) it->second.acctOk = false;
}

String speakerSpotifyAccount(const String& ip, bool fresh = false) {
  if (ip.length() < 7) return "";
  NativeSpkCache& c = nativeSpkCache[ip];
  if (!fresh && c.acctOk && millis() - c.acctMs < NATIVE_ACCT_TTL_MS) return c.acct;
  extern bool isSpeakerConfirmedOfflineByRadar(const String& ip);
  if (isSpeakerConfirmedOfflineByRadar(ip)) return c.acctOk ? c.acct : "";
  HTTPClient h;
  h.setConnectTimeout(1000);
  h.begin("http://" + ip + ":8090/sources");
  h.setTimeout(1500);
  int code = h.GET();
  String xml = (code == 200) ? h.getString() : "";
  h.end();
  if (code != 200) return c.acctOk ? c.acct : "";
  String acct = "";
  int p = 0;
  while ((p = xml.indexOf("<sourceItem", p)) != -1) {
    int e = xml.indexOf('>', p);
    if (e == -1) break;
    String tag = xml.substring(p, e);
    p = e;
    if (tag.indexOf("source=\"SPOTIFY\"") == -1 || tag.indexOf("status=\"READY\"") == -1) continue;
    int a = tag.indexOf("sourceAccount=\"");
    if (a == -1) continue;
    a += 15;
    String v = tag.substring(a, tag.indexOf('"', a));
    if (v.length() == 0 || v.endsWith("UserName")) continue;
    acct = v;
    break;
  }
  c.acct = acct; c.acctMs = millis(); c.acctOk = true;
  return acct;
}

String accountGroupKey(const String& ip) {
  extern int compararCuentaBocina(const String& speakerActiveUser);
  String a = speakerSpotifyAccount(ip);
  if (a.length() > 0 && compararCuentaBocina(a) == 0) return a;
  return "HOUSE";
}

String speakerPresetsXml(const String& ip, unsigned long maxAgeMs = NATIVE_PRESETS_TTL_MS) {
  NativeSpkCache& c = nativeSpkCache[ip];
  if (c.presetsOk && millis() - c.presetsMs < maxAgeMs) return c.presetsXml;
  HTTPClient h;
  h.begin("http://" + ip + ":8090/presets");
  h.setTimeout(1500);
  int code = h.GET();
  String xml = (code == 200) ? h.getString() : "";
  h.end();
  if (code == 200) { c.presetsXml = xml; c.presetsMs = millis(); c.presetsOk = true; return xml; }
  return "";
}

String speakerPresetBlock(const String& ip, int slot, unsigned long maxAgeMs = NATIVE_PRESETS_TTL_MS) {
  String px = speakerPresetsXml(ip, maxAgeMs);
  int a = px.indexOf("<preset id=\"" + String(slot) + "\"");
  if (a == -1) return "";
  int b = px.indexOf("</preset>", a);
  return (b == -1) ? "" : px.substring(a, b);
}

bool speakerPresetIsNative(const String& ip, int slot) {
  String blk = speakerPresetBlock(ip, slot);
  if (blk.length() == 0) return false;
  return blk.indexOf("/preset/" + String(slot) + ".mp3") == -1 && blk.indexOf("/preset/") == -1;
}

String nativeSpotifyLocation(const String& uri) {
  if (uri.startsWith("/playback/container/")) return uri;
  if (!uri.startsWith("spotify:")) return "";
  unsigned char out[400]; size_t olen = 0;
  if (mbedtls_base64_encode(out, sizeof(out) - 1, &olen, (const unsigned char*)uri.c_str(), uri.length()) != 0) return "";
  out[olen] = '\0';
  String b = String((char*)out);
  while (b.endsWith("=")) b.remove(b.length() - 1);
  return "/playback/container/" + b;
}

bool pushNativePresetItem(const String& ip, int slot, const String& src, const String& uri, const String& name,
                          const String& img, bool chime) {
  if (slot < 1 || slot > 6 || ip.length() < 7) return false;
  String ci = "";
  String why = "";
  if (src == "SPOTIFY") {
    String loc = nativeSpotifyLocation(uri);
    String acct = speakerSpotifyAccount(ip);
    if (loc.length() && acct.length()) {
      ci = "<ContentItem source=\"SPOTIFY\" type=\"tracklisturl\" location=\"" + escapeXml(loc) +
           "\" sourceAccount=\"" + escapeXml(acct) + "\" isPresetable=\"true\"><itemName>" + escapeXml(name) + "</itemName></ContentItem>";
    } else {
      why = (acct.length() == 0) ? "speaker without its own Spotify" : "URI cannot be converted";
    }
  } else if (uri.startsWith("http://") || uri.startsWith("https://")) {
    String loc = stationTriggerUrl(uri, name, img);
    ci = "<ContentItem source=\"LOCAL_INTERNET_RADIO\" type=\"stationurl\" location=\"" + escapeXml(loc) +
         "\" sourceAccount=\"\" isPresetable=\"true\"><itemName>" + escapeXml(name) + "</itemName></ContentItem>";
  } else {
    why = "fuente " + src;
  }
  invalidateSpeakerPresetsCache(ip);
  if (ci.length() == 0) {

    addSystemLog("PRESET", "Native mode: preset " + String(slot) + " on " + ip + " NOT written (" + why + ")");
    return false;
  }
  unsigned long nowSec = millis() / 1000 + 1710000000;
  String xml = "<preset id=\"" + String(slot) + "\" createdOn=\"" + String(nowSec) + "\" updatedOn=\"" + String(nowSec) + "\">" + ci + "</preset>";
  HTTPClient h;
  h.begin("http://" + ip + ":8090/storePreset");
  h.addHeader("Content-Type", "text/xml");
  h.setTimeout(3000);
  notePresetPush(ip);
  int code = h.POST(xml);
  String resp = (code > 0) ? h.getString() : "";
  h.end();
  notePresetPush(ip);
  bool ok = (code == 200 && resp.indexOf("<error") == -1);
  addSystemLog("PRESET", "Modo Bose: preset " + String(slot) + " NATIVO '" + name + "' (" + src + ") -> " + ip +
               (ok ? " OK" : (" FAILED (HTTP " + String(code) + ")")));
  if (ok && chime) {
    HTTPClient hb;
    hb.begin("http://" + ip + ":8090/playNotification");
    hb.setTimeout(1500);
    hb.GET();
    hb.end();
  }
  return ok;
}

static std::vector<String> nativeResyncIps;
void noteNativeResync(const String& ip) {
  for (auto& s : nativeResyncIps) if (s == ip) return;
  nativeResyncIps.push_back(ip);
}
void loopNativeResync() {
  static unsigned long lastMs = 0;
  if (nativeResyncIps.empty() || millis() - lastMs < 30000UL) return;
  lastMs = millis();
  String ip = nativeResyncIps.front();
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].ip != ip) continue;
    if (radarSpeakers[k].isOffline || !isSpeakerInStandby(ip)) return;
    break;
  }
  nativeResyncIps.erase(nativeResyncIps.begin());
  addSystemLog("PRESET", "Native mode: " + ip + " is back online -> restoring its native presets");
  String res = migrateSpeakerToNative(ip);

  static std::map<String, uint8_t> resyncTries;
  bool failed = (res.indexOf("\"ok\":false") != -1 || res.indexOf("\"error\"") != -1);
  if (failed && resyncTries[ip] < 5) {
    resyncTries[ip]++;
    addSystemLog("PRESET", "Native mode: incomplete restore on " + ip + " -> retry " + String(resyncTries[ip]) + "/5");
    noteNativeResync(ip);
  } else {
    resyncTries.erase(ip);
  }
}

void storePresetBoseGroup(const String& originIp, int slot, const String& location, const String& name,
                          const String& source, int vol, String img, bool imgSet, bool chimeOnOrigin, bool skipOrigin) {
  extern void guardarPresetBocina(String mac, int num, String val, String src, int vol);
  extern void guardarVirtualPreset(int num, String uriAndName, String source, int volume);
  extern bool borrarPresetBocina(String mac, int num);
  extern String getPresetImageUrl(const String& mac, int slot);
  extern void setPresetImageUrl(const String& mac, int slot, const String& url);
  String originMac = getMacFromRadar(originIp);
  if (!imgSet && source != "SPOTIFY") { img = getPresetImageUrl(originMac, slot); imgSet = true; }
  if (source == "SPOTIFY") { img = ""; imgSet = true; }
  String gk = accountGroupKey(originIp);
  bool house = (gk == "HOUSE");
  String val = location + "|" + name;
  if (house) {
    guardarVirtualPreset(slot, val, source, vol);
    if (imgSet) setPresetImageUrl("", slot, img);
  }
  int pushed = 0, members = 0;
  bool originSeen = false;
  for (int k = 0; k < radarSpeakerCount; k++) {
    String ip = radarSpeakers[k].ip;
    if (ip.length() < 7) continue;
    bool isOrigin = (ip == originIp);
    if (!isOrigin && radarSpeakers[k].isOffline) { noteNativeResync(ip); continue; }
    if (accountGroupKey(ip) != gk) continue;
    members++;
    if (isOrigin) originSeen = true;
    String mac = radarSpeakers[k].mac;
    bool macOk = (mac.length() >= 6 && mac != "UNKNOWN");
    if (house) {
      if (macOk) { borrarPresetBocina(mac, slot); setPresetImageUrl(mac, slot, ""); }
    } else if (macOk) {
      guardarPresetBocina(mac, slot, val, source, vol);
      if (imgSet) setPresetImageUrl(mac, slot, img);
    }
    if (slot >= 1 && slot <= 6 && !(skipOrigin && isOrigin)) {
      if (pushNativePresetItem(ip, slot, source, location, name, img, chimeOnOrigin && isOrigin)) pushed++;
      else noteNativeResync(ip);
      delay(150);
    }
  }
  if (!originSeen && !house && originMac.length() >= 6) guardarPresetBocina(originMac, slot, val, source, vol);
  addSystemLog("PRESET", "Native mode: preset " + String(slot) + " = '" + name + "' (" + source + ") for account " +
               (house ? String("of the house") : ("'" + gk.substring(0, 8) + "…'")) + ": " + String(members) +
               " speaker(s), " + String(pushed) + " written natively" + (skipOrigin ? " (the one that saved it already had it)" : ""));
}

bool deletePresetBoseGroup(const String& originIp, int slot) {
  extern bool borrarVirtualPreset(int num);
  extern bool borrarPresetBocina(String mac, int num);
  String gk = accountGroupKey(originIp);
  bool ok = true;
  if (gk == "HOUSE") ok = borrarVirtualPreset(slot);
  for (int k = 0; k < radarSpeakerCount; k++) {
    String mac = radarSpeakers[k].mac;
    if (radarSpeakers[k].ip.length() < 7 || mac.length() < 6 || mac == "UNKNOWN") continue;
    if (accountGroupKey(radarSpeakers[k].ip) != gk) continue;
    borrarPresetBocina(mac, slot);
  }
  return ok;
}

bool boseSelectPresetHttp(const String& ip, int slot, int* codeOut = nullptr) {

  extern void blockLongPressDetection(const String& ip, unsigned long ms);
  blockLongPressDetection(ip, 30000UL);
  HTTPClient h;
  h.begin("http://" + ip + ":8090/selectPreset");
  h.addHeader("Content-Type", "text/xml");
  h.setTimeout(2500);
  int code = h.POST("<selectPreset id=\"" + String(slot) + "\"/>");
  String resp = (code > 0) ? h.getString() : "";
  h.end();
  if (codeOut) *codeOut = code;
  return code == 200 && resp.indexOf("<error") == -1;
}

int nativePresetSlotForLocation(const String& ip, const String& location) {
  if (ip.length() < 7 || location.length() < 8) return 0;
  String px = speakerPresetsXml(ip, 60000UL);
  String needle = "location=\"" + escapeXml(location) + "\"";
  String needleRaw = "location=\"" + location + "\"";
  for (int s = 1; s <= 6; s++) {
    int a = px.indexOf("<preset id=\"" + String(s) + "\"");
    if (a == -1) continue;
    int b = px.indexOf("</preset>", a);
    if (b == -1) continue;
    String blk = px.substring(a, b);
    if (blk.indexOf(needle) != -1 || blk.indexOf(needleRaw) != -1) return s;
  }
  return 0;
}

bool boseNativePressPreset(const String& ip, int slot) {
  if (slot < 1 || slot > 6 || ip.length() < 7) return false;
  if (speakerPresetBlock(ip, slot, 60000UL).length() == 0) return false;
  int sc = 0;
  if (boseSelectPresetHttp(ip, slot, &sc)) {
    setSpeakerActivePreset(ip, slot);
    String mac = getMacFromRadar(ip);
    if (mac.length() >= 6) setSpeakerActivePreset(mac, slot);
    extern void rsOnNativePress(const String& ip, int slot);
    rsOnNativePress(ip, slot);
    addSystemLog("PRESET", "selectPreset " + String(slot) + " -> " + ip + " OK (the speaker plays its native preset)");
    return true;
  }
  int kc1 = 0, kc2 = 0;
  sendSpeakerKeyPressRelease(ip, "PRESET_" + String(slot), kc1, kc2, 80);
  bool ok = (kc1 == 200);
  addSystemLog("PRESET", "selectPreset " + String(slot) + " on " + ip + " not accepted (HTTP " + String(sc) + "): fallback key PRESET_N");
  if (ok) {
    setSpeakerActivePreset(ip, slot);
    String mac = getMacFromRadar(ip);
    if (mac.length() >= 6) setSpeakerActivePreset(mac, slot);
    extern void rsOnNativePress(const String& ip, int slot);
    rsOnNativePress(ip, slot);
  }
  addSystemLog("PRESET", "Native mode: WebApp preset " + String(slot) + " -> key PRESET_" + String(slot) + " on " + ip +
               " (the speaker plays its preset) -> " + String(kc1) + "/" + String(kc2));
  return ok;
}

String migrateSpeakerToNative(const String& ip) {
  extern String getPresetBocina(String mac, int num);
  extern String getVirtualPreset(int num);
  extern void parsePresetFields(const String& saved, String& src, String& uri, String& name);
  extern String getPresetImageUrl(const String& mac, int slot);
  String np = "";
  {
    HTTPClient h;
    h.begin("http://" + ip + ":8090/nowPlaying");
    h.setTimeout(1500);
    if (h.GET() == 200) np = h.getString();
    h.end();
  }
  if (np.length() == 0) return "{\"ok\":false,\"msg\":\"" + String("Speaker not responding") + "\"}";
  if (np.indexOf("source=\"STANDBY\"") == -1)
    return "{\"ok\":false,\"msg\":\"" + String("Turn the speaker off (STANDBY) and try again") + "\"}";
  String mac = getMacFromRadar(ip);
  String acct = speakerSpotifyAccount(ip, true);
  speakerPresetsXml(ip, 0);
  String res = "";
  int okN = 0, nat = 0;
  for (int s = 1; s <= 6; s++) {
    String saved = (mac.length() >= 6) ? getPresetBocina(mac, s) : getVirtualPreset(s);
    String src, uri, name;
    parsePresetFields(saved, src, uri, name);
    String st;
    if (uri.length() == 0 || uri.indexOf("/preset/") != -1) {
      st = "empty";
    } else {
      if (name.length() == 0) name = "Preset " + String(s);

      String blk = speakerPresetBlock(ip, s, 600000UL);
      String want = (src == "SPOTIFY") ? nativeSpotifyLocation(uri) : stationTriggerUrl(uri, name, getPresetImageUrl(mac, s));
      bool same = blk.length() && want.length() && blk.indexOf("location=\"" + escapeXml(want) + "\"") != -1 &&
                  blk.indexOf("<itemName>" + escapeXml(name) + "</itemName>") != -1 &&
                  (src != "SPOTIFY" || blk.indexOf("sourceAccount=\"" + acct + "\"") != -1);
      if (same) { nat++; if (s > 1) res += ","; res += "\"" + String(s) + "\":\"igual\""; continue; }
      bool ok = pushNativePresetItem(ip, s, src, uri, name, getPresetImageUrl(mac, s), false);
      if (ok) okN++;
      bool isNat = ok && speakerPresetIsNative(ip, s);
      if (isNat) nat++;
      st = ok ? (isNat ? "nativo" : "trampa") : "error";
      delay(200);
    }
    if (s > 1) res += ",";
    res += "\"" + String(s) + "\":\"" + st + "\"";
  }
  if (okN > 0) {
    HTTPClient hb;
    hb.begin("http://" + ip + ":8090/playNotification");
    hb.setTimeout(1500);
    hb.GET();
    hb.end();
  }
  addSystemLog("PRESET", "Native mode: migration to native presets on " + ip + ": " + String(nat) + " native, " + String(okN) + " written");
  return "{\"ok\":true,\"native\":" + String(nat) + ",\"slots\":{" + res + "}}";
}

void adoptBoseAccountFromSpeakers(const String& exceptIp) {
  extern String bose_account_id;
  extern Preferences preferencias;
  if (bose_account_id != "1234567") return;
  std::map<String, int> votes;
  for (int k = 0; k < radarSpeakerCount; k++) {
    String ip = radarSpeakers[k].ip;
    if (ip.length() < 7 || ip == exceptIp || radarSpeakers[k].isOffline) continue;
    HTTPClient h;
    h.begin("http://" + ip + ":8090/info");
    h.setTimeout(1500);
    String s = (h.GET() == 200) ? h.getString() : "";
    h.end();
    int a = s.indexOf("<margeAccountUUID>");
    if (a == -1) continue;
    a += 18;
    String acc = s.substring(a, s.indexOf('<', a));
    acc.trim();
    if (acc.length() >= 4 && acc != "1234567") votes[acc]++;
  }
  String best = ""; int bestN = 0;
  for (auto& v : votes) if (v.second > bestN) { best = v.first; bestN = v.second; }
  if (best.length() == 0) return;
  bose_account_id = best;
  preferencias.putString("b_acc", best);
  addSystemLog("CLOUD", "Speaker account: the STPro adopts account " + best + " (already used by " + String(bestN) +
               " speaker(s)); speakers prepared from now on will use the same account");
}

int deduceActivePresetFromLocation(const String& ip, String loc) {
  if (loc.length() < 8) return 0;
  auto it = nativeSpkCache.find(ip);
  if (it == nativeSpkCache.end() || !it->second.presetsOk) return 0;
  const String& px = it->second.presetsXml;
  int at = px.indexOf("location=\"" + loc + "\"");
  if (at == -1) return 0;
  int p = px.lastIndexOf("<preset id=\"", at);
  if (p == -1) return 0;
  return px.substring(p + 12).toInt();
}

#endif
