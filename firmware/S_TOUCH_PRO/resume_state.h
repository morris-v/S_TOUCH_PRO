#ifndef RESUME_STATE_H
#define RESUME_STATE_H

#include <map>
#include "mbedtls/base64.h"

#define RS_BIT_RESUME 0x01
#define RS_BIT_REVIVE 0x02
#define RS_TICK_MS          2000UL
#define RS_SAMPLE_PLAY_MS   20000UL
#define RS_SAMPLE_IDLE_MS   60000UL
#define RS_SAMPLE_WS_MS     600000UL

#define RS_PERSIST_MIN_MS   180000UL
#define RS_MAX_AGE_SEC      (7UL * 24UL * 3600UL)
#define RS_REWIND_MS        3000L
#define RS_WATCH_STEP1_MS   8000UL
#define RS_WATCH_STEP2_MS   14000UL
#define RS_WATCH_TTL_MS     40000UL
#define RS_NETPRIME_DELAY_MS 90000UL
#define RS_KIND_POWER 1
#define RS_KIND_PRESS 2

struct ResumeSnap {
  String ctx, trk, name;
  long posMs = 0;
  long durMs = 0;
  bool playing = false;
  unsigned long sampleMs = 0;
  time_t epoch = 0;
  unsigned long savedMs = 0;
  bool loaded = false;
};
struct ResumeSpk { String src; unsigned long nextSampleMs = 0; };

struct ResumeWatch { String mac; uint8_t kind = 0; int slot = 0; unsigned long t0 = 0; uint8_t step = 0; uint8_t fix = 0; unsigned long fixT0 = 0; };
struct ResumeSug { uint16_t resumeN = 0, reviveN = 0; unsigned long lastMs = 0; String why; };

static std::map<String, ResumeSnap> rsSnaps;
static std::map<String, ResumeSug> rsSugs;
static std::map<String, ResumeSpk> rsSpk;
static std::map<String, ResumeWatch> rsWatch;
static unsigned long rsNetEventMs = 0;
static String rsNetEventWhy = "";
static bool rsNetPrimePending = false;
static int rsSampleIdx = 0;

static String rsKey(const char* pfx, const String& mac) { return String(pfx) + mac; }
static bool rsMacOk(const String& mac) { return mac.length() >= 6 && mac != "UNKNOWN"; }
static int rsRadarIdx(const String& ip) {
  for (int k = 0; k < radarSpeakerCount; k++) if (radarSpeakers[k].ip == ip) return k;
  return -1;
}
static String rsName(const String& ip) {
  int k = rsRadarIdx(ip);
  return (k >= 0 && radarSpeakers[k].name.length()) ? radarSpeakers[k].name : ip;
}
static String rsJsonEsc(const String& s) {
  String o; o.reserve(s.length() + 8);
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}
static String rsB64Ctx(const String& b64in) {
  String b64 = b64in;
  while (b64.length() % 4 != 0) b64 += "=";
  unsigned char out[257]; size_t olen = 0;
  if (mbedtls_base64_decode(out, sizeof(out) - 1, &olen, (const unsigned char*)b64.c_str(), b64.length()) != 0 || olen == 0) return "";
  if (olen >= sizeof(out)) olen = sizeof(out) - 1;
  out[olen] = '\0';
  String c = String((char*)out);
  return (c.indexOf("spotify:") == 0) ? c : "";
}
static String rsTagText(const String& xml, const char* open, const char* close) {
  int a = xml.indexOf(open);
  if (a == -1) return "";
  a += strlen(open);
  int b = xml.indexOf(close, a);
  return (b == -1) ? "" : xml.substring(a, b);
}

static void rsParseNp(const String& np, String& src, String& st, String& ctx, String& trk, long& posMs, long& durMs, String& name) {
  src = ""; st = ""; ctx = ""; trk = ""; posMs = 0; durMs = 0; name = "";
  int s = np.indexOf("source=\"");
  if (s != -1) src = np.substring(s + 8, np.indexOf('"', s + 8));
  st = rsTagText(np, "<playStatus>", "</playStatus>");
  int l = np.indexOf("location=\"/playback/container/");
  if (l != -1) { l += 30; ctx = rsB64Ctx(np.substring(l, np.indexOf('"', l))); }
  trk = rsTagText(np, "<trackID>", "</trackID>");
  if (trk.indexOf("spotify:track:") != 0) trk = "";
  int tm = np.indexOf("<time ");
  if (tm != -1) {
    int tt = np.indexOf("total=\"", tm);
    int gt = np.indexOf('>', tm);
    if (tt != -1 && tt < gt) durMs = np.substring(tt + 7).toInt() * 1000L;
    if (gt != -1) posMs = np.substring(gt + 1).toInt() * 1000L;
  }
  name = rsTagText(np, "<itemName>", "</itemName>");
}
static bool rsGetNp(const String& ip, String& np) {
  HTTPClient h;
  h.setConnectTimeout(800);
  h.begin("http://" + ip + ":8090/nowPlaying");
  h.setTimeout(1200);
  int code = h.GET();
  np = (code == 200) ? h.getString() : "";
  h.end();
  return code == 200;
}

static bool rsSpeakerEligible(const String& ip) {
  extern String spot_refresh;
  if (spot_refresh == "") return false;
  int k = rsRadarIdx(ip);
  if (k < 0 || radarSpeakers[k].isSlave) return false;
  return accountGroupKey(ip) == "HOUSE";
}

static uint8_t rsFlagsAll = 0;
static bool rsFlagsAllLoaded = false;
uint8_t rsGetFlags(const String& mac) {
  (void)mac;
  if (!rsFlagsAllLoaded) {
    rsFlagsAll = preferencias.getUChar("rfAll", 0) & RS_BIT_REVIVE;
    rsFlagsAllLoaded = true;
  }
  return rsFlagsAll;
}

void rsClearAllSuggestions() { rsSugs.clear(); }

void rsSetFlag(uint8_t bit, bool on) {
  uint8_t f = rsGetFlags("");
  f = on ? (f | bit) : (f & ~bit);
  rsFlagsAll = f;
  preferencias.putUChar("rfAll", f);
  if (on) {
    for (auto& kv : rsSugs) { if (bit == RS_BIT_RESUME) kv.second.resumeN = 0; else kv.second.reviveN = 0; }
  }
  addSystemLog("CONFIG", String(bit == RS_BIT_RESUME ? "Resume where it was" : "Revive silent preset") +
               " -> " + (on ? "ON" : "OFF") + " (all speakers in the house)");
}

static ResumeSnap& rsSnap(const String& mac) {
  ResumeSnap& s = rsSnaps[mac];
  if (!s.loaded) {
    s.loaded = true;
    String v = preferencias.getString(rsKey("rs", mac).c_str(), "");

    int p[5]; int from = 0; bool ok = true;
    for (int i = 0; i < 5; i++) { p[i] = v.indexOf('\t', from); if (p[i] == -1) { ok = false; break; } from = p[i] + 1; }
    if (ok) {
      s.ctx = v.substring(0, p[0]);
      s.trk = v.substring(p[0] + 1, p[1]);
      s.posMs = v.substring(p[1] + 1, p[2]).toInt();
      s.durMs = v.substring(p[2] + 1, p[3]).toInt();
      s.epoch = (time_t)strtoul(v.substring(p[3] + 1, p[4]).c_str(), nullptr, 10);
      s.name = v.substring(p[4] + 1);
    }
  }
  return s;
}
static void rsPersist(const String& mac, ResumeSnap& s) {
  if (!rsMacOk(mac) || s.ctx.length() == 0) return;
  String v = s.ctx + "\t" + s.trk + "\t" + String(s.posMs) + "\t" + String(s.durMs) + "\t" +
             String((unsigned long)s.epoch) + "\t" + s.name.substring(0, 60);
  preferencias.putString(rsKey("rs", mac).c_str(), v);
  s.savedMs = millis();
}

static void rsSample(const String& ip, const String& np) {
  if (rsWatch.count(ip)) return;
  String mac = getMacFromRadar(ip);
  if (!rsMacOk(mac)) return;
  String src, st, ctx, trk, name; long pos, dur;
  rsParseNp(np, src, st, ctx, trk, pos, dur, name);
  if (src != "SPOTIFY" || ctx.length() == 0 || trk.length() == 0) return;
  if (st != "PLAY_STATE" && st != "PAUSE_STATE") return;
  ResumeSnap& s = rsSnap(mac);
  bool trackChanged = (trk != s.trk || ctx != s.ctx);
  bool wasPlaying = s.playing;
  s.ctx = ctx; s.trk = trk; s.posMs = pos; s.durMs = dur;
  if (name.length()) s.name = name;
  s.playing = (st == "PLAY_STATE");
  s.sampleMs = millis();
  time_t ep = time(nullptr);
  s.epoch = (ep > 1700000000) ? ep : 0;
  unsigned long since = millis() - s.savedMs;
  if ((trackChanged && (s.savedMs == 0 || since > 60000UL)) || since > RS_PERSIST_MIN_MS || (wasPlaying && !s.playing)) {
    rsPersist(mac, s);
  }
}

static void rsOnStandby(const String& ip) {
  rsWatch.erase(ip);
  String mac = getMacFromRadar(ip);
  if (!rsMacOk(mac)) return;
  ResumeSnap& s = rsSnap(mac);
  if (s.ctx.length() == 0 || s.sampleMs == 0) return;
  if (s.playing) {
    unsigned long el = millis() - s.sampleMs;
    if (el > 60000UL) el = 60000UL;
    s.posMs += (long)el;
    if (s.durMs > 0 && s.posMs > s.durMs) s.posMs = s.durMs;
    s.playing = false;
  }
  rsPersist(mac, s);
}

static void rsArmWatch(const String& ip, uint8_t kind, int slot) {
  if (!rsSpeakerEligible(ip)) return;
  String mac = getMacFromRadar(ip);
  if (!rsMacOk(mac)) return;
  auto it = rsWatch.find(ip);

  if (it != rsWatch.end() && millis() - it->second.t0 < 20000UL && (kind == RS_KIND_POWER || it->second.kind == RS_KIND_PRESS)) {
    if (kind == RS_KIND_PRESS) { it->second.kind = kind; it->second.slot = slot; }
    return;
  }
  rsSnap(mac);
  ResumeWatch w; w.mac = mac; w.kind = kind; w.slot = slot; w.t0 = millis(); w.step = 0;
  rsWatch[ip] = w;

  if (rsGetFlags(mac) & RS_BIT_REVIVE) notePresetSelectionForZone(ip);
}
void rsOnNativePress(const String& ip, int slot) { rsArmWatch(ip, RS_KIND_PRESS, slot); }

static void rsSuggest(const String& mac, bool resume, const String& why) {
  ResumeSug& s = rsSugs[mac];
  if (resume) { if (s.resumeN < 999) s.resumeN++; } else { if (s.reviveN < 999) s.reviveN++; }
  s.lastMs = millis();
  s.why = why;
}
static String rsFmtPos(long ms) {
  long s = ms / 1000;
  char b[12]; snprintf(b, sizeof(b), "%ld:%02ld", s / 60, s % 60);
  return String(b);
}

static String rsResumeUri(const ResumeSnap& s) {
  if (s.ctx.indexOf(":artist:") != -1 || s.trk.length() == 0) return s.ctx;
  long p = s.posMs - RS_REWIND_MS; if (p < 0) p = 0;
  return s.ctx + "#" + s.trk + "@" + String(p);
}

String rsUriFromNp(const String& np, long extraMs) {
  String src, st, ctx, trk, name; long pos, dur;
  rsParseNp(np, src, st, ctx, trk, pos, dur, name);
  if (src != "SPOTIFY" || ctx.length() == 0) return "";
  ResumeSnap s; s.ctx = ctx; s.trk = trk; s.posMs = pos + (extraMs > 0 ? extraMs : 0); s.durMs = dur;
  if (s.durMs > 0 && s.posMs > s.durMs) s.posMs = 0;
  return rsResumeUri(s);
}
static bool rsSnapFresh(const ResumeSnap& s) {
  if (s.ctx.length() == 0) return false;
  time_t now = time(nullptr);
  if (s.epoch > 1700000000 && now > 1700000000) return (unsigned long)(now - s.epoch) < RS_MAX_AGE_SEC;
  return true;
}

static String rsPresetCtx(const String& ip, int slot) {
  if (slot < 1 || slot > 6) return "";
  String blk = speakerPresetBlock(ip, slot, 600000UL);
  if (blk.indexOf("source=\"SPOTIFY\"") == -1) return "";
  int l = blk.indexOf("location=\"/playback/container/");
  if (l == -1) return "";
  l += 30;
  return rsB64Ctx(blk.substring(l, blk.indexOf('"', l)));
}
static String rsNetAgo() {
  if (rsNetEventMs == 0) return "";
  unsigned long m = (millis() - rsNetEventMs) / 60000UL;
  if (m > 180) return "";
  return " (network outage " + String(m) + " min ago: " + rsNetEventWhy + ")";
}

static bool rsEvalWatch(const String& ip, ResumeWatch& w) {
  unsigned long now = millis();
  if (now - w.t0 > RS_WATCH_TTL_MS) return true;

  if (lastSpotifyIntentIp == ip && lastSpotifyIntentMs > 0 && now - lastSpotifyIntentMs < 30000UL) return true;
  String np;
  if (!rsGetNp(ip, np)) return (w.step >= 1);
  String src, st, ctx, trk, name; long pos, dur;
  rsParseNp(np, src, st, ctx, trk, pos, dur, name);
  rsSpk[ip].src = src;
  if (src == "STANDBY") return true;
  uint8_t flags = rsGetFlags(w.mac);
  ResumeSnap& s = rsSnap(w.mac);
  String spk = rsName(ip);

  EsdkInfo ei;
  bool eiOk = (src == "SPOTIFY" || src == "INVALID_SOURCE") && esdkIntrospect(ip, ei, 1500UL);
  if (eiOk && ei.isPlaying && src == "SPOTIFY") {
    if (ei.currentUri.indexOf("spotify:") == 0) ctx = ei.currentUri;
    if (ei.trackId.length()) { trk = ei.trackId; pos = ei.offsetMs; }
    st = "PLAY_STATE";
  }

  if (src == "SPOTIFY" && st == "PLAY_STATE") return true;

  if (w.step == 0) { w.step = 1; return false; }

  if (w.kind == RS_KIND_POWER) { extern bool radarForeignSpotify(const String& ip); if (radarForeignSpotify(ip)) return true; }

  if (src == "SPOTIFY" && st == "PAUSE_STATE") return true;
  if (src != "SPOTIFY" && src != "INVALID_SOURCE") return true;
  String want = "";
  if (w.kind == RS_KIND_PRESS) {
    want = rsPresetCtx(ip, w.slot);
    if (want.length() == 0) return true;
  } else {
    want = (ctx.length() ? ctx : s.ctx);
  }
  String why = "preset " + (w.kind == RS_KIND_PRESS ? String(w.slot) : String("(power on)")) + " silent (" + src + "/" + st + ")" + rsNetAgo();

  if (eiOk) why += ei.received ? " [eSDK got the command but did not start]" : (ei.user.length() ? " [eSDK received no command]" : " [eSDK without session]");
  if (!(flags & RS_BIT_REVIVE)) {
    rsSuggest(w.mac, false, why);
    addSystemLog("RESUME", "💡 '" + spk + "': " + why + ". Tip: turn on 'Zombie mode' in ⚙️ > Tools");
    return true;
  }
  if (want.length() == 0) {
    addSystemLog("RESUME", "🛟 '" + spk + "': " + why + " but it is unknown what was playing (no snapshot or Spotify preset)");
    return true;
  }
  String uri = want;
  extern void noteCommandOrigin(const String& speakerIp, const String& origin);
  noteCommandOrigin(ip, "Revive silent preset");
  notePresetSelectionForZone(ip);
  enqueueSpotifyPlay(ip, uri, 0, true);
  addSystemLog("RESUME", "🛟 '" + spk + "': " + why + " -> the STPro hands the session over again and sends Play (" + uri + ")");
  extern void raiseHealthAlert(uint8_t level, const String& msg);
  raiseHealthAlert(1, "Revive: silent preset on '" + spk + "' recovered by the STPro");
  return true;
}

static void rsSetSrc(const String& ip, const String& src) {
  if (src.length() == 0) return;
  ResumeSpk& r = rsSpk[ip];
  String prev = r.src;
  r.src = src;
  if (prev.length() == 0 || prev == src) return;
  if (src == "STANDBY") { rsOnStandby(ip); return; }
  if (prev == "STANDBY") {

    extern bool isZoneEchoCandidate(const String& ip);
    if (isZoneEchoCandidate(ip)) { r.nextSampleMs = millis() + RS_SAMPLE_PLAY_MS; return; }
    rsArmWatch(ip, RS_KIND_POWER, 0);
    r.nextSampleMs = millis() + RS_SAMPLE_PLAY_MS;
  }
}

void rsOnWsMessage(const String& ip, const String& msg) {
  if (msg.indexOf("<nowPlayingUpdated") == -1) return;
  int s = msg.indexOf("source=\"");
  if (s == -1) return;
  String src = msg.substring(s + 8, msg.indexOf('"', s + 8));
  rsSetSrc(ip, src);
  if (src == "SPOTIFY" && msg.indexOf("<trackID>") != -1 && msg.indexOf("<time ") != -1) rsSample(ip, msg);
}

void rsOnNetworkEvent(const String& why) {
  rsNetEventMs = millis();
  rsNetEventWhy = why;
  rsNetPrimePending = true;
  addSystemLog("RESUME", "Network: " + why + " (if a preset stays silent, 'Revive' will catch it)");
}

void loopResumeState() {
  static unsigned long lastTick = 0;
  unsigned long now = millis();
  if (now - lastTick < RS_TICK_MS) return;
  lastTick = now;

  for (auto it = rsWatch.begin(); it != rsWatch.end(); ++it) {
    ResumeWatch& w = it->second;
    unsigned long due = w.t0 + (w.step == 0 ? RS_WATCH_STEP1_MS : RS_WATCH_STEP2_MS);
    if ((long)(now - due) < 0) continue;
    String ip = it->first;
    if (rsEvalWatch(ip, w)) {
      rsWatch.erase(ip);
      rsSpk[ip].nextSampleMs = millis() + RS_SAMPLE_PLAY_MS;
    }
    return;
  }

  if (rsNetPrimePending && now - rsNetEventMs > RS_NETPRIME_DELAY_MS) {
    rsNetPrimePending = false;
    int n = 0;
    for (int k = 0; k < radarSpeakerCount; k++) {
      String ip = radarSpeakers[k].ip;
      if (ip.length() < 7 || radarSpeakers[k].isOffline) continue;
      if (!(rsGetFlags(radarSpeakers[k].mac) & RS_BIT_REVIVE)) continue;
      if (!isSpeakerInStandby(ip) || !rsSpeakerEligible(ip)) continue;
      extern void queueZeroConfPrime(const String& ip);
      queueZeroConfPrime(ip);
      n++;
    }
    if (n > 0) addSystemLog("RESUME", "🛟 After the network outage: re-priming the Spotify session of " + String(n) + " idle speaker(s) ('Revive')");
    return;
  }

  if (radarSpeakerCount <= 0) return;
  for (int n = 0; n < radarSpeakerCount; n++) {
    rsSampleIdx = (rsSampleIdx + 1) % radarSpeakerCount;
    String ip = radarSpeakers[rsSampleIdx].ip;
    if (ip.length() < 7 || radarSpeakers[rsSampleIdx].isOffline) continue;
    ResumeSpk& r = rsSpk[ip];
    if ((long)(now - r.nextSampleMs) < 0) continue;
    if (!rsSpeakerEligible(ip)) { r.nextSampleMs = now + 600000UL; continue; }
    String np;
    if (!rsGetNp(ip, np)) { r.nextSampleMs = now + RS_SAMPLE_IDLE_MS; return; }
    String src, st, ctx, trk, name; long pos, dur;
    rsParseNp(np, src, st, ctx, trk, pos, dur, name);
    rsSetSrc(ip, src);
    rsSample(ip, np);
    bool playing = (src == "SPOTIFY" && st == "PLAY_STATE");
    r.nextSampleMs = millis() + (playing ? RS_SAMPLE_PLAY_MS : (gabboListener.isSpeakerConnected(ip) ? RS_SAMPLE_WS_MS : RS_SAMPLE_IDLE_MS));
    return;
  }
}

String rsStateJson() {
  String j = "{\"spk\":[";
  bool first = true;
  int sugTotal = 0;
  for (int k = 0; k < radarSpeakerCount; k++) {
    String ip = radarSpeakers[k].ip, mac = radarSpeakers[k].mac;
    if (ip.length() < 7 || !rsMacOk(mac)) continue;
    bool house = (accountGroupKey(ip) == "HOUSE");
    uint8_t f = rsGetFlags(mac);
    ResumeSug& sg = rsSugs[mac];
    ResumeSnap& s = rsSnap(mac);
    if (house) sugTotal += (sg.reviveN > 0 && !(f & RS_BIT_REVIVE));
    if (!first) j += ",";
    first = false;
    j += "{\"ip\":\"" + ip + "\",\"mac\":\"" + mac + "\",\"name\":\"" + rsJsonEsc(radarSpeakers[k].name) + "\"" +
         ",\"house\":" + String(house ? "true" : "false") + ",\"slave\":" + String(radarSpeakers[k].isSlave ? "true" : "false") +
         ",\"resume\":" + String((f & RS_BIT_RESUME) ? "true" : "false") + ",\"revive\":" + String((f & RS_BIT_REVIVE) ? "true" : "false") +
         ",\"rssi\":\"" + rsJsonEsc(esdkCachedRssi(ip)) + "\"" +
         ",\"sr\":" + String(sg.resumeN) + ",\"sv\":" + String(sg.reviveN) + ",\"why\":\"" + rsJsonEsc(sg.why) + "\"" +
         ",\"snap\":\"" + (s.ctx.length() ? rsJsonEsc(s.name.substring(0, 40) + " · " + rsFmtPos(s.posMs)) : String("")) + "\"}";
  }
  uint8_t fa = rsGetFlags("");
  j += "],\"sug\":" + String(sugTotal) +",\"resume\":" + String((fa & RS_BIT_RESUME) ? "true" : "false") +
       ",\"revive\":" + String((fa & RS_BIT_REVIVE) ? "true" : "false") + "}";
  return j;
}

bool rsHandleAction(const String& action) {
  if (action == "resume_state") { serverApp.send(200, "application/json", rsStateJson()); return true; }
  if (action == "set_resume_flag") {
    String k = serverApp.arg("k");
    bool on = (serverApp.arg("val") == "1");
    if (k != "revive") { serverApp.send(400, "text/plain", "ERROR"); return true; }
    rsSetFlag(RS_BIT_REVIVE, on);
    serverApp.send(200, "text/plain", "OK");
    return true;
  }
  if (action == "resume_dismiss") {
    String mac = serverApp.arg("mac"); mac.replace(":", ""); mac.toUpperCase();
    if (mac.length() == 0) rsSugs.clear(); else rsSugs.erase(mac);
    serverApp.send(200, "text/plain", "OK");
    return true;
  }
  return false;
}

#endif
