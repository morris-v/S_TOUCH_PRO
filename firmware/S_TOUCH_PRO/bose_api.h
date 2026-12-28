#ifndef BOSE_API_H
#define BOSE_API_H

#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <WiFiUdp.h>
#include <vector>
#include <map>
#include <base64.h>
#include <mbedtls/base64.h>

#include "bose_nvram_17000.h"
#include "gabbo_ws_8080.h"
#include "bose_direct_presets.h"
#include "spotify.h"

extern WebServer serverApp;
extern String wifi_ssid;
extern String wifi_pass;
extern String mdns_name;
extern String spot_client;
extern String spot_secret;
extern String spot_refresh;
extern String spot_access;
extern String spot_user;
extern String spot_uid;

static std::map<String, String> radarLastSpUser;
bool radarForeignSpotify(const String& ip) {
  auto it = radarLastSpUser.find(ip);
  if (it == radarLastSpUser.end() || it->second.length() == 0 || spot_uid.length() == 0) return false;
  return !it->second.equalsIgnoreCase(spot_uid);
}
extern String bose_account_id;
extern String getVirtualPreset(int num);
extern void guardarVirtualPreset(int num, String uriAndName, String source, int volume);
extern void setDoubleTapEnabled(bool enabled);
extern bool isDoubleTapEnabled();
extern String getPresetLogsJson();
extern void guardarConfig(String n_ssid, String n_pass, String n_mdns, String n_client, String n_secret, String n_account, String n_lang);
extern void initMemoria();
extern volatile bool forceHighLoadIndicator;
extern void registrarActividadWeb();

std::vector<String> bocinas_conocidas;
String last_known_mac = "UNKNOWN";
String last_known_name = "Bose Speaker";
extern String last_known_ip;
volatile unsigned long lastUserCommandTime = 0;
volatile unsigned long lastManualZoneChangeTime = 0;

static String lastSpotifyIntentIp = "";
static String lastSpotifyIntentUri = "";
static int lastSpotifyIntentVol = 0;
static unsigned long lastSpotifyIntentMs = 0;

std::map<String, unsigned long> speakerSleepTargets;

struct AlarmAutoOffInfo {
  unsigned long firedMs;
  int minutes;
};
std::map<String, AlarmAutoOffInfo> alarmAutoOffArmed;
#define ALARM_AUTOOFF_ATTENTION_GRACE_MS 60000UL
#define ALARM_AUTOOFF_STANDBY_GRACE_MS  180000UL

void armAlarmAutoOff(const String& ip, int minutes) {
  if (ip.length() < 7) return;
  if (minutes <= 0) {
    addSystemLog("ALARM", "Auto-off disabled for the alarm on " + ip + " (Never)");
    return;
  }
  if (speakerSleepTargets.find(ip) != speakerSleepTargets.end() &&
      alarmAutoOffArmed.find(ip) == alarmAutoOffArmed.end()) {
    long remain = (long)(speakerSleepTargets[ip] - millis()) / 60000L;
    addSystemLog("ALARM", "A manual sleep timer was already set on " + ip + " (~" + String(remain) +
                 " min): keeping it, no alarm auto-off");
    return;
  }
  unsigned long n = millis();
  speakerSleepTargets[ip] = n + ((unsigned long)minutes * 60000UL);
  alarmAutoOffArmed[ip] = { n, minutes };
  addSystemLog("ALARM", "Alarm auto-off armed on " + ip + ": " + String(minutes) + " min if nobody touches it");
}

bool isAlarmAutoOffArmed(const String& ip) {
  return alarmAutoOffArmed.find(ip) != alarmAutoOffArmed.end();
}

void noteSpeakerAttentionForAlarm(const String& ip, const String& origin) {
  auto it = alarmAutoOffArmed.find(ip);
  if (it == alarmAutoOffArmed.end()) return;
  unsigned long elapsed = millis() - it->second.firedMs;
  if (elapsed < ALARM_AUTOOFF_ATTENTION_GRACE_MS) return;
  alarmAutoOffArmed.erase(it);
  speakerSleepTargets.erase(ip);
  addSystemLog("ALARM", "Alarm on " + ip + " handled (" + origin + ") after " + String(elapsed / 60000UL) +
               " min: auto-off cancelled");
}

void clearAlarmAutoOffMark(const String& ip) {
  alarmAutoOffArmed.erase(ip);
}

GabboClient gabboClient;
GabboListener gabboListener;

void loopGabboWs() {
  gabboListener.loop(last_known_ip);
}

bool dissolveZoneOnSpeaker(const String& ip);

struct CachedSpeakerState {
  bool safeVolChecked = false;
  String ip;
  String mac;
  String name;
  String source;
  String state;
  String track;
  String masterMac;
  bool isMaster;
  bool isSlave;
  String slaves;
  unsigned long lastSeen;
  String lastSource;
  String activeUser;
  uint8_t failedPolls;
  bool isOffline;
  unsigned long failSinceMs = 0;
  unsigned long offlineSince;
  unsigned long offlineTryMs = 0;
  unsigned long lastPrimeAttempt;
  unsigned long lastRejoinAttempt;
  unsigned long lastInvalidHealMs;
  unsigned long slaveSinceMs;
  bool psOverridden;
  unsigned long lastActiveMs;
  uint8_t zcFails;
  unsigned long lastZcCheckMs;
  unsigned long lastZcRebootMs;
  int activePreset;
  uint8_t invalidStreak;
  bool invalidFromLocal;
  unsigned long evtDirtyMs;
  unsigned long lastPollMs;
};

#define MAX_RADAR_SPEAKERS 12
CachedSpeakerState radarSpeakers[MAX_RADAR_SPEAKERS];
int radarSpeakerCount = 0;
unsigned long lastRadarPoll = 0;
int radarPollIndex = 0;

std::map<String, unsigned long> zoneJoinMsByIp;
#define ZONE_ECHO_WINDOW_MS 20000UL
void noteZoneJoin(const String& ip) {
  if (ip.length() >= 7) zoneJoinMsByIp[ip] = millis();
}

static String csvRemoveItem(const String& csv, const String& item) {
  String out = "";
  int p = 0;
  while (p < (int)csv.length()) {
    int c = csv.indexOf(',', p);
    String it = (c == -1) ? csv.substring(p) : csv.substring(p, c);
    it.trim();
    if (it.length() && it != item) { if (out.length()) out += ","; out += it; }
    if (c == -1) break;
    p = c + 1;
  }
  return out;
}
static int radarIdxByIp(const String& ip) {
  for (int k = 0; k < radarSpeakerCount; k++) if (radarSpeakers[k].ip == ip) return k;
  return -1;
}
static int radarIdxByMac(const String& mac) {
  if (mac.length() < 6) return -1;
  for (int k = 0; k < radarSpeakerCount; k++) if (radarSpeakers[k].mac == mac) return k;
  return -1;
}
String radarMacForIp(const String& ip) {
  int k = radarIdxByIp(ip);
  return (k >= 0 && radarSpeakers[k].mac != "UNKNOWN") ? radarSpeakers[k].mac : String("");
}
static void radarFreeSlave(int k) {
  if (k < 0) return;
  radarSpeakers[k].isSlave = false;
  radarSpeakers[k].masterMac = "";
}
void radarApplyZoneXml(const String& reporterIp, const String& xml, bool allowShrink) {
  int r = radarIdxByIp(reporterIp);
  if (r < 0) return;
  String mMac = "";
  int mIdx = xml.indexOf("master=\"");
  if (mIdx != -1) {
    int mEnd = xml.indexOf('"', mIdx + 8);
    if (mEnd != -1) mMac = xml.substring(mIdx + 8, mEnd);
  }
  mMac.replace(":", ""); mMac.toUpperCase();
  String repMac = radarSpeakers[r].mac;

  if (mMac.length() == 0) {

    if (radarSpeakers[r].isMaster) {
      if (!allowShrink) return;
      String sl = radarSpeakers[r].slaves;
      int p = 0;
      while (p < (int)sl.length()) {
        int c = sl.indexOf(',', p);
        String sm = (c == -1) ? sl.substring(p) : sl.substring(p, c);
        sm.trim();
        int k = radarIdxByMac(sm);
        if (k >= 0 && radarSpeakers[k].masterMac == repMac) radarFreeSlave(k);
        if (c == -1) break;
        p = c + 1;
      }
      radarSpeakers[r].isMaster = false;
      radarSpeakers[r].slaves = "";
      radarSpeakers[r].masterMac = "";
    } else if (radarSpeakers[r].isSlave) {
      int m = radarIdxByMac(radarSpeakers[r].masterMac);
      if (m >= 0 && radarSpeakers[m].isMaster) {
        if (!allowShrink) return;
        String sl = csvRemoveItem(radarSpeakers[m].slaves, repMac);
        radarSpeakers[m].slaves = sl;
        if (sl.length() == 0) { radarSpeakers[m].isMaster = false; radarSpeakers[m].masterMac = ""; }
      }
      radarFreeSlave(r);
    }
    return;
  }

  String members[8];
  int mc = 0;
  int sIdx = 0;
  while ((sIdx = xml.indexOf("<member", sIdx)) != -1 && mc < 8) {
    int ct = xml.indexOf('>', sIdx);
    int et = xml.indexOf("</member>", ct);
    if (ct == -1 || et == -1) break;
    String mm = xml.substring(ct + 1, et);
    mm.replace(":", ""); mm.trim(); mm.toUpperCase();
    members[mc++] = mm;
    sIdx = et + 9;
  }

  int m = radarIdxByMac(mMac);
  if (repMac == mMac) {

    String newSl = "";
    for (int j = 0; j < mc; j++) {
      if (members[j] == mMac) continue;
      if (newSl.length()) newSl += ",";
      newSl += members[j];
      int k = radarIdxByMac(members[j]);
      if (k >= 0) {
        radarSpeakers[k].isSlave = true;
        radarSpeakers[k].isMaster = false;
        radarSpeakers[k].masterMac = mMac;
        radarSpeakers[k].slaves = "";
      }
    }
    String oldSl = radarSpeakers[r].isMaster ? radarSpeakers[r].slaves : String("");

    int p = 0;
    while (p < (int)oldSl.length()) {
      int c = oldSl.indexOf(',', p);
      String sm = (c == -1) ? oldSl.substring(p) : oldSl.substring(p, c);
      sm.trim();
      if (sm.length() && newSl.indexOf(sm) == -1) {
        if (allowShrink) {
          int k = radarIdxByMac(sm);
          if (k >= 0 && radarSpeakers[k].masterMac == mMac) radarFreeSlave(k);
        } else {
          if (newSl.length()) newSl += ",";
          newSl += sm;
        }
      }
      if (c == -1) break;
      p = c + 1;
    }
    if (newSl.length() == 0) {
      radarSpeakers[r].isMaster = false;
      radarSpeakers[r].masterMac = "";
      radarSpeakers[r].slaves = "";
    } else {
      radarSpeakers[r].isMaster = true;
      radarSpeakers[r].isSlave = false;
      radarSpeakers[r].masterMac = mMac;
      radarSpeakers[r].slaves = newSl;
    }
  } else {

    radarSpeakers[r].isSlave = true;
    radarSpeakers[r].isMaster = false;
    radarSpeakers[r].masterMac = mMac;
    radarSpeakers[r].slaves = "";
    if (m >= 0 && repMac.length() >= 6) {
      radarSpeakers[m].isMaster = true;
      radarSpeakers[m].isSlave = false;
      radarSpeakers[m].masterMac = mMac;
      if (radarSpeakers[m].slaves.indexOf(repMac) == -1) {
        if (radarSpeakers[m].slaves.length()) radarSpeakers[m].slaves += ",";
        radarSpeakers[m].slaves += repMac;
      }
    }
  }
}

void releaseOrphanSlave(const String& slaveIp, const String& slaveMac, const String& masterIp, const String& masterMac) {
  if (slaveIp.length() < 7 || slaveMac.length() < 6) return;
  HTTPClient h;
  h.begin("http://" + slaveIp + ":8090/getZone");
  h.setTimeout(1000);
  String z = (h.GET() == 200) ? h.getString() : String("");
  h.end();
  String zu = z; zu.replace(":", ""); zu.toUpperCase();
  if (zu.indexOf("MASTER=\"" + masterMac + "\"") == -1) return;
  HTTPClient p;
  p.begin("http://" + slaveIp + ":8090/removeZoneSlave");
  p.setTimeout(1200);
  p.addHeader("Content-Type", "text/xml");
  int c = p.POST("<zone master=\"" + masterMac + "\" senderIPAddress=\"" + masterIp + "\" senderIsMaster=\"true\"><member ipaddress=\"" +
                 slaveIp + "\">" + slaveMac + "</member></zone>");
  p.end();
  extern void addSystemLog(const String& tag, const String& msg);
  addSystemLog("ZONE", "Slave " + slaveIp + " was still in the zone of " + masterIp + " after clearZone -> released directly (HTTP " + String(c) + ")");
}

void radarMarkDirty(const String& ip) {
  int k = radarIdxByIp(ip);
  if (k < 0) return;
  unsigned long n = millis();
  radarSpeakers[k].evtDirtyMs = n ? n : 1;
}

void radarOnSpeakerInfo(const String& ip, const String& xml) {
  int k = radarIdxByIp(ip);
  if (k < 0) return;
  int n0 = xml.indexOf("<name>");
  if (n0 != -1) {
    int n1 = xml.indexOf("</name>", n0 + 6);
    if (n1 != -1) {
      String nm = xml.substring(n0 + 6, n1);
      nm.trim();
      if (nm.length() > 0 && nm != radarSpeakers[k].name) {
        extern void addSystemLog(const String& tag, const String& msg);
        if (radarSpeakers[k].name.length() > 0 && radarSpeakers[k].name != "Bose SoundTouch")
          addSystemLog("RADAR", "Speaker " + ip + " was renamed: '" + radarSpeakers[k].name + "' -> '" + nm + "'");
        radarSpeakers[k].name = nm;
      }
    }
  }
  if (radarSpeakers[k].mac.length() < 6 || radarSpeakers[k].mac == "UNKNOWN") {
    int d0 = xml.indexOf("<info deviceID=\"");
    if (d0 != -1) {
      int d1 = xml.indexOf('"', d0 + 16);
      if (d1 != -1) { String m = xml.substring(d0 + 16, d1); m.replace(":", ""); m.toUpperCase(); radarSpeakers[k].mac = m; }
    }
  }
}

void onSpeakerConfigEvent(const String& ip, const String& msg) {
  if (msg.indexOf("<presetsUpdated") != -1) {
    extern void invalidateSpeakerPresetsCache(const String& ip);
    extern unsigned long presetsRev;
    invalidateSpeakerPresetsCache(ip);
    presetsRev++;
  }
  if (msg.indexOf("<sourcesUpdated") != -1) {
    extern void invalidateSpeakerAccountCache(const String& ip);
    invalidateSpeakerAccountCache(ip);
  }
}

void radarOnZoneUpdated(const String& ip, const String& msg) {
  int a = msg.indexOf("<zoneUpdated>");
  int b = msg.indexOf("</zoneUpdated>");
  if (a == -1 || b == -1) return;
  String z = msg.substring(a + 13, b);
  bool manual = (lastManualZoneChangeTime != 0 && millis() - lastManualZoneChangeTime < 45000UL);
  radarApplyZoneXml(ip, z, manual);
}

void radarRefreshZoneNow(const String& ip) {
  HTTPClient h;
  h.begin("http://" + ip + ":8090/getZone");
  h.setTimeout(1200);
  if (h.GET() == 200) radarApplyZoneXml(ip, h.getString(), true);
  h.end();
}

bool pushDirectPreset(const String& speakerIp, int slotId, const String& itemName, const String& locationUrl, bool isDirectCommand);

void storePresetBoseGroup(const String& originIp, int slot, const String& location, const String& name,
                          const String& source, int vol, String img, bool imgSet, bool chimeOnOrigin, bool skipOrigin);
bool deletePresetBoseGroup(const String& originIp, int slot);
bool boseNativePressPreset(const String& ip, int slot);
int nativePresetSlotForLocation(const String& ip, const String& location);
bool speakerPresetIsNative(const String& ip, int slot);
String migrateSpeakerToNative(const String& ip);
void storePresetRespectingMode(const String& ip, String mac, int slot, const String& location, const String& name,
                               const String& source, int vol, bool onlyThisSpeaker, bool chimeOnThis = true,
                               bool skipOrigin = false) {

  (void)mac; (void)onlyThisSpeaker;
  storePresetBoseGroup(ip, slot, location, name, source, vol, "", false, chimeOnThis, skipOrigin);
}

bool isZoneEchoCandidate(const String& ip) {
  auto it = zoneJoinMsByIp.find(ip);
  if (it != zoneJoinMsByIp.end()) {
    if (millis() - it->second < ZONE_ECHO_WINDOW_MS) return true;
    zoneJoinMsByIp.erase(it);
  }
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) return radarSpeakers[i].isSlave;
  }
  return false;
}

void setSpeakerActivePreset(const String& ip_or_mac, int presetId) {
  if (ip_or_mac.length() < 5) return;
  String cleanMac = ip_or_mac;
  cleanMac.replace(":", "");
  cleanMac.toUpperCase();
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip_or_mac || (cleanMac.length() >= 6 && radarSpeakers[i].mac == cleanMac)) {
      radarSpeakers[i].activePreset = presetId;
      return;
    }
  }
}

int getSpeakerActivePreset(const String& ip_or_mac) {
  if (ip_or_mac.length() < 5) return 0;
  String cleanMac = ip_or_mac;
  cleanMac.replace(":", "");
  cleanMac.toUpperCase();
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip_or_mac || (cleanMac.length() >= 6 && radarSpeakers[i].mac == cleanMac)) {
      return radarSpeakers[i].activePreset;
    }
  }
  return 0;
}

String getMacFromRadar(const String& ip) {
  if (ip.length() < 7) return "";
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip && radarSpeakers[i].mac.length() >= 6 && radarSpeakers[i].mac != "UNKNOWN") {
      return radarSpeakers[i].mac;
    }
  }
  return "";
}

bool isSpeakerForeignAccount(const String& ip) {
  extern int compararCuentaBocina(const String& speakerActiveUser);
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) return compararCuentaBocina(radarSpeakers[i].activeUser) == 0;
  }
  return false;
}
String cuentaLabelBocina(const String& ip) {
  extern int compararCuentaBocina(const String& speakerActiveUser);
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) {
      const String& u = radarSpeakers[i].activeUser;
      if (u.length() == 0) return "account=EMPTY";
      int c = compararCuentaBocina(u);
      if (c == 1) return "account=HOUSE";
      if (c == 0) return "account=OTHER (" + u.substring(0, 8) + "…)";
      return "account=? (" + u.substring(0, 8) + "…)";
    }
  }
  return "account=?";
}

bool isSpeakerInStandby(const String& ip) {
  if (ip.length() < 7) return true;
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) {
      return (radarSpeakers[i].source == "" || radarSpeakers[i].source == "STANDBY");
    }
  }
  return true;
}

bool isSpeakerConfirmedOfflineByRadar(const String& ip) {
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) {
      return radarSpeakers[i].isOffline;
    }
  }
  return false;
}

void notePresetSelectionForZone(const String& ip) {
  extern void notePresetSelection(const String& ip);
  if (ip.length() < 7) return;
  notePresetSelection(ip);

  String targetMac = "";
  String zoneMasterMac = "";
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) {
      radarSpeakers[i].invalidStreak = 0;
      radarSpeakers[i].invalidFromLocal = false;
      targetMac = radarSpeakers[i].mac;
      zoneMasterMac = radarSpeakers[i].masterMac;
      if (zoneMasterMac == "" && radarSpeakers[i].isMaster) {
        zoneMasterMac = radarSpeakers[i].mac;
      }
      break;
    }
  }

  for (int j = 0; j < radarSpeakerCount; j++) {
    if (radarSpeakers[j].ip.length() < 7) continue;
    bool sameZone = false;
    if (zoneMasterMac.length() >= 6 &&
        (radarSpeakers[j].masterMac == zoneMasterMac || radarSpeakers[j].mac == zoneMasterMac)) {
      sameZone = true;
    } else if (targetMac.length() >= 6 &&
               (radarSpeakers[j].masterMac == targetMac || radarSpeakers[j].slaves.indexOf(targetMac) != -1)) {
      sameZone = true;
    }
    if (sameZone) {
      radarSpeakers[j].invalidStreak = 0;
      notePresetSelection(radarSpeakers[j].ip);
    }
  }
}

bool isSpeakerOrZoneProtectedFromAutoHeal(int pollIdx, unsigned long now) {
  extern bool hadRecentPresetSelection(const String& ip, unsigned long windowMs);
  if (pollIdx < 0 || pollIdx >= radarSpeakerCount) return false;

  String targetIp = radarSpeakers[pollIdx].ip;
  String targetMac = radarSpeakers[pollIdx].mac;
  String zoneMasterMac = radarSpeakers[pollIdx].masterMac;

  { extern bool spkSetupRecentFor(const String& ip, const String& mac); if (spkSetupRecentFor(targetIp, targetMac)) return true; }
  if (zoneMasterMac == "" && radarSpeakers[pollIdx].isMaster) {
    zoneMasterMac = targetMac;
  }

  if (hadRecentPresetSelection(targetIp, 25000UL)) return true;
  if (lastSpotifyIntentIp == targetIp && lastSpotifyIntentMs > 0 && (now - lastSpotifyIntentMs < 25000UL)) return true;

  for (int j = 0; j < radarSpeakerCount; j++) {
    if (j == pollIdx || radarSpeakers[j].ip.length() < 7) continue;
    bool isPartner = false;
    if (zoneMasterMac.length() >= 6 &&
        (radarSpeakers[j].masterMac == zoneMasterMac || radarSpeakers[j].mac == zoneMasterMac)) {
      isPartner = true;
    } else if (targetMac.length() >= 6 &&
               (radarSpeakers[j].masterMac == targetMac || radarSpeakers[j].slaves.indexOf(targetMac) != -1)) {
      isPartner = true;
    }

    if (isPartner) {
      String partnerIp = radarSpeakers[j].ip;
      if (hadRecentPresetSelection(partnerIp, 25000UL)) return true;
      if (lastSpotifyIntentIp == partnerIp && lastSpotifyIntentMs > 0 && (now - lastSpotifyIntentMs < 25000UL)) return true;

      bool pollIsSlaveOfJ = (zoneMasterMac.length() >= 6 && zoneMasterMac != targetMac && radarSpeakers[j].mac == zoneMasterMac) ||
                            (targetMac.length() >= 6 && radarSpeakers[j].slaves.indexOf(targetMac) != -1);
      if (pollIsSlaveOfJ && !radarSpeakers[j].isOffline &&
          radarSpeakers[j].source != "" && radarSpeakers[j].source != "STANDBY") {
        if (radarSpeakers[j].source != "INVALID_SOURCE" || radarSpeakers[j].invalidStreak < 4) {
          return true;
        }
      }
    }
  }
  return false;
}

void registerRadarSpeaker(const String& ip, const String& name = "", const String& mac = "") {
  if (ip == "" || ip == "UNKNOWN" || ip == "0.0.0.0" || ip == "127.0.0.1" || ip.length() < 7) return;

  String cleanMac = mac;
  cleanMac.replace(":", "");
  cleanMac.toUpperCase();

  if (cleanMac.length() >= 10 && cleanMac != "UNKNOWN") {
    extern String getStoredIpForMac(const String& mac);
    extern void reconcileSpeakerDhcpByMac(const String& mac, const String& newIp, const String& spkName);
    String prevNvsIp = getStoredIpForMac(cleanMac);
    reconcileSpeakerDhcpByMac(cleanMac, ip, name);
    if (prevNvsIp != "" && prevNvsIp != ip) {
      gabboListener.remapSpeakerIp(prevNvsIp, ip);
    }
  }

  if (cleanMac.length() >= 10 && cleanMac != "UNKNOWN") {
    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].mac == cleanMac) {
        String oldIp = radarSpeakers[i].ip;
        radarSpeakers[i].ip = ip;
        if (name != "" && (radarSpeakers[i].name == "" || radarSpeakers[i].name == "Bose Speaker" || radarSpeakers[i].name == "Bose SoundTouch")) {
          radarSpeakers[i].name = name;
        }
        radarSpeakers[i].lastSeen = millis();

        radarSpeakers[i].isOffline = false;
        radarSpeakers[i].failedPolls = 0;
        if (oldIp != ip) {
          for (auto it = bocinas_conocidas.begin(); it != bocinas_conocidas.end(); ) {
            if (*it == oldIp) {
              it = bocinas_conocidas.erase(it);
            } else {
              ++it;
            }
          }
          bool yaExiste = false;
          for (const String& kIp : bocinas_conocidas) {
            if (kIp == ip) { yaExiste = true; break; }
          }
          if (!yaExiste) bocinas_conocidas.push_back(ip);

          extern void remapSpeakerAlarmIp(const String& oldIp, const String& newIp);
          remapSpeakerAlarmIp(oldIp, ip);
          gabboListener.remapSpeakerIp(oldIp, ip);
        }
        return;
      }
    }
  }

  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) {
      if (name != "" && (radarSpeakers[i].name == "" || radarSpeakers[i].name == "Bose Speaker" || radarSpeakers[i].name == "Bose SoundTouch")) {
        radarSpeakers[i].name = name;
      }
      if (cleanMac.length() >= 10 && (radarSpeakers[i].mac == "" || radarSpeakers[i].mac == "UNKNOWN")) {
        radarSpeakers[i].mac = cleanMac;
      }
      radarSpeakers[i].lastSeen = millis();

      radarSpeakers[i].isOffline = false;
      radarSpeakers[i].failedPolls = 0;
      return;
    }
  }

  if (radarSpeakerCount < MAX_RADAR_SPEAKERS) {
    radarSpeakers[radarSpeakerCount].ip = ip;
    radarSpeakers[radarSpeakerCount].name = (name != "") ? name : "Bose SoundTouch";
    radarSpeakers[radarSpeakerCount].mac = cleanMac;
    radarSpeakers[radarSpeakerCount].source = "STANDBY";
    radarSpeakers[radarSpeakerCount].state = "STOP_STATE";
    radarSpeakers[radarSpeakerCount].track = "";
    radarSpeakers[radarSpeakerCount].masterMac = "";
    radarSpeakers[radarSpeakerCount].isMaster = false;
    radarSpeakers[radarSpeakerCount].isSlave = false;
    radarSpeakers[radarSpeakerCount].slaves = "";
    radarSpeakers[radarSpeakerCount].lastSeen = millis();
    radarSpeakers[radarSpeakerCount].lastSource = "STANDBY";
    radarSpeakers[radarSpeakerCount].activeUser = "";
    radarSpeakers[radarSpeakerCount].failedPolls = 0;
    radarSpeakers[radarSpeakerCount].isOffline = false;
    radarSpeakers[radarSpeakerCount].offlineSince = 0;
    radarSpeakers[radarSpeakerCount].lastPrimeAttempt = 0;
    radarSpeakers[radarSpeakerCount].lastRejoinAttempt = 0;
    radarSpeakers[radarSpeakerCount].lastInvalidHealMs = 0;
    radarSpeakers[radarSpeakerCount].activePreset = 0;
    radarSpeakers[radarSpeakerCount].invalidStreak = 0;
    radarSpeakers[radarSpeakerCount].invalidFromLocal = false;
    radarSpeakers[radarSpeakerCount].slaveSinceMs = 0;
    radarSpeakers[radarSpeakerCount].psOverridden = false;
    radarSpeakers[radarSpeakerCount].evtDirtyMs = 0;
    radarSpeakers[radarSpeakerCount].lastPollMs = 0;
    radarSpeakers[radarSpeakerCount].lastActiveMs = millis();
    radarSpeakers[radarSpeakerCount].zcFails = 0;
    radarSpeakers[radarSpeakerCount].lastZcCheckMs = 0;
    radarSpeakers[radarSpeakerCount].lastZcRebootMs = 0;
    radarSpeakerCount++;
  }
}

void seedRadarFromNvs() {
  extern String speaker_mac_ip_map;
  int seeded = 0;
  int skippedDead = 0;
  int start = 0;
  while (start < (int)speaker_mac_ip_map.length()) {
    int end = speaker_mac_ip_map.indexOf('|', start);
    if (end == -1) end = speaker_mac_ip_map.length();
    String entry = speaker_mac_ip_map.substring(start, end);
    int eq = entry.indexOf('=');
    if (eq != -1) {
      String mac = entry.substring(0, eq);
      String ip = entry.substring(eq + 1);
      if (ip.length() >= 7 && mac.length() >= 10) {
        WiFiClient probe;
        if (probe.connect(ip.c_str(), 8090, 220)) {
          probe.stop();
          String spkName = "";
          HTTPClient httpInfo;
          httpInfo.begin("http://" + ip + ":8090/info");
          httpInfo.setTimeout(500);
          if (httpInfo.GET() == 200) {
            String inf = httpInfo.getString();
            int nIdx = inf.indexOf("<name>");
            if (nIdx != -1) {
              int nEnd = inf.indexOf("</name>", nIdx + 6);
              if (nEnd != -1) {
                spkName = inf.substring(nIdx + 6, nEnd);
                spkName.trim();
              }
            }
          }
          httpInfo.end();
          registerRadarSpeaker(ip, spkName, mac);
          gabboListener.registerSpeaker(ip);
          bool existe = false;
          for (const String& kIp : bocinas_conocidas) {
            if (kIp == ip) { existe = true; break; }
          }
          if (!existe) bocinas_conocidas.push_back(ip);
          seeded++;
        } else {
          skippedDead++;
        }
      }
    }
    start = end + 1;
  }
  Serial.printf("[RADAR] %d live speaker(s) loaded from NVS (%d old inactive IPs skipped).\n", seeded, skippedDead);
}

String getNetworkRadarJson() {
  extern bool isSpeakerAlarmActive(String ip, String mac);

  String json = "[";
  bool first = true;
  std::vector<String> seenMacs;
  std::vector<String> seenIps;

  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i < radarSpeakerCount; i++) {
      bool wantOffline = (pass == 1);
      if (radarSpeakers[i].isOffline != wantOffline) continue;

      if (radarSpeakers[i].isOffline &&
          (radarSpeakers[i].name == "" || radarSpeakers[i].name == "Bose SoundTouch" || radarSpeakers[i].name == "Bose Speaker")) {
        continue;
      }

      String curIp = radarSpeakers[i].ip;
      String curMac = radarSpeakers[i].mac;
      curMac.replace(":", "");
      curMac.toUpperCase();

      if (curMac.length() >= 10 && curMac != "UNKNOWN") {
        bool ya = false;
        for (const String& m : seenMacs) {
          if (m == curMac) { ya = true; break; }
        }
        if (ya) continue;
        seenMacs.push_back(curMac);
      }
      if (curIp.length() >= 7) {
        bool yaIp = false;
        for (const String& existIp : seenIps) {
          if (existIp == curIp) { yaIp = true; break; }
        }
        if (yaIp) continue;
        seenIps.push_back(curIp);
      }

      if (!first) json += ",";
      first = false;

      json += "{";
      json += "\"ip\":\"" + radarSpeakers[i].ip + "\",";
      json += "\"mac\":\"" + radarSpeakers[i].mac + "\",";
      json += "\"name\":\"" + escapeJsonString(radarSpeakers[i].name) + "\",";
      json += "\"source\":\"" + radarSpeakers[i].source + "\",";
      json += "\"state\":\"" + radarSpeakers[i].state + "\",";
      json += "\"track\":\"" + escapeJsonString(radarSpeakers[i].track) + "\",";
      json += "\"masterMac\":\"" + radarSpeakers[i].masterMac + "\",";
      json += "\"isMaster\":" + String(radarSpeakers[i].isMaster ? "true" : "false") + ",";
      json += "\"isSlave\":" + String(radarSpeakers[i].isSlave ? "true" : "false") + ",";
      json += "\"slaves\":\"" + radarSpeakers[i].slaves + "\",";
      json += "\"activeUser\":\"" + radarSpeakers[i].activeUser + "\",";
      {

        extern int compararCuentaBocina(const String& speakerActiveUser);
        json += "\"foreign\":" + String(compararCuentaBocina(radarSpeakers[i].activeUser) == 0 ? "true" : "false") + ",";
      }

      unsigned long seenAgoSec = (millis() - radarSpeakers[i].lastSeen) / 1000;
      json += "\"isOffline\":" + String(radarSpeakers[i].isOffline ? "true" : "false") + ",";
      json += "\"seenAgoSec\":" + String(seenAgoSec) + ",";
      { extern String esdkCachedRssi(const String& ip);
        json += "\"rssi\":\"" + escapeJsonString(esdkCachedRssi(radarSpeakers[i].ip)) + "\","; }
      json += "\"activePreset\":" + String(radarSpeakers[i].activePreset) + ",";

      bool isAlarm = isSpeakerAlarmActive(radarSpeakers[i].ip, radarSpeakers[i].mac);
      json += "\"isAlarm\":" + String(isAlarm ? "true" : "false");
      json += "}";
    }
  }
  json += "]";
  return json;
}

struct IcyCacheEntry {
  String title;
  unsigned long lastFetchMs;
  unsigned long lastUsedMs;
};
static std::map<String, IcyCacheEntry> icyCache;
#define MAX_ICY_CACHE_ENTRIES 6
String cachedStreamTitle = "";

void updateRadioMetadataCache(const String& streamUrl) {
  cachedStreamTitle = "";
  if (streamUrl == "" || streamUrl.indexOf("://") == -1) return;
  unsigned long now = millis();

  auto found = icyCache.find(streamUrl);
  if (found != icyCache.end()) {
    found->second.lastUsedMs = now;

    if (now - found->second.lastFetchMs < 8000) {
      cachedStreamTitle = found->second.title;
      return;
    }
  } else if (icyCache.size() >= MAX_ICY_CACHE_ENTRIES) {

    auto oldest = icyCache.begin();
    for (auto it = icyCache.begin(); it != icyCache.end(); ++it) {
      if ((long)(oldest->second.lastUsedMs - it->second.lastUsedMs) > 0) oldest = it;
    }
    icyCache.erase(oldest);
  }
  IcyCacheEntry& entry = icyCache[streamUrl];
  entry.lastFetchMs = now;
  entry.lastUsedMs = now;
  String previousTitle = entry.title;
  cachedStreamTitle = "";

  int protoEnd = streamUrl.indexOf("://");
  String clean = streamUrl.substring(protoEnd + 3);
  int slashIdx = clean.indexOf('/');
  String host = (slashIdx != -1) ? clean.substring(0, slashIdx) : clean;
  String path = (slashIdx != -1) ? clean.substring(slashIdx) : "/";

  int colonIdx = host.indexOf(':');
  String domain = (colonIdx != -1) ? host.substring(0, colonIdx) : host;
  int port = (colonIdx != -1) ? host.substring(colonIdx + 1).toInt() : 80;

  WiFiClient icyClient;
  icyClient.setTimeout(1200);
  if (icyClient.connect(domain.c_str(), port, 1200)) {
    String req = String("GET ") + path + " HTTP/1.1\r\n" +
                 "Host: " + host + "\r\n" +
                 "Icy-MetaData: 1\r\n" +
                 "Connection: close\r\n\r\n";
    icyClient.print(req);

    unsigned long startT = millis();
    int metaint = 0;
    String headers = "";
    while (icyClient.connected() && millis() - startT < 1500) {
      if (icyClient.available()) {
        String line = icyClient.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) break;
        headers += line + "\n";
        if (line.startsWith("icy-metaint:")) {
          metaint = line.substring(12).toInt();
        }
      }
    }

    if (metaint > 0 && metaint < 32768) {

      unsigned long skipped = 0;
      while (icyClient.connected() && skipped < (unsigned long)metaint && millis() - startT < 2000) {
        if (icyClient.available()) {
          icyClient.read();
          skipped++;
        } else {
          yield();
        }
      }

      if (icyClient.available()) {
        int lenByte = icyClient.read();
        int metaLen = lenByte * 16;
        if (metaLen > 0 && metaLen < 4096) {
          String metaStr = "";
          unsigned long metaStart = millis();
          while (icyClient.connected() && metaStr.length() < (size_t)metaLen && millis() - metaStart < 800) {
            if (icyClient.available()) {
              metaStr += (char)icyClient.read();
            } else {
              yield();
            }
          }

          int stIdx = metaStr.indexOf("StreamTitle='");
          if (stIdx != -1) {
            int stEnd = metaStr.indexOf("';", stIdx + 13);
            if (stEnd != -1) {
              cachedStreamTitle = metaStr.substring(stIdx + 13, stEnd);
              cachedStreamTitle.trim();
            }
          } else {
            int stIdx2 = metaStr.indexOf("StreamTitle=\"");
            if (stIdx2 != -1) {
              int stEnd2 = metaStr.indexOf("\";", stIdx2 + 13);
              if (stEnd2 != -1) {
                cachedStreamTitle = metaStr.substring(stIdx2 + 13, stEnd2);
                cachedStreamTitle.trim();
              }
            }
          }
        }
      }
    }
    icyClient.stop();
  }

  if (cachedStreamTitle.length() > 0) {
    entry.title = cachedStreamTitle;
  } else {
    cachedStreamTitle = previousTitle;
  }
}

// A page left open in another home (same soundtouch.local name) can ask about a speaker that is not here. An address from
// another subnet that is not in the list yet is only accepted if it answers on port 8090, so setups with several subnets keep working.
bool stpIpOtherNet(const String& ip) {
  IPAddress a;
  uint32_t me = (uint32_t)WiFi.localIP(), mask = (uint32_t)WiFi.subnetMask();
  if (me == 0 || mask == 0 || !a.fromString(ip)) return false;
  return ((uint32_t)a & mask) != (me & mask);
}
bool stpForeignGhost(const String& ip) {
  static String badIp;
  static unsigned long badMs = 0;
  if (!stpIpOtherNet(ip)) return false;
  for (int i = 0; i < radarSpeakerCount; i++)
    if (radarSpeakers[i].ip == ip && radarSpeakers[i].mac.length() >= 10) return false; // a real speaker, already known
  if (badIp == ip && millis() - badMs < 300000UL) return true;
  IPAddress a;
  a.fromString(ip);
  WiFiClient c;
  bool alive = c.connect(a, 8090, 1500);
  c.stop();
  if (alive) return false;
  if (badIp != ip) {
    extern void addSystemLog(const String& tag, const String& msg);
    addSystemLog("RADAR", "🚫 A page asks about " + ip + ", which is on another network and does not answer: not added");
  }
  badIp = ip;
  badMs = millis();
  return true;
}

void loopBackgroundRadar() {
  if (radarSpeakerCount == 0) {
    if (bocinas_conocidas.size() > 0) {
      for (const String& kIp : bocinas_conocidas) {
        registerRadarSpeaker(kIp);
      }
    } else if (last_known_ip != "" && last_known_ip != "UNKNOWN" && !stpIpOtherNet(last_known_ip)) {
      registerRadarSpeaker(last_known_ip);
    }
    return;
  }

  unsigned long now = millis();

  extern volatile unsigned long lastWebActivityTime;
  bool isWebActive = (now - lastWebActivityTime < 30000);
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  unsigned long radarInterval = isWebActive ? 2200 : 45000;
#else
  unsigned long radarInterval = isWebActive ? 1500 : 45000;
#endif

  int evtIdx = -1;
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].evtDirtyMs != 0 && now - radarSpeakers[k].evtDirtyMs >= 300UL) { evtIdx = k; break; }
  }
  if (evtIdx >= 0 && now - lastRadarPoll >= 250UL) {
    radarSpeakers[evtIdx].evtDirtyMs = 0;
    radarPollIndex = evtIdx;
    lastRadarPoll = now;
  } else {

    if (now - lastUserCommandTime < 3500) return;
    if (now - lastRadarPoll < radarInterval) return;
    lastRadarPoll = now;

    int tries = 0;
    bool found = false;
    while (tries < radarSpeakerCount) {
      radarPollIndex = (radarPollIndex + 1) % radarSpeakerCount;
      tries++;
      CachedSpeakerState& c = radarSpeakers[radarPollIndex];

      bool healthySocket = gabboListener.isSpeakerConnected(c.ip) && c.lastPollMs != 0 && (now - c.lastPollMs < 120000UL) &&
                           c.source != "INVALID_SOURCE" && c.mac.length() >= 6 && c.mac != "UNKNOWN";
      if (!healthySocket) { found = true; break; }
    }
    if (!found) return;
  }
  radarSpeakers[radarPollIndex].lastPollMs = now;

  if (radarSpeakers[radarPollIndex].isOffline && (now - radarSpeakers[radarPollIndex].offlineSince >= 21600000UL)) {
    String deadIp = radarSpeakers[radarPollIndex].ip;
    Serial.printf("[RADAR] Removing inactive speaker %s after 6 h offline.\n", deadIp.c_str());
    for (int j = radarPollIndex; j < radarSpeakerCount - 1; j++) {
      radarSpeakers[j] = radarSpeakers[j + 1];
    }
    radarSpeakerCount--;
    for (auto it = bocinas_conocidas.begin(); it != bocinas_conocidas.end(); ) {
      if (*it == deadIp) it = bocinas_conocidas.erase(it);
      else ++it;
    }
    if (radarSpeakerCount == 0) return;
    radarPollIndex = radarPollIndex % radarSpeakerCount;
  }

  if (radarSpeakers[radarPollIndex].isOffline && gabboListener.isSpeakerConnected(radarSpeakers[radarPollIndex].ip)) {
    radarSpeakers[radarPollIndex].isOffline = false;
    radarSpeakers[radarPollIndex].failedPolls = 0;
    radarSpeakers[radarPollIndex].offlineSince = 0;
    radarSpeakers[radarPollIndex].lastSeen = now;
  }

  {
    CachedSpeakerState& o = radarSpeakers[radarPollIndex];
    if (o.isOffline) {
      unsigned long ref = (o.offlineTryMs > o.lastSeen) ? o.offlineTryMs : o.lastSeen;
      if (now - ref < 600000UL) return;
      o.offlineTryMs = now;
    }
  }

  String targetIp = radarSpeakers[radarPollIndex].ip;
  if (targetIp == "" || targetIp.length() < 7) return;

  HTTPClient http;
  http.setConnectTimeout(800);
  http.begin("http://" + targetIp + ":8090/nowPlaying");
  http.setTimeout(600);
  int npCode = http.GET();
  if (npCode == 200) {
    radarSpeakers[radarPollIndex].failedPolls = 0;
    radarSpeakers[radarPollIndex].isOffline = false;
    radarSpeakers[radarPollIndex].offlineSince = 0;
    radarSpeakers[radarPollIndex].lastSeen = millis();

    String npXml = http.getString();
    int sIdx = npXml.indexOf("source=\"");
    if (sIdx != -1) {
      int sEnd = npXml.indexOf("\"", sIdx + 8);
      if (sEnd != -1) {
        radarSpeakers[radarPollIndex].source = npXml.substring(sIdx + 8, sEnd);
      }
    }
    int psIdx = npXml.indexOf("<playStatus>");
    if (psIdx != -1) {
      int psEnd = npXml.indexOf("</playStatus>", psIdx + 12);
      if (psEnd != -1) {
        radarSpeakers[radarPollIndex].state = npXml.substring(psIdx + 12, psEnd);
      }
    } else {
      radarSpeakers[radarPollIndex].state = "STOP_STATE";
    }
    if (radarSpeakers[radarPollIndex].source == "STANDBY" ||
        radarSpeakers[radarPollIndex].source == "INVALID_SOURCE") {
      radarSpeakers[radarPollIndex].state = "STOP_STATE";
      radarSpeakers[radarPollIndex].activePreset = 0;
    }
    if (radarSpeakers[radarPollIndex].source == "BLUETOOTH" ||
        radarSpeakers[radarPollIndex].source == "AUX_INPUT") {
      radarSpeakers[radarPollIndex].activePreset = 0;
    }
    String trackName = "";
    int tIdx = npXml.indexOf("<track>");
    if (tIdx != -1) {
      int tEnd = npXml.indexOf("</track>", tIdx + 7);
      if (tEnd != -1) trackName = npXml.substring(tIdx + 7, tEnd);
    }
    if (trackName.length() == 0) {
      int stIdx = npXml.indexOf("<stationName>");
      if (stIdx != -1) {
        int stEnd = npXml.indexOf("</stationName>", stIdx + 13);
        if (stEnd != -1) trackName = npXml.substring(stIdx + 13, stEnd);
      }
    }
    if (trackName.length() == 0) {
      int itIdx = npXml.indexOf("<itemName>");
      if (itIdx != -1) {
        int itEnd = npXml.indexOf("</itemName>", itIdx + 10);
        if (itEnd != -1) trackName = npXml.substring(itIdx + 10, itEnd);
      }
    }
    trackName.trim();
    bool trackChanged = (trackName != radarSpeakers[radarPollIndex].track);
    radarSpeakers[radarPollIndex].track = trackName;

    if (trackChanged && radarSpeakers[radarPollIndex].activePreset > 0 && radarSpeakers[radarPollIndex].source == "SPOTIFY") {
      int curP = radarSpeakers[radarPollIndex].activePreset;
      String spkMac = radarSpeakers[radarPollIndex].mac;
      extern int getPresetsMode();
      extern String getPresetBocina(String mac, int num);
      extern String getVirtualPreset(int num);
      String pData = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, curP) : getVirtualPreset(curP);
      int p1 = pData.indexOf('|');
      if (p1 != -1) {
        String pSrc = pData.substring(0, p1);
        String r = pData.substring(p1 + 1);
        int p2 = r.indexOf('|');
        String pUri = (p2 != -1) ? r.substring(0, p2) : r;
        if (pSrc == "SPOTIFY" && npXml.indexOf("/playback/container/") != -1 && pUri.length() > 0) {
          String b64T = base64::encode(pUri);
          if (npXml.indexOf(b64T) == -1) {
            radarSpeakers[radarPollIndex].activePreset = 0;
          }
        }
      }
    }

    if (radarSpeakers[radarPollIndex].activePreset == 0 && trackChanged && STPRO_BOSE_ONLY &&
        radarSpeakers[radarPollIndex].source != "STANDBY" && radarSpeakers[radarPollIndex].source != "INVALID_SOURCE") {
      extern int deduceActivePresetFromLocation(const String& ip, String loc);
      int li = npXml.indexOf("location=\"");
      if (li != -1) {
        int le = npXml.indexOf('"', li + 10);
        int dp = (le != -1) ? deduceActivePresetFromLocation(targetIp, npXml.substring(li + 10, le)) : 0;
        if (dp > 0) radarSpeakers[radarPollIndex].activePreset = dp;
      }
    }

    String curSrc = radarSpeakers[radarPollIndex].source;
    String curSt = radarSpeakers[radarPollIndex].state;
    extern bool getSpeakerZeroConfInfo(const String& ip, String& outDevId, String& outRemoteName, String& outActiveUser);

    CachedSpeakerState& rs = radarSpeakers[radarPollIndex];
    bool zcRoutine = (rs.lastZcCheckMs == 0 || now - rs.lastZcCheckMs > 600000UL);

    bool zcSpotify = false;
    if (curSrc.indexOf("SPOTIFY") != -1) {
      static std::map<String, String> lastNpAccount;
      String acc = "";
      int ai = npXml.indexOf("sourceAccount=\"");
      if (ai != -1) { int ae = npXml.indexOf('"', ai + 15); if (ae != -1) acc = npXml.substring(ai + 15, ae); }
      bool accChanged = (acc != lastNpAccount[targetIp]);
      lastNpAccount[targetIp] = acc;

      bool playingKnown = (curSt == "PLAY_STATE" && rs.activeUser.length() > 0);
      zcSpotify = accChanged || (!playingKnown && now - rs.lastZcCheckMs > 60000UL);
    }

    bool zcDue60 = (rs.lastZcCheckMs == 0 || now - rs.lastZcCheckMs > 60000UL);
    if (zcSpotify || curSrc == "INVALID_SOURCE" || (rs.activeUser == "" && zcDue60) || zcRoutine || rs.zcFails > 0) {
      rs.lastZcCheckMs = now;
      String zDev = "", zName = "", zUser = "";
      if (getSpeakerZeroConfInfo(targetIp, zDev, zName, zUser)) {
        if (rs.zcFails >= 3) addSystemLog("RADAR", "'" + rs.name + "': Spotify module (8200) answers again");
        {
          extern void clearYellowAlertIf(const String& msg);
          clearYellowAlertIf("Spotify module down on '" + rs.name + "' (8200 not answering)");
        }
        rs.zcFails = 0;
        rs.activeUser = zUser;
      } else if (curSrc.indexOf("SPOTIFY") != -1 && curSt == "PLAY_STATE") {

        Serial.printf("[RADAR] '%s': 8200 not answering but SPOTIFY/PLAY -> not counted as a failure\n", rs.name.c_str());
      } else if (rs.zcFails < 255) {

        static std::map<String, unsigned long> zcFirstFail;
        if (rs.zcFails == 0) zcFirstFail[targetIp] = now;
        if (rs.zcFails == 2 && now - zcFirstFail[targetIp] < 180000UL) {  }
        else rs.zcFails++;
        if (rs.zcFails == 3) {
          rs.activeUser = "";
          addSystemLog("RADAR", "⚠️ '" + rs.name + "': Spotify module (port 8200) NOT ANSWERING (3 checks) although the speaker answers on :8090");
          extern void raiseHealthAlert(uint8_t level, const String& msg);
          raiseHealthAlert(1, "Spotify module down on '" + rs.name + "' (8200 not answering)");
        }

      }
    }

    if ((curSrc.indexOf("SPOTIFY") != -1 || curSrc == "INVALID_SOURCE") && rs.activeUser.length())
      radarLastSpUser[targetIp] = rs.activeUser;

    if (curSrc == "INVALID_SOURCE") {
      if (radarSpeakers[radarPollIndex].invalidStreak < 255) radarSpeakers[radarPollIndex].invalidStreak++;

      if (radarSpeakers[radarPollIndex].invalidStreak == 1) {
        extern String getCommandOrigin(const String& speakerIp);
        String prevS = radarSpeakers[radarPollIndex].lastSource;
        String invNote = "";
        long agoS = (lastSpotifyIntentIp == targetIp && lastSpotifyIntentMs > 0) ? (long)((now - lastSpotifyIntentMs) / 1000) : -1;

        {
          extern bool hadRecentPresetSelection(const String& ip, unsigned long windowMs);
          String wsS = gabboListener.getLastSource(targetIp);
          bool fromLocal = (prevS == "BLUETOOTH" || prevS == "AUX_INPUT" || wsS == "BLUETOOTH" || wsS == "AUX_INPUT");
          bool noRecentPlay = (agoS < 0 || agoS > 120);
          bool fromForeign = radarForeignSpotify(targetIp);

          radarSpeakers[radarPollIndex].invalidFromLocal = noRecentPlay && !hadRecentPresetSelection(targetIp, 120000UL);
          if (radarSpeakers[radarPollIndex].invalidFromLocal)
            invNote = fromLocal ? " (Bluetooth/AUX ended, not a failure)" :
                      fromForeign ? " (another account released Spotify, not a failure)" : " (not started by the STPro, not a failure)";
        }
        addSystemLog("RADAR", "'" + radarSpeakers[radarPollIndex].name + "' in INVALID_SOURCE (before: " +
                     (prevS.length() ? prevS : String("?")) + ", eSDK: " +
                     (radarSpeakers[radarPollIndex].activeUser.length() ? "ok" : "EMPTY") +
                     (agoS >= 0 ? (", last Play " + String(agoS) + " s ago [" + getCommandOrigin(targetIp) + "]") : ", no Play from the ESP32") + ")" +
                     invNote);

      }
    } else {
      radarSpeakers[radarPollIndex].invalidStreak = 0;
      radarSpeakers[radarPollIndex].invalidFromLocal = false;
    }

    if (curSrc == "INVALID_SOURCE" && radarSpeakers[radarPollIndex].invalidFromLocal &&
        radarSpeakers[radarPollIndex].invalidStreak >= (isWebActive ? 3 : 2) &&
        !isSpeakerOrZoneProtectedFromAutoHeal(radarPollIndex, now)) {
      if (radarSpeakers[radarPollIndex].lastInvalidHealMs == 0 ||
          (now - radarSpeakers[radarPollIndex].lastInvalidHealMs > 30000UL)) {
        radarSpeakers[radarPollIndex].lastInvalidHealMs = now;
        addSystemLog("ZONE", "'" + radarSpeakers[radarPollIndex].name + "': " +
                     String("INVALID_SOURCE not started by the STPro (other account / BT / AUX)") +
                     " -> dissolve + /standby (normal, no alert)");
        dissolveZoneOnSpeaker(targetIp);
        extern bool sendSpeakerStandby(const String& ip);
        sendSpeakerStandby(targetIp);
      }
    }
    uint8_t minStreakForHeal = isWebActive ? 3 : 2;

    if (curSrc == "INVALID_SOURCE" && radarSpeakers[radarPollIndex].invalidStreak >= minStreakForHeal &&
        isSpeakerOrZoneProtectedFromAutoHeal(radarPollIndex, now)) {
      static std::map<String, unsigned long> lastProtectedLogMs;
      if (lastProtectedLogMs[targetIp] == 0 || now - lastProtectedLogMs[targetIp] > 60000UL) {
        lastProtectedLogMs[targetIp] = now;
        addSystemLog("ZONE", "Auto-heal on hold: '" + radarSpeakers[radarPollIndex].name + "' INVALID_SOURCE x" +
                     String(radarSpeakers[radarPollIndex].invalidStreak) + " but protected (recent preset/Play or active zone)");
      }
    }

    if (curSrc == "INVALID_SOURCE" && radarSpeakers[radarPollIndex].invalidStreak >= minStreakForHeal &&
        !radarSpeakers[radarPollIndex].invalidFromLocal &&
        !isSpeakerOrZoneProtectedFromAutoHeal(radarPollIndex, now)) {

      {
        extern void raiseHealthAlert(uint8_t level, const String& msg);
        raiseHealthAlert(2, "Persistent INVALID_SOURCE on '" + radarSpeakers[radarPollIndex].name + "'");
      }
      bool hadRecentSpotifyIntent = (lastSpotifyIntentIp == targetIp && lastSpotifyIntentMs > 0 && (now - lastSpotifyIntentMs < 120000UL));
      {
        if (radarSpeakers[radarPollIndex].lastInvalidHealMs == 0 ||
            (now - radarSpeakers[radarPollIndex].lastInvalidHealMs > 30000UL)) {
          radarSpeakers[radarPollIndex].lastInvalidHealMs = now;
          Serial.printf("[MULTIROOM HEAL] Speaker '%s' (%s) in INVALID_SOURCE. Releasing the zone and resetting to STANDBY...\n",
                        radarSpeakers[radarPollIndex].name.c_str(), targetIp.c_str());
          extern void addSystemLog(const String& tag, const String& msg);
          addSystemLog("ZONE", "Auto-Heal: '" + radarSpeakers[radarPollIndex].name + "' released from INVALID_SOURCE" +
                       " (x" + String(radarSpeakers[radarPollIndex].invalidStreak) +
                       (hadRecentSpotifyIntent ? ", recent Play" : ", no recent Play") + ") -> dissolve + /standby");
          dissolveZoneOnSpeaker(targetIp);

          extern bool sendSpeakerStandby(const String& ip);
          sendSpeakerStandby(targetIp);
        }
      }
    }

    extern String spot_refresh;
    extern String spot_access;
    if (radarSpeakers[radarPollIndex].activeUser == "" && (spot_refresh != "" || spot_access != "")) {
      if (radarSpeakers[radarPollIndex].lastPrimeAttempt == 0 || (now - radarSpeakers[radarPollIndex].lastPrimeAttempt > 600000UL)) {
        radarSpeakers[radarPollIndex].lastPrimeAttempt = now;
        extern void queueZeroConfPrime(const String& ip);
        queueZeroConfPrime(targetIp);
        Serial.printf("[RADAR] Speaker '%s' (%s) has no eSDK user. Priming ZeroConf in the background...\n",
                      radarSpeakers[radarPollIndex].name.c_str(), targetIp.c_str());
      }
    }

    bool alarmWaking = false;
    {
      auto aIt = alarmAutoOffArmed.find(targetIp);
      if (aIt != alarmAutoOffArmed.end()) {
        if (millis() - aIt->second.firedMs < ALARM_AUTOOFF_STANDBY_GRACE_MS) {
          alarmWaking = true;
        } else if (curSrc == "STANDBY") {
          alarmAutoOffArmed.erase(aIt);
          addSystemLog("ALARM", "Alarm on " + targetIp + " already off (STANDBY): auto-off cancelled");
        }
      }
    }
    if (!alarmWaking && curSrc == "STANDBY" && speakerSleepTargets.find(targetIp) != speakerSleepTargets.end()) {
      speakerSleepTargets.erase(targetIp);
      Serial.printf("[SLEEP] Speaker '%s' (%s) in STANDBY. Cancelling the sleep timer.\n",
                    radarSpeakers[radarPollIndex].name.c_str(), targetIp.c_str());
    }

    String prevSrc = radarSpeakers[radarPollIndex].lastSource;

    if (curSrc != "STANDBY") radarSpeakers[radarPollIndex].safeVolChecked = false;
    if (curSrc == "STANDBY" && !radarSpeakers[radarPollIndex].safeVolChecked) {
      extern bool isSafeVolumeEnabled();
      extern int getSafeVolumeLevel();
      radarSpeakers[radarPollIndex].safeVolChecked = true;
      if (isSafeVolumeEnabled()) {
        int safeLvl = getSafeVolumeLevel();
        int curVol = -1;
        {
          HTTPClient hv;
          hv.begin("http://" + targetIp + ":8090/volume");
          hv.setTimeout(800);
          if (hv.GET() == 200) {
            String vx = hv.getString();
            int a = vx.indexOf("<actualvolume>");
            if (a != -1) curVol = vx.substring(a + 14).toInt();
          }
          hv.end();
        }
        if (curVol < 0 || curVol > safeLvl) {
          extern void addSystemLog(const String& tag, const String& msg);
          HTTPClient httpSafe;
          httpSafe.begin("http://" + targetIp + ":8090/volume");
          httpSafe.setTimeout(800);
          httpSafe.addHeader("Content-Type", "text/xml");
          int sc = httpSafe.POST("<volume>" + String(safeLvl) + "</volume>");
          httpSafe.end();
          addSystemLog("COMFORT", "💤 '" + radarSpeakers[radarPollIndex].name + "' in STANDBY at volume " +
                       (curVol >= 0 ? String(curVol) : String("?")) + " -> volumen protector " + String(safeLvl) +
                       (sc == 200 ? "" : (" (HTTP " + String(sc) + ")")) +
                       (prevSrc.length() && prevSrc != "STANDBY" ? (" (was on " + prevSrc + ")") : String(" (power-off not seen by the radar)")));
        }
      }
    }

    radarSpeakers[radarPollIndex].lastSource = curSrc;
  } else {

    if (gabboListener.isSpeakerConnected(targetIp) || millis() < 35000UL) {
      if (gabboListener.isSpeakerConnected(targetIp)) {
        radarSpeakers[radarPollIndex].lastSeen = millis();
        radarSpeakers[radarPollIndex].isOffline = false;
      }
      http.end();
      return;
    }

    if (radarSpeakers[radarPollIndex].failedPolls < 250) radarSpeakers[radarPollIndex].failedPolls++;
    if (radarSpeakers[radarPollIndex].failedPolls == 1) radarSpeakers[radarPollIndex].failSinceMs = millis();
    // With the WebApp open 4 checks can fit in ~6 s: also ask for 20 s without an answer, so a short Wi-Fi drop
    // does not take the speaker out of the lists.
    if (radarSpeakers[radarPollIndex].failedPolls >= 4 && millis() - radarSpeakers[radarPollIndex].failSinceMs >= 20000UL &&
        !radarSpeakers[radarPollIndex].isOffline) {
      String lostMac = radarSpeakers[radarPollIndex].mac;
      if (lostMac.length() >= 6 && lostMac != "UNKNOWN") {
        extern String discoverSpeakerIpByMac(const String& targetMac);
        String rescuedIp = discoverSpeakerIpByMac(lostMac);
        if (rescuedIp != "" && rescuedIp != targetIp) {
          extern void addSystemLog(const String& tag, const String& msg);
          addSystemLog("DHCP", "Radar auto-rescue: '" + radarSpeakers[radarPollIndex].name + "' moved to " + rescuedIp);
          radarSpeakers[radarPollIndex].ip = rescuedIp;
          radarSpeakers[radarPollIndex].failedPolls = 0;
          http.end();
          return;
        }
      }
      radarSpeakers[radarPollIndex].isOffline = true;
      radarSpeakers[radarPollIndex].offlineSince = millis();
      { extern void addSystemLog(const String& tag, const String& msg);
        addSystemLog("RADAR", "🔌 '" + radarSpeakers[radarPollIndex].name + "' (" + targetIp + ") stopped answering (HTTP " + String(npCode) + "): marked OFFLINE"); }
      Serial.printf("[RADAR] Speaker '%s' (%s) did not answer 4 checks and has no WS 8080. Marked OFFLINE (retry every 10 min)\n",
                    radarSpeakers[radarPollIndex].name.c_str(), targetIp.c_str());
    }
    radarSpeakers[radarPollIndex].source = "STANDBY";
    radarSpeakers[radarPollIndex].state = "STOP_STATE";
    radarSpeakers[radarPollIndex].track = "";
    radarSpeakers[radarPollIndex].isMaster = false;
    radarSpeakers[radarPollIndex].isSlave = false;
    radarSpeakers[radarPollIndex].activeUser = "";
    http.end();
    return;
  }
  http.end();

  if (radarSpeakers[radarPollIndex].mac == "" || radarSpeakers[radarPollIndex].mac == "UNKNOWN" ||
      radarSpeakers[radarPollIndex].name == "" || radarSpeakers[radarPollIndex].name == "Bose SoundTouch") {
    http.begin("http://" + targetIp + ":8090/info");
    http.setTimeout(700);
    if (http.GET() == 200) {
      String inf = http.getString();
      int mIdx = inf.indexOf("deviceID=\"");
      if (mIdx != -1) {
        int mEnd = inf.indexOf("\"", mIdx + 10);
        if (mEnd != -1) {
          String mc = inf.substring(mIdx + 10, mEnd);
          mc.replace(":", "");
          mc.toUpperCase();
          radarSpeakers[radarPollIndex].mac = mc;

          for (int j = 0; j < radarSpeakerCount; j++) {
            if (j != radarPollIndex && radarSpeakers[j].mac == mc) {
              String oldGhostIp = radarSpeakers[j].ip;
              for (int k = j; k < radarSpeakerCount - 1; k++) {
                radarSpeakers[k] = radarSpeakers[k + 1];
              }
              radarSpeakerCount--;
              if (radarPollIndex > j) radarPollIndex--;
              for (auto it = bocinas_conocidas.begin(); it != bocinas_conocidas.end(); ) {
                if (*it == oldGhostIp) {
                  it = bocinas_conocidas.erase(it);
                } else {
                  ++it;
                }
              }
              j--;
            }
          }
        }
      }
      int nIdx = inf.indexOf("<name>");
      if (nIdx != -1) {
        int nEnd = inf.indexOf("</name>", nIdx + 6);
        if (nEnd != -1) {
          String nm = inf.substring(nIdx + 6, nEnd);
          nm.trim();
          if (nm.length() > 0) radarSpeakers[radarPollIndex].name = nm;
        }
      }
    }
    http.end();
  }

  http.begin("http://" + targetIp + ":8090/getZone");
  http.setTimeout(700);
  int zCode = http.GET();
  if (zCode == 200) {
    String zXml = http.getString();
    String mMac = "";
    int mIdx = zXml.indexOf("master=\"");
    if (mIdx != -1) {
      int mEnd = zXml.indexOf("\"", mIdx + 8);
      if (mEnd != -1) {
        mMac = zXml.substring(mIdx + 8, mEnd);
        mMac.replace(":", "");
        mMac.toUpperCase();
      }
    }
    radarSpeakers[radarPollIndex].masterMac = mMac;

    if (mMac.length() > 0) {
      int memberCount = 0;
      int searchIdx = 0;
      String slavesList = "";
      while ((searchIdx = zXml.indexOf("<member", searchIdx)) != -1) {
        memberCount++;
        int closeTag = zXml.indexOf(">", searchIdx);
        int endTag = zXml.indexOf("</member>", closeTag);
        if (closeTag != -1 && endTag != -1) {
          String memMac = zXml.substring(closeTag + 1, endTag);
          memMac.replace(":", "");
          memMac.trim();
          memMac.toUpperCase();
          if (memMac != mMac) {
            if (slavesList.length() > 0) slavesList += ",";
            slavesList += memMac;
          }
        }
        searchIdx = (endTag != -1) ? (endTag + 9) : (searchIdx + 7);
      }

      String prevSlaves = radarSpeakers[radarPollIndex].isMaster ? radarSpeakers[radarPollIndex].slaves : "";

      if (prevSlaves.length() > 0 &&
          (radarSpeakers[radarPollIndex].isMaster ||
           (radarSpeakers[radarPollIndex].source != "STANDBY" &&
            radarSpeakers[radarPollIndex].source != "INVALID_SOURCE" &&
            radarSpeakers[radarPollIndex].state == "PLAY_STATE")) &&
          (now - lastManualZoneChangeTime > 45000UL)) {
        int startP = 0;
        while (startP < prevSlaves.length()) {
          int comma = prevSlaves.indexOf(',', startP);
          String oldSlaveMac = (comma == -1) ? prevSlaves.substring(startP) : prevSlaves.substring(startP, comma);
          oldSlaveMac.trim();
          if (oldSlaveMac.length() > 0 && slavesList.indexOf(oldSlaveMac) == -1) {
            for (int k = 0; k < radarSpeakerCount; k++) {
              if (radarSpeakers[k].mac == oldSlaveMac) {
                if (!radarSpeakers[k].isOffline && radarSpeakers[k].source == "STANDBY" &&
                    radarSpeakers[k].source != "BLUETOOTH" && radarSpeakers[k].source != "AUX_INPUT" &&
                    (radarSpeakers[k].lastRejoinAttempt == 0 || (now - radarSpeakers[k].lastRejoinAttempt > 60000UL))) {
                  radarSpeakers[k].lastRejoinAttempt = now;
                  String mMacClean = radarSpeakers[radarPollIndex].mac;
                  String sIp = radarSpeakers[k].ip;
                  String sMac = radarSpeakers[k].mac;
                  Serial.printf("[MULTIROOM AUTO-REJOIN] Slave '%s' (%s) dropped (RF glitch). Re-joining master '%s'...\n",
                                radarSpeakers[k].name.c_str(), sIp.c_str(), radarSpeakers[radarPollIndex].name.c_str());
                  extern void addSystemLog(const String& tag, const String& msg);
                  addSystemLog("ZONE", "🔗 Auto-Rejoin: '" + radarSpeakers[k].name + "' re-vinculada a Master '" + radarSpeakers[radarPollIndex].name + "'");
                  noteZoneJoin(sIp);
                  HTTPClient httpRejoin;
                  httpRejoin.begin("http://" + targetIp + ":8090/addZoneSlave");
                  httpRejoin.setTimeout(1500);
                  httpRejoin.addHeader("Content-Type", "text/xml");
                  httpRejoin.POST("<zone master=\"" + mMacClean + "\"><member ipaddress=\"" + sIp + "\">" + sMac + "</member></zone>");
                  httpRejoin.end();
                }
                break;
              }
            }
          }
          if (comma == -1) break;
          startP = comma + 1;
        }
      }

      if (memberCount > 1) {

        for (int k = 0; k < radarSpeakerCount; k++) {
          String kmac = radarSpeakers[k].mac;
          if (kmac == "") continue;
          if (kmac == mMac) {
            radarSpeakers[k].isMaster = true;
            radarSpeakers[k].isSlave = false;
            radarSpeakers[k].masterMac = mMac;
            radarSpeakers[k].slaves = slavesList;
          } else if (slavesList.indexOf(kmac) != -1) {
            radarSpeakers[k].isMaster = false;
            radarSpeakers[k].isSlave = true;
            radarSpeakers[k].masterMac = mMac;
            radarSpeakers[k].slaves = "";
          }
        }
      } else if (radarSpeakers[radarPollIndex].mac.length() >= 6 &&
                 radarSpeakers[radarPollIndex].mac != "UNKNOWN" &&
                 mMac != radarSpeakers[radarPollIndex].mac) {

        radarSpeakers[radarPollIndex].isMaster = false;
        radarSpeakers[radarPollIndex].isSlave = true;
        radarSpeakers[radarPollIndex].masterMac = mMac;
        radarSpeakers[radarPollIndex].slaves = "";
      } else {

        if (radarSpeakers[radarPollIndex].isMaster) {
          for (int k = 0; k < radarSpeakerCount; k++) {
            if (radarSpeakers[k].masterMac == radarSpeakers[radarPollIndex].mac) {
              radarSpeakers[k].isSlave = false;
              radarSpeakers[k].masterMac = "";
            }
          }
        }
        radarSpeakers[radarPollIndex].isMaster = false;
        radarSpeakers[radarPollIndex].isSlave = false;
        radarSpeakers[radarPollIndex].masterMac = "";
        radarSpeakers[radarPollIndex].slaves = "";
      }
    } else {
      if (radarSpeakers[radarPollIndex].isMaster) {
        for (int k = 0; k < radarSpeakerCount; k++) {
          if (radarSpeakers[k].masterMac == radarSpeakers[radarPollIndex].mac) {
            radarSpeakers[k].isSlave = false;
            radarSpeakers[k].masterMac = "";
          }
        }
      }
      radarSpeakers[radarPollIndex].isMaster = false;
      radarSpeakers[radarPollIndex].isSlave = false;
      radarSpeakers[radarPollIndex].masterMac = "";
      radarSpeakers[radarPollIndex].slaves = "";
    }
  }
  http.end();
}

bool playStreamUpnp(const String& speakerIp, const String& streamUrl, const String& title = "Radio", const String& origin = "") {
  String cleanUrl = streamUrl;
  cleanUrl.trim();

  if (cleanUrl.startsWith("https://")) {
    int idxPort = cleanUrl.indexOf(":443/");
    if (idxPort != -1) {
      cleanUrl = cleanUrl.substring(0, idxPort) + cleanUrl.substring(idxPort + 4);
    }
    cleanUrl = "http://" + cleanUrl.substring(8);
  }

  Serial.printf("[UPNP AVTRANSPORT] Despachando stream a %s:8091: %s\n", speakerIp.c_str(), cleanUrl.c_str());

  int c1 = 0;
  {
    HTTPClient httpUri;
    httpUri.begin("http://" + speakerIp + ":8091/AVTransport/Control");
    httpUri.addHeader("Content-Type", "text/xml; charset=\"utf-8\"");
    httpUri.addHeader("SOAPAction", "\"urn:schemas-upnp-org:service:AVTransport:1#SetAVTransportURI\"");
    httpUri.setTimeout(3500);

    String escTitle = title;
    escTitle.replace("&", "&amp;");
    escTitle.replace("<", "&lt;");
    escTitle.replace(">", "&gt;");
    escTitle.replace("\"", "&quot;");

    String escUrl = cleanUrl;
    escUrl.replace("&", "&amp;");
    escUrl.replace("<", "&lt;");
    escUrl.replace(">", "&gt;");
    escUrl.replace("\"", "&quot;");

    String escOrigin = origin;
    escOrigin.trim();
    if (escOrigin.length() == 0) escOrigin = "Radio Internet";
    escOrigin.replace("&", "&amp;");
    escOrigin.replace("<", "&lt;");
    escOrigin.replace(">", "&gt;");
    escOrigin.replace("\"", "&quot;");

    String didlMeta = "&lt;DIDL-Lite xmlns=&quot;urn:schemas-upnp-org:metadata-1-0/DIDL-Lite/&quot; "
                      "xmlns:dc=&quot;http://purl.org/dc/elements/1.1/&quot; "
                      "xmlns:upnp=&quot;urn:schemas-upnp-org:metadata-1-0/upnp/&quot;&gt;"
                      "&lt;item id=&quot;0&quot; parentID=&quot;-1&quot; restricted=&quot;1&quot;&gt;"
                      "&lt;dc:title&gt;" + escTitle + "&lt;/dc:title&gt;"
                      "&lt;upnp:artist&gt;Radio Internet&lt;/upnp:artist&gt;"
                      "&lt;upnp:album&gt;" + escOrigin + "&lt;/upnp:album&gt;"
                      "&lt;upnp:class&gt;object.item.audioItem.audioBroadcast&lt;/upnp:class&gt;"
                      "&lt;res protocolInfo=&quot;http-get:*:audio/*:*&quot;&gt;" + escUrl + "&lt;/res&gt;"
                      "&lt;/item&gt;&lt;/DIDL-Lite&gt;";

    String setUriXml = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
                       "<s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\" s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\">\n"
                       "  <s:Body>\n"
                       "    <u:SetAVTransportURI xmlns:u=\"urn:schemas-upnp-org:service:AVTransport:1\">\n"
                       "      <InstanceID>0</InstanceID>\n"
                       "      <CurrentURI>" + escUrl + "</CurrentURI>\n"
                       "      <CurrentURIMetaData>" + didlMeta + "</CurrentURIMetaData>\n"
                       "    </u:SetAVTransportURI>\n"
                       "  </s:Body>\n"
                       "</s:Envelope>";

    c1 = httpUri.POST(setUriXml);
    httpUri.end();
  }

  if (c1 != 200) {
    Serial.printf("[UPNP AVTRANSPORT] SetAVTransportURI error (HTTP %d)\n", c1);
    return false;
  }

  delay(350);

  int c2 = 0;
  {
    HTTPClient httpPlay;
    httpPlay.begin("http://" + speakerIp + ":8091/AVTransport/Control");
    httpPlay.addHeader("Content-Type", "text/xml; charset=\"utf-8\"");
    httpPlay.addHeader("SOAPAction", "\"urn:schemas-upnp-org:service:AVTransport:1#Play\"");
    httpPlay.setTimeout(3500);

    String playXml = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
                     "<s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\" s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\">\n"
                     "  <s:Body>\n"
                     "    <u:Play xmlns:u=\"urn:schemas-upnp-org:service:AVTransport:1\">\n"
                     "      <InstanceID>0</InstanceID>\n"
                     "      <Speed>1</Speed>\n"
                     "    </u:Play>\n"
                     "  </s:Body>\n"
                     "</s:Envelope>";

    c2 = httpPlay.POST(playXml);
    httpPlay.end();
  }

  if (c2 == 200) {
    Serial.printf("[UPNP AVTRANSPORT] Playing stream '%s' on %s\n", title.c_str(), speakerIp.c_str());
    return true;
  } else {
    Serial.printf("[UPNP AVTRANSPORT] Play returned HTTP %d (SetURI was 200 OK)\n", c2);
    return (c1 == 200);
  }
}

static String stproLocArg(const String& loc, const String& key) {
  int a = (loc.indexOf("?" + key + "=") != -1) ? loc.indexOf("?" + key + "=") : loc.indexOf("&" + key + "=");
  if (a == -1) return "";
  a += key.length() + 2;
  int b = loc.indexOf('&', a);
  String v = loc.substring(a, b == -1 ? loc.length() : b), o = "";
  for (unsigned i = 0; i < v.length(); i++) {
    if (v[i] == '%' && i + 2 < v.length()) { o += (char)strtol(v.substring(i + 1, i + 3).c_str(), nullptr, 16); i += 2; }
    else o += (v[i] == '+') ? ' ' : v[i];
  }
  return o;
}
String stproStreamFromLocation(String loc, const String& speakerIp, String* outImg = nullptr) {
  loc.replace("&amp;", "&");
  if (outImg) *outImg = "";
  String base = "http://" + WiFi.localIP().toString() + "/";
  if (loc.startsWith(base + "station.mp3?")) {
    String o = stproLocArg(loc, "u");
    if (outImg) { String im = stproLocArg(loc, "i"); if (im.startsWith("http://") || im.startsWith("https://")) *outImg = im; }
    return (o.startsWith("http://") || o.startsWith("https://")) ? o : "";
  }
  if (loc.startsWith(base + "preset/") && loc.endsWith(".mp3")) {
    int slot = loc.substring((base + "preset/").length(), loc.length() - 4).toInt();
    if (slot < 1) return "";
    extern int getPresetsMode();
    String mac = getMacFromRadar(speakerIp);
    String saved = (getPresetsMode() == 1 && mac != "") ? getPresetBocina(mac, slot) : getVirtualPreset(slot);
    if ((saved.length() == 0 || saved == "|") && slot >= 11) saved = getVirtualPreset(slot / 11);
    extern void parsePresetFields(const String& saved, String& src, String& uri, String& name);
    String s, u, n;
    parsePresetFields(saved, s, u, n);
    if (outImg) { extern String getPresetImageUrl(const String& mac, int slot); *outImg = getPresetImageUrl(mac, slot); }
    return (s != "SPOTIFY" && (u.startsWith("http://") || u.startsWith("https://"))) ? u : "";
  }
  return "";
}

String stationTriggerUrl(const String& streamUrl, const String& title, const String& img = "") {
  String s = "http://" + WiFi.localIP().toString() + "/station.mp3?u=" + urlEncode(streamUrl) + "&n=" + urlEncode(title);
  if (img.startsWith("http://") || img.startsWith("https://")) s += "&i=" + urlEncode(img);
  return s;
}
static bool playRadioNativeSelect(const String& speakerIp, const String& streamUrl, const String& title, const String& img = "") {
  String loc = stationTriggerUrl(streamUrl, title, img);
  String xml = "<ContentItem source=\"LOCAL_INTERNET_RADIO\" type=\"stationurl\" location=\"" + escapeXmlString(loc) +
               "\" sourceAccount=\"\" isPresetable=\"true\"><itemName>" + escapeXmlString(title) + "</itemName></ContentItem>";
  HTTPClient h;
  h.begin("http://" + speakerIp + ":8090/select");
  h.setTimeout(4000);
  h.addHeader("Content-Type", "text/xml");
  int code = h.POST(xml);
  String resp = (code > 0) ? h.getString() : "";
  h.end();
  bool ok = (code == 200 && resp.indexOf("<errors") == -1 && resp.indexOf("<error ") == -1);
  addSystemLog("RADIO", "Radio '" + title + "' -> " + speakerIp + (ok ? " as NATIVE radio (can be saved as preset)" :
               " did not accept native radio (HTTP " + String(code) + "): using UPnP"));
  return ok;
}

bool playRadioWapiSelect(const String& speakerIp, const String& streamUrl, const String& title = "Radio", const String& origin = "", const String& img = "") {

  if (isN7FlagEnabled(3 ) && (streamUrl.startsWith("http://") || streamUrl.startsWith("https://"))) {
    String t = (origin.length() > 0) ? (title + " [" + origin + "]") : title;

    if (playRadioNativeSelect(speakerIp, streamUrl, t, img)) return true;
  }

  return playStreamUpnp(speakerIp, streamUrl, title, origin);
}

struct PendingSpotifyJob {
  String ip;
  String uri;
  int vol;
  bool isPhysical;
};
static std::vector<PendingSpotifyJob> pendingSpotifyQueue;
#define MAX_PENDING_SPOTIFY_JOBS 8

void enqueueSpotifyPlay(const String& ip, const String& uri, int vol, bool isPhysical) {
  if (ip.length() < 7 || uri == "") return;
  notePresetSelectionForZone(ip);
  for (auto& job : pendingSpotifyQueue) {
    if (job.ip == ip) {
      job.uri = uri;
      job.vol = vol;
      job.isPhysical = isPhysical;
      return;
    }
  }
  if (pendingSpotifyQueue.size() >= MAX_PENDING_SPOTIFY_JOBS) {
    Serial.printf("[SPOTIFY QUEUE] Queue full. Dropping the oldest job (%s).\n", pendingSpotifyQueue.front().ip.c_str());
    pendingSpotifyQueue.erase(pendingSpotifyQueue.begin());
  }
  pendingSpotifyQueue.push_back({ ip, uri, vol, isPhysical });
}

bool dissolveZoneOnSpeaker(const String& ip);
void liberateIfSlaveOfOtherMaster(const String& speakerIp);
void powerOffZoneSlaves(const String& masterIp);

void applySafeVolumeToStandbySpeakers(int safeLvl) {
  if (safeLvl <= 0 || safeLvl > 100) return;
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (!radarSpeakers[i].isOffline && radarSpeakers[i].source == "STANDBY") {
      String ip = radarSpeakers[i].ip;
      if (ip.length() >= 7) {
        Serial.printf("[COMFORT] Speaker in STANDBY '%s' (%s): setting safe volume to %d%%\n",
                      radarSpeakers[i].name.c_str(), ip.c_str(), safeLvl);
        HTTPClient httpSafe;
        httpSafe.begin("http://" + ip + ":8090/volume");
        httpSafe.setTimeout(800);
        httpSafe.addHeader("Content-Type", "text/xml");
        httpSafe.POST("<volume>" + String(safeLvl) + "</volume>");
        httpSafe.end();
      }
    }
  }
}

void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac, bool isPhysical) {
  static unsigned long lastTriggerTime = 0;
  static int lastTriggerSlot = 0;
  static String lastTriggerIp = "";

  unsigned long now = millis();
  if (lastTriggerSlot == presetId && lastTriggerIp == speakerIp && (now - lastTriggerTime < 6500)) {
    Serial.printf("[TRIGGER] Ignoring repeated trigger for slot %d on %s (<6.5 s)\n", presetId, speakerIp.c_str());
    return;
  }
  lastTriggerTime = now;
  lastTriggerSlot = presetId;
  lastTriggerIp = speakerIp;

  notePresetSelectionForZone(speakerIp);
  setSpeakerActivePreset(speakerIp, presetId);
  extern int getPresetsMode();
  extern String getPresetBocina(String mac, int num);
  String spkMac = (explicitMac != "") ? explicitMac : getMacFromRadar(speakerIp);
  if (spkMac.length() >= 6) setSpeakerActivePreset(spkMac, presetId);

  if (presetId >= 1 && presetId <= 6 && speakerIp.length() >= 7 && speakerPresetIsNative(speakerIp, presetId)) {
    liberateIfSlaveOfOtherMaster(speakerIp);

    if (boseNativePressPreset(speakerIp, presetId)) {
      extern String getCommandOrigin(const String& speakerIp);
      extern void queuePlaybackVerify(const String& ip, const String& label);
      queuePlaybackVerify(speakerIp, "Native preset " + String(presetId) + " on " + speakerIp + " [" + getCommandOrigin(speakerIp) + "]");
      return;
    }
  }
  String saved = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, presetId) : getVirtualPreset(presetId);

  if ((saved == "" || saved == "|") && presetId >= 11 && presetId <= 66 && presetId % 11 == 0) {
    int baseSlot = presetId / 11;
    String baseSaved = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, baseSlot) : getVirtualPreset(baseSlot);
    if (baseSaved != "" && baseSaved != "|") {
      Serial.printf("[TRIGGER] Double-tap slot %d empty: playing single slot %d.\n", presetId, baseSlot);
      addSystemLog("PRESET", "Double tap: slot " + String(presetId) + " empty on " + speakerIp + " -> using slot " + String(baseSlot));
      saved = baseSaved;
      presetId = baseSlot;
      setSpeakerActivePreset(speakerIp, presetId);
      if (spkMac.length() >= 6) setSpeakerActivePreset(spkMac, presetId);
    }
  }
  if (saved == "" || saved == "|") {
    Serial.printf("[TRIGGER] Preset %d is empty.\n", presetId);
    return;
  }

  int split1 = saved.indexOf('|');
  String source = saved.substring(0, split1);
  String rest = saved.substring(split1 + 1);
  int split2 = rest.indexOf('|');
  String uri = (split2 != -1) ? rest.substring(0, split2) : rest;

  String remaining = (split2 != -1) ? rest.substring(split2 + 1) : ("Preset " + String(presetId));
  int split3 = remaining.indexOf('|');
  String name = (split3 != -1) ? remaining.substring(0, split3) : remaining;
  int volume = (split3 != -1) ? remaining.substring(split3 + 1).toInt() : 0;

  Serial.printf("[TRIGGER] Playing preset %d (%s) on %s: '%s' (Vol: %d)\n",
                presetId, source.c_str(), speakerIp.c_str(), name.c_str(), volume);

  extern bool isSafeVolumeEnabled();
  extern int getSafeVolumeLevel();
  bool inStandby = isSpeakerInStandby(speakerIp);

  if (source == "SPOTIFY") {

    enqueueSpotifyPlay(speakerIp, uri, volume, isPhysical);
  } else if (source != "" && source != "EMPTY") {

    if (!inStandby && volume > 0 && volume <= 100) {
      HTTPClient httpVol;
      httpVol.begin("http://" + speakerIp + ":8090/volume");
      httpVol.setTimeout(800);
      httpVol.addHeader("Content-Type", "text/xml");
      httpVol.POST("<volume>" + String(volume) + "</volume>");
      httpVol.end();
    }

    liberateIfSlaveOfOtherMaster(speakerIp);

    extern String getPresetImageUrl(const String& mac, int slot);
    playRadioWapiSelect(speakerIp, uri, name, "", getPresetImageUrl(spkMac, presetId));

    extern String getCommandOrigin(const String& speakerIp);
    extern void queuePlaybackVerify(const String& ip, const String& label);
    addSystemLog("RADIO", "Preset " + String(presetId) + " '" + name + "' (" + source + ") -> " + speakerIp + " [" + getCommandOrigin(speakerIp) + "]");
    queuePlaybackVerify(speakerIp, "Radio '" + name + "' on " + speakerIp + " [" + getCommandOrigin(speakerIp) + "]");
  }
}

void triggerPresetPlayback(int presetId, String speakerIp, const String& explicitMac) {
  triggerPresetPlayback(presetId, speakerIp, explicitMac, false);
}

void triggerPresetPlayback(int presetId, String speakerIp) {
  triggerPresetPlayback(presetId, speakerIp, "", false);
}

bool dissolveZoneOnSpeaker(const String& ip) {
  if (ip.length() < 7 || ip == "UNKNOWN") return false;

  HTTPClient httpGetZ;
  httpGetZ.begin("http://" + ip + ":8090/getZone");
  httpGetZ.setTimeout(1200);
  int zCode = httpGetZ.GET();
  if (zCode != 200) {
    httpGetZ.end();
    return false;
  }

  String zXml = httpGetZ.getString();
  httpGetZ.end();

  int mPos = zXml.indexOf("master=\"");
  if (mPos == -1) mPos = zXml.indexOf("master='");
  if (mPos == -1) return false;

  int mEnd = zXml.indexOf("\"", mPos + 8);
  if (mEnd == -1) mEnd = zXml.indexOf("'", mPos + 8);
  if (mEnd == -1) return false;

  String masterMac = zXml.substring(mPos + 8, mEnd);
  masterMac.replace(":", "");
  masterMac.toUpperCase();
  if (masterMac.length() == 0) return false;

  String memIps[6];
  String memMacs[6];
  int memCount = 0;

  int memPos = 0;
  while ((memPos = zXml.indexOf("<member", memPos)) != -1 && memCount < 6) {
    int ipPos = zXml.indexOf("ipaddress=\"", memPos);
    if (ipPos == -1) ipPos = zXml.indexOf("ipaddress='", memPos);
    if (ipPos == -1) break;

    int ipEnd = zXml.indexOf("\"", ipPos + 11);
    if (ipEnd == -1) ipEnd = zXml.indexOf("'", ipPos + 11);
    if (ipEnd == -1) break;

    String mIp = zXml.substring(ipPos + 11, ipEnd);
    int tagClose = zXml.indexOf('>', ipEnd);
    int tagEnd = zXml.indexOf("</member>", tagClose);
    if (tagClose == -1 || tagEnd == -1) break;

    String mMac = zXml.substring(tagClose + 1, tagEnd);
    mMac.replace(":", "");
    mMac.trim();
    mMac.toUpperCase();

    memIps[memCount] = mIp;
    memMacs[memCount] = mMac;
    memCount++;
    memPos = tagEnd + 9;
  }

  if (memCount == 0) return false;

  String masterIp = "";
  for (int i = 0; i < memCount; i++) {
    if (memMacs[i] == masterMac) {
      masterIp = memIps[i];
      break;
    }
  }
  if (masterIp == "") masterIp = ip;

  bool dissolved = false;
  if (ip == masterIp) {

    if (memCount > 1) {
      Serial.printf("[LINK NODE AUTO-RELEASE] clearZone on master %s (%d slaves)\n", masterIp.c_str(), memCount - 1);
      HTTPClient httpRem;
      httpRem.begin("http://" + masterIp + ":8090/setZone");
      httpRem.setTimeout(1200);
      httpRem.addHeader("Content-Type", "text/xml");
      int c = httpRem.POST("<zone master=\"" + masterMac + "\" />");
      httpRem.end();
      dissolved = true;
      if (c == 200) {
        lastManualZoneChangeTime = millis();
        for (int i = 0; i < memCount; i++) {
          if (memIps[i] != masterIp) releaseOrphanSlave(memIps[i], memMacs[i], masterIp, masterMac);
        }
        radarApplyZoneXml(masterIp, "<zone />", true);
      }
    }
  } else {
    String slaveMac = "";
    for (int i = 0; i < memCount; i++) {
      if (memIps[i] == ip) { slaveMac = memMacs[i]; break; }
    }
    if (slaveMac != "") {

      int mR = radarIdxByMac(masterMac);

      bool onlyOne = (mR >= 0) && radarSpeakers[mR].isMaster && radarSpeakers[mR].slaves == slaveMac;
      Serial.printf("[LINK NODE AUTO-RELEASE] Slave %s leaving master %s\n", ip.c_str(), masterIp.c_str());
      HTTPClient httpRem;
      httpRem.begin("http://" + masterIp + (onlyOne ? ":8090/setZone" : ":8090/removeZoneSlave"));
      httpRem.setTimeout(1200);
      httpRem.addHeader("Content-Type", "text/xml");
      int c = httpRem.POST(onlyOne ? ("<zone master=\"" + masterMac + "\" />")
                                   : ("<zone master=\"" + masterMac + "\"><member ipaddress=\"" + masterIp + "\">" + masterMac +
                                      "</member><member ipaddress=\"" + ip + "\">" + slaveMac + "</member></zone>"));
      httpRem.end();
      dissolved = true;
      if (c == 200) {
        lastManualZoneChangeTime = millis();
        if (onlyOne) releaseOrphanSlave(ip, slaveMac, masterIp, masterMac);
        int sR = radarIdxByIp(ip);
        if (sR >= 0) radarFreeSlave(sR);
        if (mR >= 0) {
          radarSpeakers[mR].slaves = csvRemoveItem(radarSpeakers[mR].slaves, slaveMac);
          if (radarSpeakers[mR].slaves.length() == 0) { radarSpeakers[mR].isMaster = false; radarSpeakers[mR].masterMac = ""; }
        }
      }
    }
  }

  return dissolved;
}

void liberateIfSlaveOfOtherMaster(const String& speakerIp) {
  if (speakerIp.length() < 7 || speakerIp == "UNKNOWN") return;

  String targetMasterMac = "";
  HTTPClient httpGetZ;
  httpGetZ.begin("http://" + speakerIp + ":8090/getZone");
  httpGetZ.setTimeout(1200);
  if (httpGetZ.GET() == 200) {
    String zXml = httpGetZ.getString();
    int mPos = zXml.indexOf("master=\"");
    if (mPos == -1) mPos = zXml.indexOf("master='");
    if (mPos != -1) {
      int mEnd = zXml.indexOf("\"", mPos + 8);
      if (mEnd == -1) mEnd = zXml.indexOf("'", mPos + 8);
      if (mEnd != -1) {
        targetMasterMac = zXml.substring(mPos + 8, mEnd);
        targetMasterMac.replace(":", "");
        targetMasterMac.toUpperCase();
      }
    }
  }
  httpGetZ.end();

  if (targetMasterMac.length() == 0) return;

  String targetMac = "";
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].ip == speakerIp) {
      targetMac = radarSpeakers[k].mac;
      break;
    }
  }

  if (targetMac == "") {
    HTTPClient httpInfo;
    httpInfo.begin("http://" + speakerIp + ":8090/info");
    httpInfo.setTimeout(1000);
    if (httpInfo.GET() == 200) {
      String inf = httpInfo.getString();
      int mIdx = inf.indexOf("deviceID=\"");
      if (mIdx != -1) {
        int mEnd = inf.indexOf("\"", mIdx + 10);
        if (mEnd != -1) {
          targetMac = inf.substring(mIdx + 10, mEnd);
          targetMac.replace(":", "");
          targetMac.toUpperCase();
        }
      }
    }
    httpInfo.end();
  }

  bool isMasterOfActiveZone = (targetMasterMac.length() > 0 && targetMac.length() > 0 && targetMasterMac == targetMac);
  bool isSlaveOfOtherMaster = (targetMasterMac.length() > 0 && targetMac.length() > 0 && targetMasterMac != targetMac);

  if (isSlaveOfOtherMaster) {
    Serial.printf("[MULTIROOM PRESET] %s is a slave of %s. Releasing it to play its own preset...\n", speakerIp.c_str(), targetMasterMac.c_str());
    dissolveZoneOnSpeaker(speakerIp);
  } else if (isMasterOfActiveZone) {
    Serial.printf("[MULTIROOM PRESET] %s is master of an active zone. Keeping the zone so all slaves follow.\n", speakerIp.c_str());
  }
}

void handleSpeakerSwitchedToLocalSource(const String& speakerIp) {
  lastManualZoneChangeTime = millis();
  if (speakerIp.length() < 7 || speakerIp == "UNKNOWN") return;

  bool anyActiveZone = false;
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].isMaster && radarSpeakers[i].slaves.length() > 0) {
      anyActiveZone = true;
      break;
    }
  }
  if (!anyActiveZone) return;

  extern String getMacFromRadar(const String& ip);
  extern String getStoredMacForIp(const String& ip);
  String spkMac = normalizeMacStr(getMacFromRadar(speakerIp));
  if (spkMac.length() < 6) spkMac = getStoredMacForIp(speakerIp);

  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == speakerIp && radarSpeakers[i].isMaster && radarSpeakers[i].slaves.length() > 0) {
      Serial.printf("[LINK NODE AUTO-HEALING] Master %s switched to a local source (Bluetooth/AUX). Dissolving the zone...\n", speakerIp.c_str());
      extern void addSystemLog(const String& tag, const String& msg);
      addSystemLog("ZONE", "👑 Master " + speakerIp + " switched to Bluetooth/AUX. Dissolving the zone to protect the slaves.");
      dissolveZoneOnSpeaker(speakerIp);
      return;
    }
  }

  String masterIp = "";
  String masterMac = "";

  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].isMaster && radarSpeakers[i].slaves.length() > 0) {
      if ((spkMac.length() >= 6 && radarSpeakers[i].slaves.indexOf(spkMac) != -1) ||
          radarSpeakers[i].slaves.indexOf(speakerIp) != -1) {
        masterIp = radarSpeakers[i].ip;
        masterMac = radarSpeakers[i].mac;
        break;
      }
    }
  }

  if (masterIp != "" && masterMac != "") {
    masterMac.replace(":", "");
    masterMac.toUpperCase();
    Serial.printf("[LINK NODE AUTO-HEALING] Slave %s (%s) switched to Bluetooth/TV. Removed from master %s (%s) cleanly.\n",
                  speakerIp.c_str(), spkMac.c_str(), masterIp.c_str(), masterMac.c_str());
    extern void addSystemLog(const String& tag, const String& msg);
    addSystemLog("ZONE", "🛡️ Slave " + speakerIp + " switched to Bluetooth/TV. Removed from master " + masterIp + " cleanly.");

    HTTPClient httpRem;
    httpRem.begin("http://" + masterIp + ":8090/removeZoneSlave");
    httpRem.setTimeout(1200);
    httpRem.addHeader("Content-Type", "text/xml");
    httpRem.POST("<zone master=\"" + masterMac + "\"><member ipaddress=\"" + speakerIp + "\">" + spkMac + "</member></zone>");
    httpRem.end();

    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].ip == speakerIp) {
        radarSpeakers[i].isSlave = false;
        radarSpeakers[i].masterMac = "";
      } else if (radarSpeakers[i].ip == masterIp) {
        if (spkMac.length() >= 6) {
          int sPos = radarSpeakers[i].slaves.indexOf(spkMac);
          if (sPos != -1) {
            int sEnd = radarSpeakers[i].slaves.indexOf(',', sPos);
            if (sEnd != -1) radarSpeakers[i].slaves.remove(sPos, sEnd - sPos + 1);
            else if (sPos > 0) radarSpeakers[i].slaves.remove(sPos - 1);
            else radarSpeakers[i].slaves = "";
          }
        }
      }
    }
  }
}

void powerOffZoneSlaves(const String& masterIp) {
  if (masterIp.length() < 7 || masterIp == "UNKNOWN") return;

  HTTPClient httpGetZ;
  httpGetZ.begin("http://" + masterIp + ":8090/getZone");
  httpGetZ.setTimeout(1200);
  if (httpGetZ.GET() != 200) {
    httpGetZ.end();
    return;
  }

  String zXml = httpGetZ.getString();
  httpGetZ.end();

  int mPos = zXml.indexOf("master=\"");
  if (mPos == -1) mPos = zXml.indexOf("master='");
  if (mPos == -1) return;

  int mEnd = zXml.indexOf("\"", mPos + 8);
  if (mEnd == -1) mEnd = zXml.indexOf("'", mPos + 8);
  if (mEnd == -1) return;

  String masterMac = zXml.substring(mPos + 8, mEnd);
  masterMac.replace(":", "");
  masterMac.toUpperCase();

  String targetMac = "";
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].ip == masterIp) {
      targetMac = radarSpeakers[k].mac;
      break;
    }
  }

  if (targetMac != "" && targetMac != masterMac) {
    return;
  }

  int memPos = 0;
  while ((memPos = zXml.indexOf("<member", memPos)) != -1) {
    int ipPos = zXml.indexOf("ipaddress=\"", memPos);
    if (ipPos == -1) ipPos = zXml.indexOf("ipaddress='", memPos);
    if (ipPos == -1) break;

    int ipEnd = zXml.indexOf("\"", ipPos + 11);
    if (ipEnd == -1) ipEnd = zXml.indexOf("'", ipPos + 11);
    if (ipEnd == -1) break;

    String slaveIp = zXml.substring(ipPos + 11, ipEnd);
    int tagClose = zXml.indexOf('>', ipEnd);
    int tagEnd = zXml.indexOf("</member>", tagClose);
    if (tagClose == -1 || tagEnd == -1) break;

    if (slaveIp != masterIp && slaveIp.length() >= 7) {
      Serial.printf("[LINK NODE ZONE POWER] Turning off slave %s together with master %s...\n", slaveIp.c_str(), masterIp.c_str());
      HTTPClient httpPwr;
      httpPwr.begin("http://" + slaveIp + ":8090/key");
      httpPwr.setTimeout(1000);
      httpPwr.addHeader("Content-Type", "text/xml");
      httpPwr.POST("<key state=\"press\" sender=\"Gabbo\">POWER</key>");
      httpPwr.end();
      delay(60);
      httpPwr.begin("http://" + slaveIp + ":8090/key");
      httpPwr.setTimeout(1000);
      httpPwr.addHeader("Content-Type", "text/xml");
      httpPwr.POST("<key state=\"release\" sender=\"Gabbo\">POWER</key>");
      httpPwr.end();
    }
    memPos = tagEnd + 9;
  }
}

void handleSpotifyTakeover(const String& newTargetIp) {
  if (newTargetIp.length() < 7 || newTargetIp == "UNKNOWN") return;

  String targetMasterMac = "";
  String targetZoneXml = "";
  HTTPClient httpGetZ;
  httpGetZ.begin("http://" + newTargetIp + ":8090/getZone");
  httpGetZ.setTimeout(1200);
  if (httpGetZ.GET() == 200) {
    targetZoneXml = httpGetZ.getString();
    int mPos = targetZoneXml.indexOf("master=\"");
    if (mPos == -1) mPos = targetZoneXml.indexOf("master='");
    if (mPos != -1) {
      int mEnd = targetZoneXml.indexOf("\"", mPos + 8);
      if (mEnd == -1) mEnd = targetZoneXml.indexOf("'", mPos + 8);
      if (mEnd != -1) {
        targetMasterMac = targetZoneXml.substring(mPos + 8, mEnd);
        targetMasterMac.replace(":", "");
        targetMasterMac.toUpperCase();
      }
    }
  }
  httpGetZ.end();

  String targetMac = "";
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].ip == newTargetIp) {
      targetMac = radarSpeakers[k].mac;
      break;
    }
  }
  if (targetMac == "") {
    HTTPClient httpInfo;
    httpInfo.begin("http://" + newTargetIp + ":8090/info");
    httpInfo.setTimeout(1000);
    if (httpInfo.GET() == 200) {
      String inf = httpInfo.getString();
      int mIdx = inf.indexOf("deviceID=\"");
      if (mIdx != -1) {
        int mEnd = inf.indexOf("\"", mIdx + 10);
        if (mEnd != -1) {
          targetMac = inf.substring(mIdx + 10, mEnd);
          targetMac.replace(":", "");
          targetMac.toUpperCase();
        }
      }
    }
    httpInfo.end();
  }

  bool isMasterOfActiveZone = (targetMasterMac.length() > 0 && targetMac.length() > 0 && targetMasterMac == targetMac);
  bool isSlaveOfOtherMaster = (targetMasterMac.length() > 0 && targetMac.length() > 0 && targetMasterMac != targetMac);

  if (isMasterOfActiveZone) {
    Serial.printf("[SPOTIFY TAKEOVER] %s is master of an active zone. Keeping the slaves.\n", newTargetIp.c_str());
  } else if (isSlaveOfOtherMaster) {
    Serial.printf("[SPOTIFY TAKEOVER] %s was a slave of %s. Releasing it...\n", newTargetIp.c_str(), targetMasterMac.c_str());
    dissolveZoneOnSpeaker(newTargetIp);
  }

}

bool executeRoomHandoff(const String& fromIp, const String& toIp, String& outMsg) {
  if (fromIp.length() < 7 || toIp.length() < 7 || fromIp == toIp) {
    outMsg = String("Invalid IP addresses");
    return false;
  }

  Serial.printf("[ROOM HANDOFF] Transfer request: %s -> %s\n", fromIp.c_str(), toIp.c_str());

  HTTPClient httpNp;
  httpNp.begin("http://" + fromIp + ":8090/nowPlaying");
  httpNp.setTimeout(2200);
  int npCode = httpNp.GET();
  if (npCode != 200) {
    httpNp.end();
    outMsg = String("Could not reach the source speaker");
    Serial.printf("[ROOM HANDOFF] Could not reach %s (HTTP %d)\n", fromIp.c_str(), npCode);
    return false;
  }
  String npXml = httpNp.getString();
  httpNp.end();
  unsigned long hoCapMs = millis();

  String source = "";
  int sIdx = npXml.indexOf("source=\"");
  if (sIdx != -1) {
    int sEnd = npXml.indexOf("\"", sIdx + 8);
    if (sEnd != -1) source = npXml.substring(sIdx + 8, sEnd);
  }

  String playStatus = "";
  int psIdx = npXml.indexOf("<playStatus>");
  if (psIdx != -1) {
    int psEnd = npXml.indexOf("</playStatus>", psIdx + 12);
    if (psEnd != -1) playStatus = npXml.substring(psIdx + 12, psEnd);
  }

  Serial.printf("[ROOM HANDOFF] Source %s: source='%s' | state='%s'\n",
                fromIp.c_str(), source.c_str(), playStatus.c_str());

  if (source == "STANDBY" || source == "INVALID_SOURCE" || source == "") {
    outMsg = String("The source speaker is in standby");
    Serial.println("[ROOM HANDOFF] Source is idle or off.");
    return false;
  }

  int hoNativeSlot = 0;
  String hoSrcLoc = "";
  {
    int sl = npXml.indexOf("location=\"");
    hoSrcLoc = (sl != -1) ? npXml.substring(sl + 10, npXml.indexOf("\"", sl + 10)) : "";
  }

  String hoApiUri = "";
  long hoApiPos = 0;
  unsigned long hoApiMs = 0;
  if (source == "SPOTIFY" && npXml.indexOf("<trackID>spotify:track:") == -1) {
    extern String rsUriFromNp(const String& np, long extraMs);
    String npCtxUri = rsUriFromNp(npXml, 0);
    asegurarSpotifyToken();
    String js = "";
    int code = 0;
    for (int attempt = 0; attempt < 2 && spot_access != "" && npCtxUri.length(); attempt++) {
      WiFiClientSecure cs;
      cs.setInsecure();
      HTTPClient hp;
      hp.setTimeout(3000);
      hp.begin(cs, "https://api.spotify.com/v1/me/player");
      hp.addHeader("Authorization", "Bearer " + spot_access);
      code = hp.GET();
      if (code == 200) js = hp.getString();
      hp.end();
      if (code == 401 && spot_refresh != "" && attempt == 0) { refrescarSpotifyToken(); continue; }
      break;
    }
    hoApiMs = millis();
    String apiCtx = "", apiTrk = "";
    long apiPos = 0;
    int cp = js.indexOf("\"context\"");
    if (cp != -1) {
      int u = js.indexOf("\"uri\"", cp);
      int it = js.indexOf("\"item\"");
      if (u != -1 && (it == -1 || u < it)) {
        int q1 = js.indexOf('"', js.indexOf(':', u) + 1);
        apiCtx = js.substring(q1 + 1, js.indexOf('"', q1 + 1));
      }
    }
    int ip0 = js.indexOf("\"item\"");
    if (ip0 != -1) {
      int p = js.indexOf("\"spotify:track:", ip0);
      if (p != -1) apiTrk = js.substring(p + 1, js.indexOf('"', p + 1));
    }
    int pp = js.indexOf("\"progress_ms\"");
    if (pp != -1) apiPos = js.substring(js.indexOf(':', pp) + 1).toInt();
    if (apiCtx.length() && apiCtx == npCtxUri && apiTrk.length()) {
      hoApiUri = apiCtx + "#" + apiTrk;
      hoApiPos = apiPos;
      addSystemLog("HANDOFF", "source had no track/position -> taken from Spotify: " + apiTrk + " @" + String(apiPos / 1000) + " s");
    } else if (npCtxUri.length()) {
      addSystemLog("HANDOFF", "source had no track/position and Spotify did not help (HTTP " + String(code) +
                   (apiCtx.length() && apiCtx != npCtxUri ? ", other playlist" : "") + ") -> from the start");
    }
  }

  {
    HTTPClient httpDestNp;
    httpDestNp.begin("http://" + toIp + ":8090/nowPlaying");
    httpDestNp.setTimeout(1500);
    if (httpDestNp.GET() == 200) {
      String destNp = httpDestNp.getString();

      bool hoKnowsTrack = hoApiUri.length() > 0;
      if (!hoKnowsTrack && source == "SPOTIFY") {
        extern String rsUriFromNp(const String& np, long extraMs);
        hoKnowsTrack = rsUriFromNp(npXml, 0).indexOf('#') != -1;
      }

      bool hoSpotifyTransfer = (source == "SPOTIFY");
      (void)hoKnowsTrack;
      if (hoSpotifyTransfer) {
        addSystemLog("HANDOFF", toIp + " receives the session by native Spotify transfer (no POWER, no preset)");
      }
      if (!hoSpotifyTransfer && source == "SPOTIFY" && hoSrcLoc.length() && !hoKnowsTrack) hoNativeSlot = nativePresetSlotForLocation(toIp, hoSrcLoc);
      extern bool boseSelectPresetHttp(const String& ip, int slot, int* codeOut);
      if (hoNativeSlot > 0 && !boseSelectPresetHttp(toIp, hoNativeSlot, nullptr)) hoNativeSlot = 0;

      if (!hoSpotifyTransfer && source == "SPOTIFY" && hoNativeSlot == 0) {
        extern String rsUriFromNp(const String& np, long extraMs);
        if (rsUriFromNp(npXml, 0).length()) hoNativeSlot = -1;
      }
      if (hoSpotifyTransfer) {

      } else if (hoNativeSlot == -1) {
        addSystemLog("HANDOFF", toIp + " wakes with a direct Play of what was playing (no POWER)");
      } else if (hoNativeSlot > 0) {
        addSystemLog("HANDOFF", toIp + " wakes with its native preset " + String(hoNativeSlot) + " (same content as the source, no POWER)");
      } else if (destNp.indexOf("source=\"STANDBY\"") != -1) {
        hoNativeSlot = 0;
        Serial.printf("[ROOM HANDOFF] Waking target %s...\n", toIp.c_str());
        HTTPClient httpKey;
        httpKey.begin("http://" + toIp + ":8090/key");
        httpKey.addHeader("Content-Type", "text/xml");
        httpKey.POST("<key state=\"press\" sender=\"Gabbo\">POWER</key>");
        httpKey.end();
        delay(60);
        httpKey.begin("http://" + toIp + ":8090/key");
        httpKey.addHeader("Content-Type", "text/xml");
        httpKey.POST("<key state=\"release\" sender=\"Gabbo\">POWER</key>");
        httpKey.end();
        delay(1500);
      }
    }
    httpDestNp.end();
  }

  bool transferSuccess = false;

  if (source == "SPOTIFY" && hoNativeSlot != 0) {
    extern String rsUriFromNp(const String& np, long extraMs);
    String want = rsUriFromNp(npXml, (long)(millis() - hoCapMs) + 4000L);
    if (hoApiUri.length()) {
      long p = hoApiPos + (long)(millis() - hoApiMs) + 4000L - 2000L;
      if (p < 0) p = 0;
      want = hoApiUri + "@" + String(p);
    }
    if (want.length()) {
      extern void noteCommandOrigin(const String& speakerIp, const String& origin);
      noteCommandOrigin(toIp, "Handoff (align track and position)");

      enqueueSpotifyPlay(toIp, want, 0, hoNativeSlot == -1);
    }
    transferSuccess = true;
    addSystemLog("HANDOFF", "Spotify " + fromIp + " -> " + toIp +
                 (hoNativeSlot > 0 ? (" by native preset " + String(hoNativeSlot)) : String(" by direct Play (no POWER)")) +
                 (want.length() ? (" + alineado a " + want) : String("")));
  }
  else if (source == "SPOTIFY") {
    handleSpotifyTakeover(toIp);

    String hwDevId = "", hwName = "", hwUser = "";
    getSpeakerZeroConfInfo(toIp, hwDevId, hwName, hwUser);

    if (hwUser != "" && (spot_user == "" || spot_user == "Bose")) {
      spot_user = hwUser;
      preferencias.putString("s_user", hwUser);
      Serial.printf("[ROOM HANDOFF] Spotify user taken from the speaker: '%s'\n", spot_user.c_str());
    }

    if (hwUser == "") {
      Serial.printf("[ROOM HANDOFF] Activating eSDK on %s via ZeroConf...\n", toIp.c_str());
      primeZeroConfSpotify(toIp);
      delay(400);
      getSpeakerZeroConfInfo(toIp, hwDevId, hwName, hwUser);
    }

    for (int w = 0; w < 6 && hwDevId.length() == 0; w++) {
      delay(1000);
      if (w == 2) primeZeroConfSpotify(toIp);
      getSpeakerZeroConfInfo(toIp, hwDevId, hwName, hwUser);
    }
    if (hwDevId.length() == 0) outMsg = String("The target speaker's Spotify did not answer");

    asegurarSpotifyToken();

    if (spot_access != "") {
      auto putTransfer = [&](const String& targetDev) -> int {
        WiFiClientSecure client;
        client.setInsecure();
        client.setTimeout(6);
        HTTPClient httpSpot;
        httpSpot.setTimeout(6000);
        httpSpot.begin(client, "https://api.spotify.com/v1/me/player");
        httpSpot.addHeader("Authorization", "Bearer " + spot_access);
        httpSpot.addHeader("Content-Type", "application/json");
        String body = "{\"device_ids\":[\"" + targetDev + "\"],\"play\":true}";
        int code = httpSpot.PUT(body);
        httpSpot.end();
        return code;
      };

      int pCode = 0;
      if (hwDevId.length() > 0) {
        pCode = putTransfer(hwDevId);
        Serial.printf("[ROOM HANDOFF] PUT /v1/me/player dev '%s' -> HTTP %d\n", hwDevId.c_str(), pCode);
      }

      if ((pCode == 401 || hwDevId == "") && spot_refresh != "") {
        refrescarSpotifyToken();
        if (hwDevId.length() > 0) pCode = putTransfer(hwDevId);
      }

      if (pCode == 404 && hwDevId.length() > 0) {
        Serial.printf("[ROOM HANDOFF] 404 on target %s. Waking eSDK via ZeroConf...\n", toIp.c_str());
        primeZeroConfSpotify(toIp, true);
        delay(1200);
        pCode = putTransfer(hwDevId);
      }

      addSystemLog("HANDOFF", "Transferencia nativa Spotify " + fromIp + " -> " + toIp + " -> HTTP " + String(pCode) +
                   (hwDevId.length() ? "" : " (target without deviceID)"));
      if (pCode == 200 || pCode == 204) {
        transferSuccess = true;

        lastSpotifyIntentIp = toIp;
        lastSpotifyIntentMs = millis();
        delay(700);
      } else if (outMsg == "") {
        outMsg = String("Spotify rejected the transfer (HTTP ") + String(pCode) + ")";
      }
    }

    if (!transferSuccess) {
      extern String rsUriFromNp(const String& np, long extraMs);
      String want = rsUriFromNp(npXml, (long)(millis() - hoCapMs) + 2000L);
      if (hoApiUri.length()) want = hoApiUri + "@" + String(hoApiPos + (long)(millis() - hoApiMs));
      if (want.length()) {
        extern void noteCommandOrigin(const String& speakerIp, const String& origin);
        noteCommandOrigin(toIp, "Handoff fallback (align track and position)");
        enqueueSpotifyPlay(toIp, want, 0, true);
        transferSuccess = true;
        outMsg = "";
        addSystemLog("HANDOFF", "Fallback: Play aligned to " + want + " (no POWER)");
      }
    }

    if (!transferSuccess) {
      int lI = npXml.indexOf("location=\"");
      String loc = (lI != -1) ? npXml.substring(lI + 10, npXml.indexOf("\"", lI + 10)) : "";
      int slot = nativePresetSlotForLocation(toIp, loc);
      if (slot > 0) {
        dissolveZoneOnSpeaker(toIp);
        if (boseNativePressPreset(toIp, slot)) {
          transferSuccess = true; outMsg = "";
          addSystemLog("HANDOFF", "Web API did not transfer: " + toIp + " plays its native preset " + String(slot) + " (selectPreset)");
        }
      }
    }

    if (transferSuccess) {
      int sl = npXml.indexOf("location=\"");
      String srcLoc = (sl != -1) ? npXml.substring(sl + 10, npXml.indexOf("\"", sl + 10)) : "";
      if (srcLoc.length()) {

        String dnp = "";
        for (int chk = 0; chk < 2; chk++) {
          delay(chk == 0 ? 2500 : 9500);
          HTTPClient hd;
          hd.begin("http://" + toIp + ":8090/nowPlaying");
          hd.setTimeout(1500);
          dnp = (hd.GET() == 200) ? hd.getString() : "";
          hd.end();
          if (dnp.length() && dnp.indexOf(srcLoc) == -1) break;
        }
        if (dnp.length() && dnp.indexOf(srcLoc) == -1) {
          extern String rsUriFromNp(const String& np, long extraMs);
          String want = rsUriFromNp(npXml, (long)(millis() - hoCapMs));
          if (want.length()) {
            extern void noteCommandOrigin(const String& speakerIp, const String& origin);
            noteCommandOrigin(toIp, "Handoff (force what was playing)");
            enqueueSpotifyPlay(toIp, want, 0, false);
            addSystemLog("HANDOFF", "Target " + toIp + " started its own content: forcing what was playing on " + fromIp + " -> " + want);
          }
        }
      }
    }
  }

  else {
    int locIdx = npXml.indexOf("location=\"");
    String location = "";
    if (locIdx != -1) {
      int locEnd = npXml.indexOf("\"", locIdx + 10);
      if (locEnd != -1) location = npXml.substring(locIdx + 10, locEnd);
    }

    String itemName = "Radio";
    int nIdx = npXml.indexOf("<itemName>");
    if (nIdx != -1) {
      int nEnd = npXml.indexOf("</itemName>", nIdx + 10);
      if (nEnd != -1) itemName = npXml.substring(nIdx + 10, nEnd);
    }
    if (itemName == "Radio") {
      int stIdx = npXml.indexOf("<stationName>");
      if (stIdx != -1) {
        int stEnd = npXml.indexOf("</stationName>", stIdx + 13);
        if (stEnd != -1) itemName = npXml.substring(stIdx + 13, stEnd);
      }
    }

    if (location.length() > 0) {
      Serial.printf("[ROOM HANDOFF] 📻 Transfiriendo emisora '%s' -> %s\n", itemName.c_str(), toIp.c_str());
      dissolveZoneOnSpeaker(toIp);

      int nSlot = nativePresetSlotForLocation(toIp, location);
      if (!(nSlot > 0 && boseNativePressPreset(toIp, nSlot))) playRadioWapiSelect(toIp, location, itemName);
      transferSuccess = true;
      delay(1100);
    } else {
      outMsg = String("No stream found on the source speaker");
    }
  }

  {
    extern void blockLongPressDetection(const String& ip, unsigned long ms);
    blockLongPressDetection(fromIp, 30000UL);
    blockLongPressDetection(toIp, 30000UL);
  }
  if (transferSuccess) {

    extern void scheduleHandoffRecheck(const String& ip);
    if (source == "SPOTIFY") scheduleHandoffRecheck(toIp);
    Serial.printf("[ROOM HANDOFF] Turning off source speaker %s...\n", fromIp.c_str());
    dissolveZoneOnSpeaker(fromIp);

    {
      HTTPClient hOrig;
      hOrig.begin("http://" + fromIp + ":8090/nowPlaying");
      hOrig.setTimeout(1500);
      String oNp = (hOrig.GET() == 200) ? hOrig.getString() : String("");
      hOrig.end();
      if (oNp.indexOf("source=\"STANDBY\"") != -1) {
        addSystemLog("HANDOFF", "source " + fromIp + " already in STANDBY -> left alone");
      } else {
        extern bool sendSpeakerStandby(const String& ip);
        if (!sendSpeakerStandby(fromIp)) {
          HTTPClient httpKey;
          httpKey.begin("http://" + fromIp + ":8090/key");
          httpKey.addHeader("Content-Type", "text/xml");
          httpKey.POST("<key state=\"press\" sender=\"Gabbo\">POWER</key>");
          httpKey.end();
          delay(50);
          httpKey.begin("http://" + fromIp + ":8090/key");
          httpKey.addHeader("Content-Type", "text/xml");
          httpKey.POST("<key state=\"release\" sender=\"Gabbo\">POWER</key>");
          httpKey.end();
          addSystemLog("HANDOFF", "source " + fromIp + ": /standby did not answer -> POWER");
        }
      }
    }

    outMsg = "OK";
    return true;
  }

  if (outMsg == "") outMsg = String("Transfer failed");
  return false;
}

void checkSleepTimer() {
  if (speakerSleepTargets.empty()) return;
  unsigned long nowMs = millis();
  std::vector<String> expiredIps;
  for (auto const& pair : speakerSleepTargets) {
    if ((long)(nowMs - pair.second) >= 0) {
      expiredIps.push_back(pair.first);
    }
  }
  for (const String& targetIp : expiredIps) {
    speakerSleepTargets.erase(targetIp);

    int alarmMinutes = 0;
    {
      auto aIt = alarmAutoOffArmed.find(targetIp);
      if (aIt != alarmAutoOffArmed.end()) {
        alarmMinutes = aIt->second.minutes;
        alarmAutoOffArmed.erase(aIt);
      }
    }

    if (isSpeakerInStandby(targetIp)) {
      Serial.printf("[SLEEP] Speaker '%s' already in STANDBY. Skipping POWER so it does not turn on.\n", targetIp.c_str());
      continue;
    }
    HTTPClient httpNp;
    httpNp.begin("http://" + targetIp + ":8090/nowPlaying");
    httpNp.setTimeout(500);
    if (httpNp.GET() == 200) {
      if (httpNp.getString().indexOf("source=\"STANDBY\"") != -1) {
        Serial.printf("[SLEEP] Speaker '%s' confirmed in STANDBY by nowPlaying. Skipping POWER.\n", targetIp.c_str());
        httpNp.end();
        continue;
      }
    }
    httpNp.end();

    Serial.printf("[SLEEP] Timer done on %s. Turning the speaker off...\n", targetIp.c_str());

    std::vector<String> zoneSlaves;
    if (alarmMinutes > 0) {
      HTTPClient hz;
      hz.begin("http://" + targetIp + ":8090/getZone");
      hz.setTimeout(1200);
      if (hz.GET() == 200) {
        String zx = hz.getString();
        int p = 0;
        while ((p = zx.indexOf("ipaddress=\"", p)) != -1 && zoneSlaves.size() < 6) {
          int e = zx.indexOf("\"", p + 11);
          if (e == -1) break;
          String mIp = zx.substring(p + 11, e);
          if (mIp != targetIp && mIp.length() >= 7) zoneSlaves.push_back(mIp);
          p = e + 1;
        }
      }
      hz.end();
    }
    dissolveZoneOnSpeaker(targetIp);

    extern bool sendSpeakerStandby(const String& ip);
    sendSpeakerStandby(targetIp);
    if (alarmMinutes > 0) {
      for (const String& sIp : zoneSlaves) {
        if (!isSpeakerInStandby(sIp)) sendSpeakerStandby(sIp);
      }
      addSystemLog("ALARM", "⏹️ Alarm on " + targetIp + " turned itself off after " + String(alarmMinutes) +
                   " min untouched" + (zoneSlaves.empty() ? String("") : (" (with " + String(zoneSlaves.size()) + " grouped speaker(s))")));
    } else {
      addSystemLog("POWER", "Sleep timer done on " + targetIp + " -> /standby");
    }
  }
}

void recordSpotifyPlayIntent(const String& ip, const String& uri, int vol);

void checkPendingSpotify(const String& onlyIp) {
  if (pendingSpotifyQueue.empty()) return;

  size_t idx = 0;
  if (onlyIp.length() > 0) {
    bool found = false;
    for (size_t k = 0; k < pendingSpotifyQueue.size(); k++) {
      if (pendingSpotifyQueue[k].ip == onlyIp) { idx = k; found = true; break; }
    }
    if (!found) return;
  }
  PendingSpotifyJob job = pendingSpotifyQueue[idx];
  pendingSpotifyQueue.erase(pendingSpotifyQueue.begin() + idx);

  String uri = job.uri;
  String ip  = job.ip;
  int vol    = job.vol;
  bool isPhys = job.isPhysical;

  Serial.printf("[SPOTIFY HANDOFF] Sending to %s: %s (Vol: %d | Physical: %s)\n",
                ip.c_str(), uri.c_str(), vol, isPhys ? "SI" : "NO");

  if (spot_access != "" || spot_refresh != "") {
    asegurarSpotifyToken();
    if (spot_access != "") {
      Serial.println("[SPOTIFY HANDOFF] Despachando directamente a Spotify Web API (Spotify Connect)...");
      handleSpotifyTakeover(ip);
      recordSpotifyPlayIntent(ip, uri, vol);
      extern void primeSpeaker(String target_ip, String uri, int initialVolume, bool isPhysicalTrigger);
      primeSpeaker(ip, uri, vol, isPhys);
      return;
    } else {
      Serial.println("[SPOTIFY HANDOFF] Spotify token expired and could not be refreshed. Not sending a blind PLAY.");
      return;
    }
  }

  HTTPClient httpPlay;
  httpPlay.begin("http://" + ip + ":8090/key");
  httpPlay.addHeader("Content-Type", "text/xml");
  httpPlay.setTimeout(1500);
  httpPlay.POST("<key state=\"press\" sender=\"Gabbo\">PLAY</key>");
  httpPlay.end();
  delay(80);
  httpPlay.begin("http://" + ip + ":8090/key");
  httpPlay.addHeader("Content-Type", "text/xml");
  httpPlay.setTimeout(1500);
  httpPlay.POST("<key state=\"release\" sender=\"Gabbo\">PLAY</key>");
  httpPlay.end();
  Serial.printf("[SPOTIFY WAKE] Speaker '%s': local PLAY sent.\n", ip.c_str());

  if (vol > 0 && vol <= 100) {
    delay(200);
    HTTPClient httpVol;
    httpVol.begin("http://" + ip + ":8090/volume");
    httpVol.addHeader("Content-Type", "text/xml");
    httpVol.setTimeout(1500);
    httpVol.POST("<volume>" + String(vol) + "</volume>");
    httpVol.end();
  }
}

void checkPendingSpotify() {
  checkPendingSpotify(String(""));
}

void handleSpotifyAPI() {
  registrarActividadWeb();
  if (!asegurarSpotifyToken()) {
    serverApp.send(401, "application/json", "{\"error\":\"" + String("Not linked to Spotify or token expired") + "\"}");
    return;
  }

  forceHighLoadIndicator = true;
  String spot_api = "https://api.spotify.com/v1/";
  String url = spot_api;

  String offset = serverApp.hasArg("offset") ? serverApp.arg("offset") : "0";
  offset.trim();
  if (offset.length() == 0) offset = "0";

  String fallbackUrl = "";
  if (serverApp.hasArg("search")) {
    String query = serverApp.arg("search");
    query.trim();
    url += "search?q=" + urlEncode(query) + "&type=track,playlist&limit=10&offset=" + urlEncode(offset);
  } else if (serverApp.hasArg("playlist_id")) {
    String pId = serverApp.arg("playlist_id");
    pId.trim();

    fallbackUrl = url + "playlists/" + urlEncode(pId) + "/tracks?limit=20&offset=" + urlEncode(offset);
    url += "playlists/" + urlEncode(pId) + "/items?limit=20&offset=" + urlEncode(offset);
  } else if (serverApp.hasArg("get_devices")) {
    url += "me/player/devices";
  } else {
    String lim = serverApp.hasArg("limit") ? serverApp.arg("limit") : "2";
    lim.trim();
    if (lim.length() == 0) lim = "2";
    url += "me/playlists?limit=" + urlEncode(lim) + "&offset=" + urlEncode(offset);
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(6);
  HTTPClient http;
  http.setTimeout(6000);

  http.begin(client, url);
  http.addHeader("Authorization", "Bearer " + spot_access);
  int httpCode = http.GET();

  if (httpCode == 401) {
    http.end();
    client.stop();
    Serial.println("[SPOTIFY API] Access token expired (401). Refreshing...");
    if (refrescarSpotifyToken()) {
      WiFiClientSecure clientRetry;
      clientRetry.setInsecure();
      clientRetry.setTimeout(6);
      HTTPClient httpRetry;
      httpRetry.setTimeout(6000);
      httpRetry.begin(clientRetry, url);
      httpRetry.addHeader("Authorization", "Bearer " + spot_access);
      httpCode = httpRetry.GET();
      String response = httpRetry.getString();
      httpRetry.end();
      if (httpCode == 404 && fallbackUrl.length() > 0) {
        clientRetry.stop();
        Serial.println("[SPOTIFY API] /items returned 404 after refresh; trying /tracks...");
        WiFiClientSecure clientFb;
        clientFb.setInsecure();
        clientFb.setTimeout(6);
        HTTPClient httpFb;
        httpFb.setTimeout(6000);
        httpFb.begin(clientFb, fallbackUrl);
        httpFb.addHeader("Authorization", "Bearer " + spot_access);
        httpCode = httpFb.GET();
        response = httpFb.getString();
        httpFb.end();
      }
      forceHighLoadIndicator = false;
      if (httpCode == HTTP_CODE_OK) {
        serverApp.send(200, "application/json", response);
      } else {
        Serial.printf("[SPOTIFY API] Error after refresh on %s: HTTP %d | Res: %s\n", url.c_str(), httpCode, response.c_str());
        if (response.length() > 0 && response.startsWith("{")) {
          serverApp.send(httpCode > 0 ? httpCode : 500, "application/json", response);
        } else {
          serverApp.send(httpCode > 0 ? httpCode : 500, "application/json", "{\"error\":\"" + String("Spotify API request failed") + " (HTTP " + String(httpCode) + ")\"}");
        }
      }
      return;
    } else {
      forceHighLoadIndicator = false;
      serverApp.send(401, "application/json", "{\"error\":\"" + String("Session expired. Please re-link Spotify.") + "\"}");
      return;
    }
  }

  String response = http.getString();
  http.end();

  if (httpCode == 404 && fallbackUrl.length() > 0) {
    client.stop();
    Serial.println("[SPOTIFY API] /items returned 404; trying /tracks...");
    WiFiClientSecure clientFb;
    clientFb.setInsecure();
    clientFb.setTimeout(6);
    HTTPClient httpFb;
    httpFb.setTimeout(6000);
    httpFb.begin(clientFb, fallbackUrl);
    httpFb.addHeader("Authorization", "Bearer " + spot_access);
    httpCode = httpFb.GET();
    response = httpFb.getString();
    httpFb.end();
  }

  forceHighLoadIndicator = false;

  if (httpCode == HTTP_CODE_OK) {
    serverApp.send(200, "application/json", response);
  } else {
    Serial.printf("[SPOTIFY API] Error on %s: HTTP %d | Res: %s\n", url.c_str(), httpCode, response.c_str());
    if (response.length() > 0 && response.startsWith("{")) {
      serverApp.send(httpCode > 0 ? httpCode : 500, "application/json", response);
    } else {
      serverApp.send(httpCode > 0 ? httpCode : 500, "application/json", "{\"error\":\"" + String("Spotify API request failed") + " (HTTP " + String(httpCode) + ")\"}");
    }
  }
}

bool initialRadarScanCompleted = false;

void handleRadar() {
  registrarActividadWeb();
  { extern void ssdpKickDiscovery(); ssdpKickDiscovery(); }

  if (initialRadarScanCompleted && radarSpeakerCount > 0 && !serverApp.hasArg("force")) {
    String json = "[";
    bool primera = true;
    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].isOffline) continue;
      if (!primera) json += ",";
      extern bool isSpeakerLiberated(const String& ip_or_mac);
      bool isLiberated = isSpeakerLiberated(radarSpeakers[i].ip) || (radarSpeakers[i].mac != "" && isSpeakerLiberated(radarSpeakers[i].mac));
      json += "{\"ip\":\"" + radarSpeakers[i].ip + "\",\"name\":\"" + escapeJsonString(radarSpeakers[i].name) + "\",\"mac\":\"" + radarSpeakers[i].mac + "\",\"isLiberated\":" + (isLiberated ? "true" : "false") + "}";
      primera = false;
    }
    json += "]";
    serverApp.send(200, "application/json", json);
    return;
  }

  forceHighLoadIndicator = true;
  WiFiUDP udp;
  IPAddress multicastIP(239, 255, 255, 250);
  String request = "M-SEARCH * HTTP/1.1\r\n"
                  "Host: 239.255.255.250:1900\r\n"
                  "Man: \"ssdp:discover\"\r\n"
                  "MX: 1\r\n"
                  "ST: urn:schemas-upnp-org:device:MediaRenderer:1\r\n\r\n";

  udp.begin(1900);
  udp.beginPacket(multicastIP, 1900);
  udp.print(request);
  udp.endPacket();

  unsigned long startTime = millis();
  while (millis() - startTime < 1500) {
    int packetSize = udp.parsePacket();
    if (packetSize) {
      String ip = udp.remoteIP().toString();
      udp.flush();
      bool existe = false;
      for (const String& savedIp : bocinas_conocidas) {
        if (savedIp == ip) { existe = true; break; }
      }
      if (!existe) bocinas_conocidas.push_back(ip);
    }
    yield();
  }
  udp.stop();

  for (int i = 0; i < gabboListener.getSpeakerCount(); i++) {
    String gIp = gabboListener.getSpeakerIp(i);
    if (gIp != "") {
      bool existe = false;
      for (const String& savedIp : bocinas_conocidas) {
        if (savedIp == gIp) { existe = true; break; }
      }
      if (!existe) bocinas_conocidas.push_back(gIp);
    }
  }

  std::vector<String> ips_a_consultar;
  for (const String& ip : bocinas_conocidas) {
    if (ip == "" || ip == "0.0.0.0" || ip == "127.0.0.1" || ip.length() < 7) continue;
    bool yaEsta = false;
    for (const String& existIp : ips_a_consultar) {
      if (existIp == ip) { yaEsta = true; break; }
    }
    if (!yaEsta) ips_a_consultar.push_back(ip);
  }
  bocinas_conocidas = ips_a_consultar;

  String json = "[";
  HTTPClient http;
  bool primera = true;
  std::vector<String> ips_vivas;
  std::vector<String> macs_vivas;

  for (const String& ip : ips_a_consultar) {

    bool ipYaViva = false;
    for (const String& vIp : ips_vivas) {
      if (vIp == ip) { ipYaViva = true; break; }
    }
    if (ipYaViva) continue;

    http.begin("http://" + ip + ":8090/info");
    http.setTimeout(1400);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
      String payload = http.getString();
      if (payload.indexOf("<info") != -1) {
        String name = "Bose SoundTouch";
        int nameStart = payload.indexOf("<name>");
        if (nameStart != -1) {
          int nameEnd = payload.indexOf("</name>", nameStart + 6);
          if (nameEnd != -1) {
            String extracted = payload.substring(nameStart + 6, nameEnd);
            extracted.trim();
            if (extracted.length() > 0) name = extracted;
          }
        }
        int macStart = payload.indexOf("deviceID=\"");
        String mac = "";
        if (macStart != -1) {
          int macEnd = payload.indexOf("\"", macStart + 10);
          if (macEnd != -1) mac = payload.substring(macStart + 10, macEnd);
        }
        String cleanMac = mac;
        cleanMac.replace(":", "");
        cleanMac.toUpperCase();

        if (cleanMac.length() >= 10 && cleanMac != "UNKNOWN") {
          bool macYaViva = false;
          for (const String& vMac : macs_vivas) {
            if (vMac == cleanMac) { macYaViva = true; break; }
          }
          if (macYaViva) {
            http.end();
            continue;
          }
          macs_vivas.push_back(cleanMac);
        }

        last_known_mac = mac;
        last_known_name = name;
        last_known_ip = ip;
        preferencias.putString("last_ip", ip);
        gabboListener.registerSpeaker(ip);
        registerRadarSpeaker(ip, name, mac);

        extern bool isSpeakerLiberated(const String& ip_or_mac);
        extern void setSpeakerLiberatedState(const String& ip_or_mac, bool liberated);
        bool isLiberated = isSpeakerLiberated(ip) || (mac != "" && isSpeakerLiberated(mac));

        extern bool isSpeakerSynced(const String& mac_or_ip);
        extern void markSpeakerSynced(const String& mac_or_ip);
        extern bool isInitSyncPending();
        extern void setInitSyncPending(bool pending);
        extern bool isEspIpChangedPending();
        extern void setEspIpChangedPending(bool pending);

        String speakerId = (mac != "" && mac != "UNKNOWN") ? mac : ip;
        bool yaSincronizada = isSpeakerSynced(speakerId) || isSpeakerSynced(ip);

        bool debeInyectar = (!yaSincronizada && (isInitSyncPending() || !isLiberated)) || isEspIpChangedPending();

        if (debeInyectar) {
          Serial.println("\n======================================================================");
          if (isEspIpChangedPending()) {
            Serial.printf("[DHCP AUTO-HEALING] Rewriting 6 presets on '%s' (%s) with the new ESP32 IP (%s)...\n",
                          name.c_str(), ip.c_str(), WiFi.localIP().toString().c_str());
          } else {
            Serial.printf("[AUTODETECT] New speaker found on the network. IP: %s (MAC: %s - %s)\n", ip.c_str(), mac.c_str(), name.c_str());
            Serial.println("[AUTODETECT] Writing the 6 initial presets to its NVRAM...");
          }
          pushAllDirectPresets(ip, WiFi.localIP().toString(), true, mac);
          markSpeakerSynced(speakerId);
          setSpeakerLiberatedState(speakerId, true);
          isLiberated = true;
          Serial.printf("[AUTODETECT] '%s' (%s) synced and saved in NVS.\n", name.c_str(), ip.c_str());
          Serial.println("======================================================================\n");
        }

        if (!primera) json += ",";
        json += "{\"ip\":\"" + ip + "\",\"name\":\"" + escapeJsonString(name) + "\",\"mac\":\"" + escapeJsonString(mac) + "\",\"isLiberated\":" + (isLiberated ? "true" : "false") + "}";
        primera = false;
        ips_vivas.push_back(ip);
      }
    }
    http.end();
  }
  json += "]";
  bocinas_conocidas = ips_vivas;
  if (ips_vivas.size() > 0) {
    extern void purgeOrphanAlarms(const std::vector<String>& liveIps);
    purgeOrphanAlarms(ips_vivas);
  }

  extern bool isInitSyncPending();
  extern void setInitSyncPending(bool pending);
  extern bool isEspIpChangedPending();
  extern void setEspIpChangedPending(bool pending);
  if (isInitSyncPending() && ips_vivas.size() > 0) {
    setInitSyncPending(false);
  }
  if (isEspIpChangedPending() && ips_vivas.size() > 0) {
    setEspIpChangedPending(false);
    extern void addSystemLog(const String& tag, const String& msg);
    addSystemLog("DHCP", "✅ 6 physical presets updated in NVRAM to the new ESP32 IP (" + WiFi.localIP().toString() + ")");
  }

  initialRadarScanCompleted = true;
  serverApp.send(200, "application/json", json);
  forceHighLoadIndicator = false;
}

String discoverSpeakerIpByMac(const String& targetMac) {
  String cleanTarget = targetMac;
  cleanTarget.replace(":", "");
  cleanTarget.trim();
  cleanTarget.toUpperCase();

  WiFiUDP udp;
  IPAddress multicastIP(239, 255, 255, 250);
  String request = "M-SEARCH * HTTP/1.1\r\n"
                   "Host: 239.255.255.250:1900\r\n"
                   "Man: \"ssdp:discover\"\r\n"
                   "MX: 1\r\n"
                   "ST: urn:schemas-upnp-org:device:MediaRenderer:1\r\n\r\n";

  udp.begin(1900);
  udp.beginPacket(multicastIP, 1900);
  udp.print(request);
  udp.endPacket();

  std::vector<String> foundIps;
  unsigned long startTime = millis();
  while (millis() - startTime < 1200) {
    int packetSize = udp.parsePacket();
    if (packetSize) {
      String ip = udp.remoteIP().toString();
      udp.flush();
      bool exists = false;
      for (const String& fIp : foundIps) {
        if (fIp == ip) { exists = true; break; }
      }
      if (!exists && ip.length() >= 7) foundIps.push_back(ip);
    }
    yield();
  }
  udp.stop();

  String matchedIp = "";
  HTTPClient http;
  for (const String& ip : foundIps) {
    http.begin("http://" + ip + ":8090/info");
    http.setTimeout(1000);
    int code = http.GET();
    if (code == HTTP_CODE_OK) {
      String payload = http.getString();
      if (payload.indexOf("<info") != -1) {
        String name = "Bose SoundTouch";
        int nS = payload.indexOf("<name>");
        if (nS != -1) {
          int nE = payload.indexOf("</name>", nS + 6);
          if (nE != -1) name = payload.substring(nS + 6, nE);
        }
        String mac = "";
        int mS = payload.indexOf("deviceID=\"");
        if (mS != -1) {
          int mE = payload.indexOf("\"", mS + 10);
          if (mE != -1) mac = payload.substring(mS + 10, mE);
        }
        String cleanM = mac;
        cleanM.replace(":", "");
        cleanM.toUpperCase();
        gabboListener.registerSpeaker(ip);
        registerRadarSpeaker(ip, name, mac);
        if (cleanTarget.length() >= 6 && cleanM == cleanTarget) {
          matchedIp = ip;
        }
      }
    }
    http.end();
  }
  return matchedIp;
}

void loopDhcpAutoHealing() {
  extern bool isEspIpChangedPending();
  extern void setEspIpChangedPending(bool pending);
  if (!isEspIpChangedPending()) return;

  static unsigned long lastHealAttemptMs = 0;
  unsigned long now = millis();
  if (now < 600000 || (now - lastHealAttemptMs < 600000)) return;

  extern volatile unsigned long lastWebActivityTime;
  if (now - lastWebActivityTime < 30000) return;

  lastHealAttemptMs = now;

  String myIp = WiFi.localIP().toString();
  int updatedCount = 0;

  if (radarSpeakerCount > 0) {
    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].ip.length() >= 7) {
        pushAllDirectPresets(radarSpeakers[i].ip, myIp, true, radarSpeakers[i].mac);
        updatedCount++;
      }
    }
  } else if (bocinas_conocidas.size() > 0) {
    for (const String& bIp : bocinas_conocidas) {
      if (bIp.length() >= 7) {
        pushAllDirectPresets(bIp, myIp, true, "");
        updatedCount++;
      }
    }
  } else {

    discoverSpeakerIpByMac("");
    for (int i = 0; i < radarSpeakerCount; i++) {
      if (radarSpeakers[i].ip.length() >= 7) {
        pushAllDirectPresets(radarSpeakers[i].ip, myIp, true, radarSpeakers[i].mac);
        updatedCount++;
      }
    }
  }
  if (updatedCount > 0) {
    setEspIpChangedPending(false);
    extern void addSystemLog(const String& tag, const String& msg);
    Serial.printf("[DHCP AUTO-HEALING] %d speaker(s) updated in NVRAM with the new ESP32 IP (%s).\n",
                  updatedCount, myIp.c_str());
    addSystemLog("DHCP", "✅ " + String(updatedCount) + " speaker(s) updated with the new ESP32 IP (" + myIp + ")");
  }
}

void armColdStartWatchdog(const String& ip) { (void)ip; }
static bool ctxGuardCovers(const String& ip);
void loopSpotifyContextGuard();
void loopColdStartWatchdog() {
  loopSpotifyContextGuard();
}

#include <mbedtls/base64.h>
static String ctxGuardIp = "", ctxGuardWant = "", ctxGuardUri = "";
static int ctxGuardVol = 0;
static unsigned long ctxGuardStart = 0, ctxGuardNext = 0, ctxGuardIntentMs = 0;
static uint8_t ctxGuardFixes = 0;
static bool ctxGuardActive = false;

String spotifyCtxFromNowPlaying(const String& xml) {
  int c = xml.indexOf("/playback/container/");
  if (c == -1) return "";
  c += 20;
  int e = xml.indexOf('"', c);
  if (e == -1 || e - c > 200) return "";
  String b64 = xml.substring(c, e);
  size_t olen = 0;
  unsigned char buf[160];
  if (mbedtls_base64_decode(buf, sizeof(buf) - 1, &olen, (const unsigned char*)b64.c_str(), b64.length()) != 0) return "";
  buf[olen] = 0;
  return String((char*)buf);
}

void armSpotifyContextGuard(const String& ip, const String& wantCtx, const String& uri, int vol) {
  if (ip.length() < 7 || wantCtx.length() == 0) return;
  ctxGuardIp = ip; ctxGuardWant = wantCtx; ctxGuardUri = uri; ctxGuardVol = vol;
  ctxGuardStart = millis(); ctxGuardNext = millis() + 2000UL; ctxGuardFixes = 0; ctxGuardActive = true;
  ctxGuardIntentMs = lastSpotifyIntentMs;
}

static bool ctxGuardCovers(const String& ip) { return ctxGuardActive && ctxGuardIp == ip; }

void loopSpotifyContextGuard() {
  if (!ctxGuardActive || (long)(millis() - ctxGuardNext) < 0) return;
  ctxGuardNext = millis() + 2000UL;
  if (millis() - ctxGuardStart > 30000UL) { ctxGuardActive = false; return; }
  if (lastSpotifyIntentMs != ctxGuardIntentMs && lastSpotifyIntentUri != ctxGuardUri) { ctxGuardActive = false; return; }
  HTTPClient http;
  http.begin("http://" + ctxGuardIp + ":8090/nowPlaying");
  http.setTimeout(800);
  if (http.GET() != 200) { http.end(); return; }
  String np = http.getString();
  http.end();
  if (np.indexOf("source=\"SPOTIFY\"") == -1) {

    if (np.indexOf("STANDBY") == -1) ctxGuardActive = false;
    return;
  }
  String have = spotifyCtxFromNowPlaying(np);
  if (have.length() == 0) return;
  if (have.equalsIgnoreCase(ctxGuardWant)) {
    if (np.indexOf("PLAY_STATE") != -1 && millis() - ctxGuardStart > 14000UL) ctxGuardActive = false;
    return;
  }
  extern void addSystemLog(const String& tag, const String& msg);
  if (ctxGuardFixes >= 2) {
    addSystemLog("SPOTIFY", "Context guard: " + ctxGuardIp + " still on " + have + " (asked for " + ctxGuardWant + "); no more retries");
    ctxGuardActive = false;
    return;
  }
  ctxGuardFixes++;
  addSystemLog("SPOTIFY", "Context guard: " + ctxGuardIp + " went back to the previous content (" + have + ") instead of " +
               ctxGuardWant + " -> repeating Play (" + String(ctxGuardFixes) + "/2)");
  extern void noteCommandOrigin(const String& speakerIp, const String& origin);
  noteCommandOrigin(ctxGuardIp, "Context guard");
  enqueueSpotifyPlay(ctxGuardIp, ctxGuardUri, ctxGuardVol, false);
  ctxGuardIntentMs = lastSpotifyIntentMs;
  ctxGuardStart = millis();
  ctxGuardNext = millis() + 6000UL;
}

struct PlaybackVerifyJob {
  String ip;
  String label;
  unsigned long dueMs;
  uint8_t stage;
  String firstState;
  unsigned long createdMs;
};
static std::vector<PlaybackVerifyJob> playbackVerifyQueue;

void queuePlaybackVerify(const String& ip, const String& label) {
  if (ip.length() < 7) return;
  for (auto& j : playbackVerifyQueue) {
    if (j.ip == ip) {
      addSystemLog("RESULT", "⏭️ " + j.label + " -> " +
                   (j.firstState.length() ? ("10s: " + j.firstState + " | ") : "before 10 s: ") +
                   "another Play arrived for the same speaker");
      j.label = label; j.dueMs = millis() + 10000UL; j.stage = 1; j.firstState = ""; j.createdMs = millis();
      return;
    }
  }
  if (playbackVerifyQueue.size() >= 8) playbackVerifyQueue.erase(playbackVerifyQueue.begin());
  playbackVerifyQueue.push_back({ ip, label, millis() + 10000UL, 1, "", millis() });
}

void loopPlaybackVerify() {
  if (playbackVerifyQueue.empty()) return;
  unsigned long now = millis();
  for (size_t k = 0; k < playbackVerifyQueue.size(); k++) {
    if ((long)(now - playbackVerifyQueue[k].dueMs) < 0) continue;
    PlaybackVerifyJob job = playbackVerifyQueue[k];

    String state = "NO ANSWER :8090";
    bool playing = false;
    HTTPClient http;
    http.begin("http://" + job.ip + ":8090/nowPlaying");
    http.setTimeout(1000);
    if (http.GET() == 200) {
      String np = http.getString();
      int sI = np.indexOf("source=\"");
      String src = (sI != -1) ? np.substring(sI + 8, np.indexOf("\"", sI + 8)) : "?";
      int pI = np.indexOf("<playStatus>");
      String ps = (pI != -1) ? np.substring(pI + 12, np.indexOf("</playStatus>", pI)) : "";
      playing = (ps == "PLAY_STATE" && src != "STANDBY" && src != "INVALID_SOURCE");
      ps.replace("_STATE", "");
      state = src + (ps.length() ? ("/" + ps) : "");
    }
    http.end();

    extern void updatePresetLogStatus(const String& ip, const String& status);
    if (playing) {
      addSystemLog("RESULT", "✅ " + job.label + " -> " + (job.stage == 1 ? "10s: " : ("10s: " + job.firstState + " | 25s: ")) + state + " PLAYED");
      updatePresetLogStatus(job.ip, job.stage == 1 ? "PLAYED" : "PLAYED LATE");
      if (job.stage != 1) {
        extern void raiseHealthAlert(uint8_t level, const String& msg);
        raiseHealthAlert(1, "Play took more than 10 s to start: " + job.label);
      }
      playbackVerifyQueue.erase(playbackVerifyQueue.begin() + k);
    } else if (job.stage == 1) {
      playbackVerifyQueue[k].stage = 2;
      playbackVerifyQueue[k].firstState = state;
      playbackVerifyQueue[k].dueMs = now + 15000UL;
    } else {
      String verdict = (state.indexOf("INVALID_SOURCE") != -1) ? "FAILED (INVALID_SOURCE)" :
                       (state.indexOf("STANDBY") != -1)        ? "OFF" :
                       (state.indexOf("NO ANSWER") != -1)  ? "NO ANSWER" : "NO AUDIO";

      unsigned long lastPlay = gabboListener.getLastPlayStateMs(job.ip);
      bool playedSince = (lastPlay != 0 && (long)(lastPlay - job.createdMs) > 0);
      if (playedSince && (verdict == "OFF" || verdict == "NO AUDIO")) {
        addSystemLog("RESULT", "⏹️ " + job.label + " -> played, then was " + String(verdict == "OFF" ? "turned off" : "stopped") +
                     " (not a failure) | 10s: " + job.firstState + " | 25s: " + state);
        updatePresetLogStatus(job.ip, verdict == "OFF" ? "PLAYED, THEN OFF" : "PLAYED, THEN STOPPED");
        playbackVerifyQueue.erase(playbackVerifyQueue.begin() + k);
        return;
      }
      addSystemLog("RESULT", "❌ " + job.label + " -> 10s: " + job.firstState + " | 25s: " + state + " " + verdict);
      updatePresetLogStatus(job.ip, verdict);
      if (verdict != "OFF") {
        extern void raiseHealthAlert(uint8_t level, const String& msg);
        raiseHealthAlert(2, "Play " + verdict + ": " + job.label);
      }
      playbackVerifyQueue.erase(playbackVerifyQueue.begin() + k);
    }
    return;
  }
}

void recordSpotifyPlayIntent(const String& ip, const String& uri, int vol) {
  if (ip.length() < 7 || uri == "") return;
  lastSpotifyIntentIp = ip;
  lastSpotifyIntentUri = uri;
  lastSpotifyIntentVol = vol;
  lastSpotifyIntentMs = millis();
  notePresetSelectionForZone(ip);
}

static std::map<String, int8_t> psCapableByMac;
static int autoOffMinutes = -1;

bool sendSpeakerStandby(const String& ip) {
  if (ip.length() < 7) return false;
  HTTPClient h;
  h.begin("http://" + ip + ":8090/standby");
  h.setTimeout(1500);
  int c = h.GET();
  h.end();
  return (c == 200);
}

int8_t isPowerSavingCapable(const String& ip, const String& mac) {
  if (mac.length() >= 6) {
    auto it = psCapableByMac.find(mac);
    if (it != psCapableByMac.end()) return it->second;
  }
  HTTPClient h;
  h.begin("http://" + ip + ":8090/capabilities");
  h.setTimeout(1500);
  int8_t cap = -1;
  if (h.GET() == 200) cap = (h.getString().indexOf("name=\"systemtimeout\"") != -1) ? 1 : 0;
  h.end();
  if (cap >= 0 && mac.length() >= 6) psCapableByMac[mac] = cap;
  return cap;
}

int getBosePowerSaving(const String& ip) {
  HTTPClient h;
  h.begin("http://" + ip + ":8090/systemtimeout");
  h.setTimeout(1500);
  int v = -1;
  if (h.GET() == 200) {
    String x = h.getString();
    if (x.indexOf("<powersaving_enabled>true") != -1) v = 1;
    else if (x.indexOf("<powersaving_enabled>false") != -1) v = 0;
  }
  h.end();
  return v;
}

bool setBosePowerSaving(const String& ip, bool enabled) {
  HTTPClient h;
  h.begin("http://" + ip + ":8090/systemtimeout");
  h.setTimeout(2000);
  h.addHeader("Content-Type", "text/xml");
  int c = h.POST(String("<systemtimeout><powersaving_enabled>") + (enabled ? "true" : "false") + "</powersaving_enabled></systemtimeout>");
  h.end();
  return (c == 200);
}

int getAutoOffMinutes() {
  if (autoOffMinutes < 0) autoOffMinutes = preferencias.getInt("auto_off", 0);
  return autoOffMinutes;
}
void setAutoOffMinutes(int m) {
  if (m != 0 && m != 30 && m != 60 && m != 120) m = 0;
  autoOffMinutes = m;
  preferencias.putInt("auto_off", m);
}

void loopPowerManager() {
  static unsigned long lastRunMs = 0;
  unsigned long now = millis();
  if (now - lastRunMs < 20000UL) return;
  lastRunMs = now;
  if (now - lastUserCommandTime < 5000UL) return;

  int offMin = getAutoOffMinutes();
  bool actionDone = false;
  for (int i = 0; i < radarSpeakerCount; i++) {
    CachedSpeakerState& s = radarSpeakers[i];
    if (s.ip.length() < 7 || s.isOffline) continue;
    String mac = s.mac;
    String zsKey = "zs" + mac;

    bool busy = (s.source == "" || s.source == "STANDBY" || s.source == "BLUETOOTH" || s.source == "AUX_INPUT" ||
                 s.source == "AUX" || s.state == "PLAY_STATE" || s.state == "BUFFERING_STATE" ||
                 s.isSlave || isAlarmFiringOrRamping(s.ip));
    if (busy || s.lastActiveMs == 0) s.lastActiveMs = now;

    if (actionDone) continue;

    if (s.isSlave) {
      if (s.slaveSinceMs == 0) s.slaveSinceMs = now;
      if (!s.psOverridden && now - s.slaveSinceMs >= 60000UL && mac.length() >= 6) {
        s.psOverridden = true;
        if (isPowerSavingCapable(s.ip, mac) == 1 && getBosePowerSaving(s.ip) == 1) {
          if (setBosePowerSaving(s.ip, false)) {
            preferencias.putBool(zsKey.c_str(), true);
            addSystemLog("POWER", "Multiroom: speaker power saving OFF on slave '" + s.name + "' while the zone lasts");
          }
        }
        actionDone = true;
      }
    } else {
      s.slaveSinceMs = 0;
      s.psOverridden = false;
      if (mac.length() >= 6 && preferencias.getBool(zsKey.c_str(), false)) {
        if (setBosePowerSaving(s.ip, true)) {
          preferencias.remove(zsKey.c_str());
          addSystemLog("POWER", "Multiroom ended: speaker power saving RESTORED on '" + s.name + "'");
        }
        actionDone = true;
        continue;
      }
    }

    if (!actionDone && offMin > 0 && !busy && (now - s.lastActiveMs) >= (unsigned long)offMin * 60000UL) {
      bool ok = sendSpeakerStandby(s.ip);
      s.lastActiveMs = now;
      addSystemLog("POWER", "Auto-off: '" + s.name + "' was on for " + String(offMin) + " min without playing (" +
                   s.source + (s.state.length() ? ("/" + s.state) : String("")) + ") -> /standby " + (ok ? "OK" : "no answer"));
      actionDone = true;
    }
  }
}

String getPowerSettingsJson() {
  String j = "{\"auto_off\":" + String(getAutoOffMinutes()) + ",\"speakers\":[";
  bool first = true;
  for (int i = 0; i < radarSpeakerCount; i++) {
    CachedSpeakerState& s = radarSpeakers[i];
    if (s.ip.length() < 7) continue;
    int8_t cap = s.isOffline ? -1 : isPowerSavingCapable(s.ip, s.mac);
    int ps = (cap == 1) ? getBosePowerSaving(s.ip) : -1;
    bool zone = (s.mac.length() >= 6) && preferencias.getBool(("zs" + s.mac).c_str(), false);
    if (!first) j += ",";
    first = false;
    j += "{\"ip\":\"" + s.ip + "\",\"mac\":\"" + s.mac + "\",\"name\":\"" + escapeJsonString(s.name) + "\",\"capable\":" +
         String(cap) + ",\"enabled\":" + String(ps) + ",\"zone_override\":" + String(zone ? "true" : "false") +
         ",\"offline\":" + String(s.isOffline ? "true" : "false") + "}";
  }
  j += "]}";
  return j;
}

struct LongPressSnapshot {
  String ctx;
  String trk;
  long progressMs;
  String name;
  unsigned long takenMs;
  unsigned long untilMs;
};
std::map<String, LongPressSnapshot> longPressSnaps;
#define LONGPRESS_SAVE_WINDOW_MS 10000UL

static String lpJsonStr(const String& js, const String& key, int from = 0) {
  int k = js.indexOf("\"" + key + "\"", from);
  if (k == -1) return "";
  int c = js.indexOf(':', k);
  if (c == -1) return "";
  int q1 = js.indexOf('"', c + 1);
  if (q1 == -1) return "";
  int q2 = js.indexOf('"', q1 + 1);
  return (q2 == -1) ? "" : js.substring(q1 + 1, q2);
}

void onPhysicalLongPress(const String& ip) {
  if (!isN7FlagEnabled(N7_FLAG_LONGPRESS)) return;
  String src = "", st = "", spkName = ip;
  for (int i = 0; i < radarSpeakerCount; i++) {
    if (radarSpeakers[i].ip == ip) { src = radarSpeakers[i].source; st = radarSpeakers[i].state; spkName = radarSpeakers[i].name; break; }
  }
  if (src.indexOf("SPOTIFY") == -1 || st != "PLAY_STATE") {
    addSystemLog("PRESET", "Long press on '" + spkName + "' ignored: Spotify is not playing (" + src + "/" + st + ")");
    return;
  }

  String name = "";

  String npCtx = "", npTrk = "";
  long npPosMs = 0;
  {
    HTTPClient hn;
    hn.begin("http://" + ip + ":8090/nowPlaying");
    hn.setTimeout(1200);
    if (hn.GET() == 200) {
      String np = hn.getString();
      int a = np.indexOf("<itemName>");
      if (a != -1) name = np.substring(a + 10, np.indexOf("</itemName>", a));
      if (name == "") { int t = np.indexOf("<track>"); if (t != -1) name = np.substring(t + 7, np.indexOf("</track>", t)); }
      int l = np.indexOf("location=\"/playback/container/");
      if (l != -1) {
        l += 30;
        String b64 = np.substring(l, np.indexOf('"', l));
        while (b64.length() % 4 != 0) b64 += "=";
        unsigned char out[257]; size_t olen = 0;
        if (mbedtls_base64_decode(out, sizeof(out) - 1, &olen, (const unsigned char*)b64.c_str(), b64.length()) == 0 && olen > 0) {
          if (olen >= sizeof(out)) olen = sizeof(out) - 1;
          out[olen] = '\0';
          npCtx = String((char*)out);
          if (npCtx.indexOf("spotify:") != 0) npCtx = "";
        }
      }
      int tk = np.indexOf("<trackID>");
      if (tk != -1) {
        npTrk = np.substring(tk + 9, np.indexOf("</trackID>", tk));
        if (npTrk.indexOf("spotify:track:") != 0) npTrk = "";
      }
      int tm = np.indexOf("<time ");
      if (tm != -1) {
        int gt = np.indexOf('>', tm);
        if (gt != -1) npPosMs = np.substring(gt + 1).toInt() * 1000L;
      }
    }
    hn.end();
  }

  asegurarSpotifyToken();
  String js = "";
  int code = 0;
  for (int attempt = 0; attempt < 2 && spot_access != ""; attempt++) {
    WiFiClientSecure cs;
    cs.setInsecure();
    HTTPClient hp;
    hp.setTimeout(4000);
    hp.begin(cs, "https://api.spotify.com/v1/me/player");
    hp.addHeader("Authorization", "Bearer " + spot_access);
    code = hp.GET();
    if (code == 200) js = hp.getString();
    hp.end();
    if (code == 401 && spot_refresh != "" && attempt == 0) { refrescarSpotifyToken(); continue; }
    break;
  }
  bool fromSpeaker = false;
  if (js.length() == 0) {
    if (npCtx == "" && npTrk == "") {
      addSystemLog("PRESET", "Long press on '" + spkName + "': could not read what is playing (Spotify HTTP " + String(code) + ", no speaker data)");
      return;
    }
    fromSpeaker = true;
  }
  LongPressSnapshot s;
  int ctxPos = js.indexOf("\"context\"");
  s.ctx = "";
  if (ctxPos != -1) {
    int c = js.indexOf(':', ctxPos);
    int v = c + 1;
    while (v < (int)js.length() && (js[v] == ' ' || js[v] == '\n' || js[v] == '\r' || js[v] == '\t')) v++;
    if (v < (int)js.length() && js[v] == '{') {
      int ctxEnd = js.indexOf('}', js.indexOf('}', v) + 1);
      String ctxObj = js.substring(v, ctxEnd == -1 ? js.length() : ctxEnd + 1);
      s.ctx = lpJsonStr(ctxObj, "uri");
      if (s.ctx.indexOf("spotify:") != 0) s.ctx = "";
    }
  }
  int itemPos = js.indexOf("\"item\"");
  s.trk = "";
  if (itemPos != -1) {

    int p = js.indexOf("\"spotify:track:", itemPos);
    if (p != -1) s.trk = js.substring(p + 1, js.indexOf('"', p + 1));
  }
  int pPos = js.indexOf("\"progress_ms\"");
  s.progressMs = (pPos != -1) ? js.substring(js.indexOf(':', pPos) + 1).toInt() : 0;

  if (!fromSpeaker && npTrk != "" && s.trk != npTrk) fromSpeaker = true;
  if (fromSpeaker) {
    s.ctx = npCtx;
    s.trk = npTrk;
    s.progressMs = npPosMs;
    addSystemLog("PRESET", "Long press on '" + spkName + "': data taken from the speaker (other account or no Spotify answer)");
  }
  if (name == "") name = (!fromSpeaker && itemPos != -1) ? lpJsonStr(js, "name", itemPos) : "";
  if (name == "") name = "Spotify";
  s.name = name;
  s.takenMs = millis();
  s.untilMs = s.takenMs + LONGPRESS_SAVE_WINDOW_MS;
  if (s.ctx == "" && s.trk == "") {
    addSystemLog("PRESET", "Long press on '" + spkName + "': Spotify returned no context or track");
    return;
  }
  longPressSnaps[ip] = s;
  addSystemLog("PRESET", "🔵 Long press on '" + spkName + "': SAVE mode for 10 s -> tap the preset to save '" + name + "'");
}

bool consumeLongPressSave(const String& ip, int slot) {
  auto it = longPressSnaps.find(ip);
  if (it == longPressSnaps.end()) return false;
  LongPressSnapshot s = it->second;
  longPressSnaps.erase(it);
  if ((long)(millis() - s.untilMs) > 0) {
    addSystemLog("PRESET", "Save mode on " + ip + " expired (over 10 s): the tap plays the preset normally");
    return false;
  }
  if (slot >= 11) slot = slot / 11;
  if (slot < 1 || slot > 6) return false;

  String resumeUri;
  long pos = s.progressMs + (long)(millis() - s.takenMs);
  if (s.ctx != "" && s.trk != "") resumeUri = s.ctx + "#" + s.trk + "@" + String(pos);
  else if (s.ctx != "") resumeUri = s.ctx;
  else resumeUri = s.trk;
  extern void noteCommandOrigin(const String& speakerIp, const String& origin);
  noteCommandOrigin(ip, "Long press (resume)");
  enqueueSpotifyPlay(ip, resumeUri, 0, true);

  String saveUri = (s.ctx != "") ? s.ctx : s.trk;

  storePresetRespectingMode(ip, "", slot, saveUri, s.name, "SPOTIFY", 0, false, true);
  setSpeakerActivePreset(ip, slot);
  addSystemLog("PRESET", "💾 Long press: preset " + String(slot) + " = '" + s.name + "' (" + saveUri + ") on " + ip +
               (getPresetsMode() == 1 ? " [this speaker only]" : " [whole house]") + " -> resuming what was playing");
  return true;
}

static unsigned long lastRepointStepMs = 0;
static int repointIdx = 0;
static int repointPendingInSweep = 0;
static int repointUnknownInSweep = 0;
static std::map<String, unsigned long> repointLastTryByIp;
static bool repointAnnounced = false;

extern bool isFactoryHeld(const String& key);
extern void setFactoryHeld(const String& key, bool on);
static String fholdKeyForIp(const String& ip) {
  for (int k = 0; k < radarSpeakerCount; k++) if (radarSpeakers[k].ip == ip && radarSpeakers[k].mac.length()) return radarSpeakers[k].mac;
  return ip;
}
bool ipFactoryHeld(const String& ip) { return isFactoryHeld(fholdKeyForIp(ip)) || isFactoryHeld(ip); }
void ipSetFactoryHeld(const String& ip, bool on) { setFactoryHeld(fholdKeyForIp(ip), on); if (!on) setFactoryHeld(ip, false); }

static String readSpeakerMargeUrl(const String& ip, bool& ok) {
  HTTPClient h; h.setConnectTimeout(1200); h.setTimeout(2000);
  h.begin("http://" + ip + ":8090/info");
  String marge = "";
  ok = (h.GET() == 200);
  if (ok) {
    String s = h.getString();
    int a = s.indexOf("<margeURL>");
    if (a != -1) { a += 10; int b = s.indexOf("</margeURL>", a); if (b != -1) marge = s.substring(a, b); }
  }
  h.end();
  marge.trim();
  return marge;
}

std::map<String, unsigned long> handoffRecheckAt;
void scheduleHandoffRecheck(const String& ip) {
  if (ip.length() >= 7) handoffRecheckAt[ip] = millis() + 25000UL;
}
void loopHandoffRecheck() {
  if (handoffRecheckAt.empty()) return;
  unsigned long n = millis();
  for (auto it = handoffRecheckAt.begin(); it != handoffRecheckAt.end(); ++it) {
    if ((long)(n - it->second) < 0) continue;
    String ip = it->first;
    handoffRecheckAt.erase(it);
    HTTPClient h;
    h.begin("http://" + ip + ":8090/nowPlaying");
    h.setTimeout(2000);
    String st = "", src = "";
    if (h.GET() == 200) {
      String np = h.getString();
      int a = np.indexOf("<playStatus>");
      if (a != -1) st = np.substring(a + 12, np.indexOf("</playStatus>", a));
      int s = np.indexOf("source=\"");
      if (s != -1) src = np.substring(s + 8, np.indexOf('"', s + 8));
    }
    h.end();
    if (src == "SPOTIFY" && (st == "BUFFERING_STATE" || st == "PAUSE_STATE")) {
      extern void sendSpeakerKeyPressRelease(const String& ip, const String& keyName, int& codePress, int& codeRelease, unsigned long gapMs);
      int c1 = 0, c2 = 0;
      sendSpeakerKeyPressRelease(ip, "PLAY", c1, c2, 80);
      addSystemLog("HANDOFF", "2nd check: " + ip + " was still " + st + " at 25 s -> PLAY sent (" + String(c1) + "/" + String(c2) + ")");
    }
    return;
  }
}

static String mbIp = "";
static int mbStage = 0, mbTries = 0, mbBusyWaits = 0;
static unsigned long mbAt = 0;

struct MbEntry { String ip; bool manual; };
static std::vector<MbEntry> mbQueue;
static bool mbCurManual = false;
static std::map<String, uint8_t> mbFailsByIp;
static unsigned long mbLastSweepMs = 0;
static void mbEnqueue(const String& ip, bool manual) {
  for (MbEntry& q : mbQueue) if (q.ip == ip) { if (manual) q.manual = true; return; }
  if (mbStage != 0 && mbIp == ip) return;
  mbQueue.push_back({ip, manual});
  if (manual) addSystemLog("CLOUD", "Native mode: " + ip + " queued for preparation (pair + Marge by name)");
}
void queueMiniBosePrepare(const String& ip) {
  mbFailsByIp.erase(ip);
  mbEnqueue(ip, true);
}

String miniBoseHost();
static int miniBosePrepState(const String& ip) {
  extern String bose_account_id;
  HTTPClient h; h.begin("http://" + ip + ":8090/info"); h.setTimeout(2000);
  int st = -1;
  if (h.GET() == 200) {
    String s = h.getString();
    bool mine = s.indexOf("<margeAccountUUID>" + bose_account_id + "</margeAccountUUID>") != -1;

    st = !mine ? 2 : (s.indexOf(miniBoseHost()) != -1 ? 1 : 0);
  }
  h.end();
  return st;
}

static int mbQueueAllAuto() {
  int n = 0;
  for (int k = 0; k < radarSpeakerCount; k++) {
    if (radarSpeakers[k].ip.length() < 7 || radarSpeakers[k].isOffline) continue;
    if (mbFailsByIp.count(radarSpeakers[k].ip) && mbFailsByIp[radarSpeakers[k].ip] >= 3) continue;
    mbEnqueue(radarSpeakers[k].ip, false); n++;
  }
  return n;
}

void queueAllMiniBosePrepare() {
  mbFailsByIp.clear();
  int n = mbQueueAllAuto();
  mbLastSweepMs = millis();
  addSystemLog("CLOUD", "Native mode: checking " + String(n) + " speaker(s); missing ones are prepared one at a time (each reboots ~1 min)");
}
void loopMiniBosePrepare() {

  if (!STPRO_BOSE_ONLY) {
    if (!mbQueue.empty() || mbStage != 0) { mbQueue.clear(); mbStage = 0; addSystemLog("CLOUD", "Native mode: preparation cancelled (Classic mode)"); }
    return;
  }
  { extern void loopNativeResync(); loopNativeResync(); }
  if ((long)(millis() - mbAt) < 0) return;

  {
    static unsigned long accSweepMs = 0;
    if (mbStage == 0 && mbQueue.empty() && millis() > 120000UL && (accSweepMs == 0 || millis() - accSweepMs > 300000UL)) {
      accSweepMs = millis();
      extern void adoptBoseAccountFromSpeakers(const String& exceptIp);
      extern String bose_account_id;
      adoptBoseAccountFromSpeakers("");
      for (int k = 0; k < radarSpeakerCount; k++) {
        String ip = radarSpeakers[k].ip;
        if (ip.length() < 7 || radarSpeakers[k].isOffline) continue;
        if (mbFailsByIp.count(ip) && mbFailsByIp[ip] >= 3) continue;
        if (ipFactoryHeld(ip)) continue;
        HTTPClient hi; hi.begin("http://" + ip + ":8090/info"); hi.setTimeout(1500);
        String s = (hi.GET() == 200) ? hi.getString() : "";
        hi.end();
        if (s.length() == 0) continue;
        String acc = "";
        int a = s.indexOf("<margeAccountUUID>");
        if (a != -1) { a += 18; acc = s.substring(a, s.indexOf('<', a)); acc.trim(); }
        if (acc == bose_account_id) continue;
        if (!(acc.length() == 0 || acc == "1234567")) continue;
        if (!isSpeakerInStandby(ip)) continue;
        addSystemLog("CLOUD", "Automatic speaker account: '" + radarSpeakers[k].name + "' (" + ip + ") has account " +
                     (acc.length() ? acc : String("empty")) + " -> setting " + bose_account_id + " (reboots ~1 min)");
        mbEnqueue(ip, true);
        break;
      }
    }
  }

  if (mbStage == 0) {
    if (mbQueue.empty()) return;
    mbIp = mbQueue.front().ip; mbCurManual = mbQueue.front().manual; mbQueue.erase(mbQueue.begin());
    mbStage = 1; mbTries = 0; mbBusyWaits = 0;
    if (!mbCurManual) {
      if (!isN7FlagEnabled(N7_FLAG_AUTO_PREPARE)) { mbStage = 0; return; }
      if (ipFactoryHeld(mbIp)) { mbStage = 0; return; }
      int st = miniBosePrepState(mbIp);
      if (st == 2) {
        static std::map<String, bool> mbOtherNoted;
        if (!mbOtherNoted[mbIp]) { mbOtherNoted[mbIp] = true;
          addSystemLog("CLOUD", "Native mode: " + mbIp + " has another account (not the STPro one): NOT changed automatically. To switch it to Native mode use 'Prepare speaker'"); }
      }
      if (st != 0) { mbStage = 0; mbAt = millis() + 500UL; return; }
      addSystemLog("CLOUD", "Native mode: " + mbIp + " (STPro account) points to another name/IP -> re-pointing it");
    }
  }

  if (mbTries == 0) {
    HTTPClient hn; hn.begin("http://" + mbIp + ":8090/nowPlaying"); hn.setTimeout(2000);
    bool playing = (hn.GET() == 200 && hn.getString().indexOf("PLAY_STATE") != -1);
    hn.end();
    if (playing) {
      if (!mbCurManual) { addSystemLog("CLOUD", "Native mode: " + mbIp + " is playing; it will be prepared on the next pass"); mbStage = 0; mbAt = millis() + 1000UL; return; }
      if (mbBusyWaits < 30) { mbBusyWaits++; mbAt = millis() + 120000UL; return; }
    }
  }
  extern bool prepareMiniBoseSpeaker(const String& ip, String& outMsg);
  String m;
  bool ok = prepareMiniBoseSpeaker(mbIp, m);

  if (!ok && m == "PENDING" && ++mbTries < 8) { mbAt = millis() + 15000UL; return; }
  if (ok) mbFailsByIp.erase(mbIp);
  else {
    uint8_t f = ++mbFailsByIp[mbIp];
    addSystemLog("CLOUD", "❌ Native mode: could not prepare " + mbIp + " (" + m + ")" +
                 (f >= 3 ? " — 3 failures: no more automatic tries (use Prepare or choose Native mode again)" : ""));
  }
  mbStage = 0;
  mbAt = millis() + (ok ? 90000UL : 5000UL);
}

void loopCloudRepoint() {
  if (!isN7FlagEnabled(N7_FLAG_REPOINT)) return;
  if (millis() < 120000UL) return;
  if ((long)(millis() - lastRepointStepMs) < 20000L) return;
  lastRepointStepMs = millis();
  extern String getCloudServerIp();
  extern void setCloudServerIp(const String& ip);
  String oldIp = getCloudServerIp();
  String nowIp = WiFi.localIP().toString();
  if (oldIp.length() < 7 || nowIp == "0.0.0.0" || oldIp == nowIp) { repointAnnounced = false; return; }
  if (radarSpeakerCount == 0) return;
  if (!repointAnnounced) {
    repointAnnounced = true;
    repointIdx = 0; repointPendingInSweep = 0; repointUnknownInSweep = 0;
    addSystemLog("CLOUD", "🔁 ESP32 IP changed (" + oldIp + " -> " + nowIp + "): re-pointing speakers automatically");
    extern void raiseHealthAlert(uint8_t level, const String& msg);
    raiseHealthAlert(1, "ESP32 IP changed: re-pointing speakers (info)");
  }
  if (repointIdx >= radarSpeakerCount) {

    if (repointPendingInSweep == 0 && repointUnknownInSweep == 0) {
      setCloudServerIp(nowIp);
      addSystemLog("CLOUD", "✅ Re-pointing done: no speaker points to " + oldIp + " anymore");
      repointAnnounced = false;
    }
    repointIdx = 0; repointPendingInSweep = 0; repointUnknownInSweep = 0;
    return;
  }
  CachedSpeakerState& rs = radarSpeakers[repointIdx++];
  if (rs.ip.length() < 7) return;
  if (rs.isOffline) { repointUnknownInSweep++; return; }
  if (ipFactoryHeld(rs.ip)) return;
  bool ok = false;
  String marge = readSpeakerMargeUrl(rs.ip, ok);
  if (!ok) { repointUnknownInSweep++; return; }

  String targetIp;
  stproMargeKind(marge, nowIp, &targetIp);
  bool pointsOld = (targetIp == oldIp);
  if (!pointsOld) return;
  repointPendingInSweep++;
  if (rs.source != "STANDBY") return;
  auto t = repointLastTryByIp.find(rs.ip);
  if (t != repointLastTryByIp.end() && millis() - t->second < 600000UL) return;
  repointLastTryByIp[rs.ip] = millis();
  addSystemLog("CLOUD", "🔁 Re-pointing '" + rs.name + "' (" + rs.ip + ") from " + oldIp + " to " + nowIp +
               " (Marge http://" + stproMargeHost(nowIp) + "/marge; it reboots; the account is not changed)");
  bool res = injectNvramCloudConfig(rs.ip, nowIp, bose_account_id, true);
  addSystemLog("CLOUD", String(res ? "✅" : "❌") + " Re-pointing '" + rs.name + "' -> " + (res ? "OK" : "port 17000 not answering"));
}

static int upgIdx = 0;
static unsigned long upgNextMs = 0;
static std::map<String, unsigned long> upgLastTryByIp;
void loopMargeUpgrade() {
  if (!isN7FlagEnabled(N7_FLAG_AUTO_UPGRADE)) return;
  if (millis() < 180000UL || (long)(millis() - upgNextMs) < 0) return;
  upgNextMs = millis() + 20000UL;
  extern String getCloudServerIp();
  String nowIp = WiFi.localIP().toString();
  String saved = getCloudServerIp();
  if (nowIp == "0.0.0.0" || (saved.length() >= 7 && saved != nowIp)) return;
  if (radarSpeakerCount == 0) return;
  if (upgIdx >= radarSpeakerCount) upgIdx = 0;
  CachedSpeakerState& rs = radarSpeakers[upgIdx++];
  if (rs.ip.length() < 7 || rs.isOffline || rs.source != "STANDBY") return;
  if (ipFactoryHeld(rs.ip)) return;
  bool ok = false;
  String marge = readSpeakerMargeUrl(rs.ip, ok);
  if (!ok) return;
  char k = stproMargeKind(marge, nowIp);
  if (!(k == 't' || k == 'n' || k == 'i')) return;
  uint8_t f = getMargeForm();
  char want = (f == 0) ? 't' : (f == 3 ? 'i' : 'n');
  if (k == want) return;
  auto t = upgLastTryByIp.find(rs.ip);
  if (t != upgLastTryByIp.end() && millis() - t->second < 1800000UL) return;
  upgLastTryByIp[rs.ip] = millis();
  String host = stproMargeHost(nowIp);
  addSystemLog("CLOUD", "🔁 '" + rs.name + "' (" + rs.ip + ") points to the STPro in another form -> switching it to http://" + host +
               "/marge (it reboots; the account is not changed)");
  bool res = injectNvramCloudConfig(rs.ip, nowIp, bose_account_id, true, host);
  addSystemLog("CLOUD", String(res ? "✅" : "❌") + " '" + rs.name + "' -> " + (res ? "OK" : "port 17000 not answering"));
  upgNextMs = millis() + 180000UL;
}

static int srvIdx = 0;
static unsigned long srvNextMs = 0;
static std::map<String, unsigned long> srvLastTryByIp;
static std::map<String, uint8_t> srvFailsByIp;
static bool srvIsProtectedName(const String& nameIn) {
  String n = nameIn; n.toLowerCase();
  (void)n; return false;   // no speaker is excluded by name in the public build
}
void loopServerMaster() {
  if (millis() < 240000UL || (long)(millis() - srvNextMs) < 0) return;
  srvNextMs = millis() + 20000UL;
  extern bool isStproServerMaster();
  extern bool isStproServerSeen();
  extern String getCloudServerIp();
  bool on = isStproServerMaster();
  if (on && !isStproServerSeen()) return;
  String nowIp = WiFi.localIP().toString();
  if (nowIp == "0.0.0.0" || radarSpeakerCount == 0) return;
  String saved = getCloudServerIp();
  if (on && saved.length() >= 7 && saved != nowIp) return;
  if (srvIdx >= radarSpeakerCount) srvIdx = 0;
  CachedSpeakerState& rs = radarSpeakers[srvIdx++];
  if (rs.ip.length() < 7 || rs.isOffline || rs.source != "STANDBY") return;
  if (srvFailsByIp[rs.ip] >= 3) return;
  auto t = srvLastTryByIp.find(rs.ip);
  if (t != srvLastTryByIp.end() && millis() - t->second < 1800000UL) return;
  bool ok = false;
  String marge = readSpeakerMargeUrl(rs.ip, ok);
  if (!ok) return;
  char k = stproMargeKind(marge, nowIp);
  bool res = false;
  if (on) {

    if (k != 'b' && k != '-' && k != 'x' && k != 'o') return;
    if (ipFactoryHeld(rs.ip)) return;
    if (srvIsProtectedName(rs.name)) {
      static std::map<String, bool> noted;
      if (!noted[rs.ip]) { noted[rs.ip] = true; addSystemLog("CLOUD", "STPro server: '" + rs.name + "' is still on the factory cloud; it is excluded from automatic re-pointing"); }
      return;
    }
    srvLastTryByIp[rs.ip] = millis();
    addSystemLog("CLOUD", "🔁 STPro server: '" + rs.name + "' (" + rs.ip + ") " +
                 String(k == 'b' ? "was on the factory cloud" : (k == '-' ? "had no server" : ("pointed to '" + marge + "'"))) +
                 " -> switching it to http://" +
                 stproMargeHost(nowIp) + "/marge (it reboots; the account is not changed)");
    res = injectNvramCloudConfig(rs.ip, nowIp, bose_account_id, true);
    if (res) noteCloudServerIpInUse(nowIp);
  } else {
    if (!(k == 't' || k == 'n' || k == 'i' || k == 'x')) return;
    srvLastTryByIp[rs.ip] = millis();
    addSystemLog("CLOUD", "↩️ STPro server OFF: returning '" + rs.name + "' (" + rs.ip + ") to the factory cloud (it reboots; the account is not changed)");
    res = revertNvramCloudConfig(rs.ip);
  }
  if (res) srvFailsByIp.erase(rs.ip); else srvFailsByIp[rs.ip]++;
  addSystemLog("CLOUD", String(res ? "✅" : "❌") + " '" + rs.name + "' -> " + (res ? "OK" : "port 17000 not answering") +
               (srvFailsByIp[rs.ip] >= 3 ? " (3 failures: no more automatic tries)" : ""));
  srvNextMs = millis() + 180000UL;
}

#define NP_STABLE_MS   150000UL
#define NP_CHECK_MS    15000UL
#define NP_GW_EVERY_MS 30000UL
static unsigned long npPendingSince = 0, npStableSince = 0, npLastCheck = 0, npLastGw = 0;
static String npWhy = "", npIpBefore = "";
static uint8_t npGwFails = 0;
static bool npGwEverOk = false;
static bool npReachable() {
  IPAddress gw = WiFi.gatewayIP();
  if (gw != IPAddress(0, 0, 0, 0)) {
    for (uint16_t port : { (uint16_t)80, (uint16_t)53, (uint16_t)443 }) {
      WiFiClient c;
      if (c.connect(gw, port, 400)) { c.stop(); npGwEverOk = true; return true; }
    }
  }
  for (int k = 0; k < radarSpeakerCount && k < 3; k++) {
    if (radarSpeakers[k].ip.length() < 7) continue;
    WiFiClient c;
    if (c.connect(radarSpeakers[k].ip.c_str(), 8090, 400)) { c.stop(); return true; }
  }
  return false;
}
void netPoliceOnWifiBack(unsigned long cutSec) {
  if (npPendingSince == 0) { npPendingSince = millis(); npWhy = "STPro Wi-Fi reconnected after " + String(cutSec) + " s"; }
  npStableSince = 0;
  addSystemLog("NETWORK", "🚓 Network guard: Wi-Fi is back (" + String(cutSec) + " s without link). Waiting for a STABLE network " +
               String(NP_STABLE_MS / 60000.0, 1) + " min before acting");
}
void netPoliceNoteIpBefore(const String& ip) { if (ip.length() >= 7 && ip != "0.0.0.0" && npIpBefore.length() == 0) npIpBefore = ip; }
void loopNetPolice() {
  extern bool isNetPoliceEnabled();
  if (!isNetPoliceEnabled()) { npPendingSince = 0; return; }
  unsigned long now = millis();
  if (WiFi.status() != WL_CONNECTED) { npStableSince = 0; return; }
  String myIp = WiFi.localIP().toString();
  if (npIpBefore.length() == 0 && npPendingSince == 0) npIpBefore = myIp;

  if (npPendingSince == 0) {
    if (now - npLastGw < NP_GW_EVERY_MS) return;
    npLastGw = now;
    if (!npReachable()) {
      if (npGwEverOk && ++npGwFails >= 4) {
        npPendingSince = now; npStableSince = 0; npGwFails = 0;
        npWhy = "gateway not answering ~2 min (router reboot?)";
        addSystemLog("NETWORK", "🚓 Network guard: " + npWhy + ". No reconnect or re-pointing until the network is stable");
      }
    } else { npGwFails = 0; npIpBefore = myIp; }
    return;
  }

  if (now - npLastCheck < NP_CHECK_MS) return;
  npLastCheck = now;
  if (!npReachable()) { npStableSince = 0; return; }
  if (npStableSince == 0) { npStableSince = now; return; }
  if (now - npStableSince < NP_STABLE_MS) return;

  unsigned long waited = (now - npPendingSince) / 1000;
  bool ipChanged = (npIpBefore.length() >= 7 && npIpBefore != myIp);
  addSystemLog("NETWORK", "🚓 Network guard: network STABLE after " + String(waited) + " s (" + npWhy + ")" +
               (ipChanged ? (". STPro IP changed " + npIpBefore + " -> " + myIp + ": re-pointing automatically") : ". IP unchanged"));
  extern void checkEspIpGuardian(const String& currentEspIp);
  checkEspIpGuardian(myIp);
  extern void rsOnNetworkEvent(const String& why);
  rsOnNetworkEvent(npWhy);
  extern void raiseHealthAlert(uint8_t level, const String& msg);
  raiseHealthAlert(1, "Network guard: " + npWhy + (ipChanged ? (" · IP " + npIpBefore + " -> " + myIp) : String("")));
  npPendingSince = 0; npStableSince = 0; npIpBefore = myIp;
}

String getSpotifyTrueTargetIp() {
  return preferencias.getString("n7_spt_ip", "");
}
bool isSpotifyTrueTarget(const String& ip) {

  if (!STPRO_BOSE_ONLY) return false;
  return ip.length() >= 7;
}

String miniBoseHost() {
  return stproMargeHost(WiFi.localIP().toString());
}

bool prepareMiniBoseSpeaker(const String& ip, String& outMsg) {
  extern String bose_account_id;

  extern void adoptBoseAccountFromSpeakers(const String& exceptIp);
  adoptBoseAccountFromSpeakers(ip);

  bool already = false;
  {
    HTTPClient h0;
    h0.begin("http://" + ip + ":8090/info");
    h0.setTimeout(2000);
    already = (h0.GET() == 200 && h0.getString().indexOf("<margeAccountUUID>" + bose_account_id + "</margeAccountUUID>") != -1);
    h0.end();
  }
  String myIp = WiFi.localIP().toString();
  if (already) {
    delay(500);
    bool ok0 = injectNvramCloudConfig(ip, myIp, bose_account_id, true);
    outMsg = ok0 ? "OK" : "17000 not answering";
    if (ok0) noteCloudServerIpInUse(myIp);
    addSystemLog("CLOUD", String(ok0 ? "✅" : "❌") + " Native mode: " + ip + " (already paired, account " + bose_account_id +
                 ") apuntada a " + miniBoseHost() + " -> " + outMsg);
    return ok0;
  }
  HTTPClient h;
  h.begin("http://" + ip + ":8090/setMargeAccount");
  h.setTimeout(4000);
  h.addHeader("Content-Type", "text/xml");
  int code = h.POST("<PairDeviceWithAccount><accountId>" + bose_account_id + "</accountId><userAuthToken>Bearer STPro</userAuthToken></PairDeviceWithAccount>");
  h.end();

  HTTPClient hi;
  hi.begin("http://" + ip + ":8090/info");
  hi.setTimeout(2000);
  bool paired = (hi.GET() == 200 && hi.getString().indexOf("<margeAccountUUID>" + bose_account_id + "</margeAccountUUID>") != -1);
  hi.end();
  if (!paired) { outMsg = "PENDING"; return false; }
  delay(1500);
  bool ok = injectNvramCloudConfig(ip, myIp, bose_account_id, true);
  outMsg = ok ? "OK" : "17000 not answering";
  if (ok) noteCloudServerIpInUse(myIp);
  addSystemLog("CLOUD", String(ok ? "✅" : "❌") + " Native mode: " + ip + " paired (account " + bose_account_id +
               ") and pointed to " + miniBoseHost() + " -> " + outMsg);
  return ok;
}
static std::vector<String> spotifyTrueSeenRoutes;
void noteSpotifyTrueRequest(const String& method, const String& uri) {
  String key = method + " " + uri;
  int q = key.indexOf('?');
  if (q != -1) key = key.substring(0, q);
  for (const String& s : spotifyTrueSeenRoutes) if (s == key) return;
  if (spotifyTrueSeenRoutes.size() >= 40) return;
  spotifyTrueSeenRoutes.push_back(key);
  addSystemLog("CLOUD", "🧪 Native Spotify: new request from the test speaker -> " + key);
}
void onSpotifyTrueFlagChanged() {
  spotifyTrueSeenRoutes.clear();
  if (STPRO_BOSE_ONLY) {
    String ip = serverApp.arg("ip");
    if (ip.length() < 7) ip = last_known_ip;
    preferencias.putString("n7_spt_ip", ip);
    addSystemLog("CLOUD", "Native mode ON: use 'Prepare speaker' on each speaker (it pairs and reboots once).");
  } else {
    addSystemLog("CLOUD", "Classic mode: prepared speakers drop their own Spotify after rebooting.");
  }
}

bool isLongPressSaveArmed(const String& ip) {
  auto it = longPressSnaps.find(ip);
  return it != longPressSnaps.end() && (long)(millis() - it->second.untilMs) <= 0;
}

void handleBose() {
  registrarActividadWeb();
  String action = serverApp.arg("action");

  if (action == "volume" || action == "key" || action == "play_preset" || action == "set_bass" ||
      action == "set_zone" || action == "add_zone_slave" || action == "remove_zone_slave" || action == "dissolve_zone") {
    lastUserCommandTime = millis();
  }

  if (action == "save_config") {
    String n_ssid   = serverApp.hasArg("ssid") ? serverApp.arg("ssid") : "";
    String n_pass   = serverApp.hasArg("pass") ? serverApp.arg("pass") : "";
    String n_client = serverApp.hasArg("client") ? serverApp.arg("client") : "";
    String n_secret = serverApp.hasArg("secret") ? serverApp.arg("secret") : "";
    String n_mdns   = serverApp.hasArg("mdns") ? serverApp.arg("mdns") : "";
    String n_lang   = serverApp.hasArg("lang") ? serverApp.arg("lang") : "";

    if (n_ssid == "") n_ssid = wifi_ssid;
    if (n_pass == "") n_pass = wifi_pass;
    if (n_client == "") n_client = spot_client;
    if (n_secret == "" || n_secret.indexOf('*') != -1) n_secret = spot_secret;
    if (n_mdns == "") n_mdns = mdns_name;
    if (n_mdns == "") n_mdns = "soundtouch";

    guardarConfig(n_ssid, n_pass, n_mdns, n_client, n_secret, bose_account_id, n_lang);
    initMemoria();
    if (MDNS.begin(mdns_name.c_str())) {
      Serial.println("[MDNS] Reconfigurado a: http://" + mdns_name + ".local");
    }
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "set_language") {
    String lang = serverApp.hasArg("lang") ? serverApp.arg("lang") : "es";
    setUiLanguage(lang);
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  String ip     = serverApp.arg("ip");
  String mac    = serverApp.arg("mac");

  {
    extern void noteWebClient(const String& clientIp, const String& speakerIp, bool isUserCommand);
    extern void noteCommandOrigin(const String& speakerIp, const String& origin);
    String webClientIp = serverApp.client().remoteIP().toString();
    bool isUserCmd = (action == "play_preset" || action == "key" || action == "volume" ||
                      action == "set_zone" || action == "add_zone_slave" || action == "remove_zone_slave" ||
                      action == "dissolve_zone" || action == "room_handoff" || action == "play_spotify" ||
                      action == "spotify_ctrl" || action == "play_radio" || action == "sleep" ||
                      action == "key_note");
    String targetForClient = (action == "room_handoff")
                             ? (serverApp.hasArg("to_ip") ? serverApp.arg("to_ip") : serverApp.arg("target_ip"))
                             : ip;
    noteWebClient(webClientIp, targetForClient, isUserCmd);

    if ((isUserCmd || action == "seek") && action != "sleep") {
      if (ip.length() >= 7) noteSpeakerAttentionForAlarm(ip, "WebApp " + action);
      if (action == "room_handoff") {
        String hf = serverApp.hasArg("from_ip") ? serverApp.arg("from_ip") : "";
        if (hf.length() >= 7) noteSpeakerAttentionForAlarm(hf, "WebApp handoff");
        if (targetForClient.length() >= 7) noteSpeakerAttentionForAlarm(targetForClient, "WebApp handoff");
      }
    }
    if (action == "play_preset" || action == "play_spotify" || action == "play_radio") {
      noteCommandOrigin(ip, "WebApp " + webClientIp);
    } else if ((action == "key" || action == "key_note") && ip.length() >= 7) {

      addActivityLog("KEY", serverApp.arg("val") + " -> " + ip + " [" + cuentaLabelBocina(ip) + "] from " + webClientIp);
    }
  }

  bool ghostIp = ip != "UNKNOWN" && ip.length() >= 7 && stpForeignGhost(ip);
  if (ghostIp && (action == "now_playing" || action == "get_volume")) { serverApp.send(200, "text/xml", ""); return; }
  if (ip != "" && ip != "UNKNOWN" && ip.length() >= 7 && !ghostIp) {
    last_known_ip = ip;
    preferencias.putString("last_ip", ip);
    gabboListener.registerSpeaker(ip);
    // A page asking about a speaker does not prove it is alive: only add the one that is missing or has no MAC yet.
    bool inRadar = false;
    for (int i = 0; i < radarSpeakerCount; i++)
      if (radarSpeakers[i].ip == ip) { inRadar = radarSpeakers[i].mac.length() >= 10; break; }
    if (!inRadar) registerRadarSpeaker(ip, "", mac);
  }
  String val    = serverApp.arg("val");
  String id     = serverApp.arg("id");
  String myIp   = WiFi.localIP().toString();

  if (action == "get_network_radar") {
    serverApp.sendHeader("X-STPro-Id", WiFi.macAddress()); // lets the page notice that another STPro answers
    serverApp.send(200, "application/json", getNetworkRadarJson());
    return;
  }

  if (action == "key_note") {
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "room_handoff") {
    String fromIp = serverApp.hasArg("from_ip") ? serverApp.arg("from_ip") : ip;
    String toIp   = serverApp.hasArg("to_ip") ? serverApp.arg("to_ip") : serverApp.arg("target_ip");
    String msg = "";
    unsigned long hoStart = millis();
    bool ok = executeRoomHandoff(fromIp, toIp, msg);

    addSystemLog("HANDOFF", "Transfer " + fromIp + " -> " + toIp + " from " + serverApp.client().remoteIP().toString() +
                 " -> " + String(ok ? "OK" : ("FAILED: " + msg)) + " (" + String((millis() - hoStart) / 1000.0, 1) + " s)");
    if (ok) {
      extern void queuePlaybackVerify(const String& ip, const String& label);
      queuePlaybackVerify(toIp, "Transfer from " + fromIp);
    }
    serverApp.send(ok ? 200 : 500, "text/plain", ok ? "OK" : msg);
    return;
  }

  if (action == "unlink_spotify") {
    extern void desvincularSpotify();
    desvincularSpotify();
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "set_vault_synced") {
    extern void setVaultSynced(bool synced);
    setVaultSynced(true);
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "set_timezone") {
    extern void setTimeZone(String tz);
    setTimeZone(serverApp.arg("tz"));
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "preset_logs") {
    serverApp.send(200, "application/json", getPresetLogsJson());
    return;
  }

  if (action == "system_logs" || action == "logs") {
    extern String getSystemLogsJson();
    serverApp.send(200, "application/json", getSystemLogsJson());
    return;
  }

  { extern bool rsHandleAction(const String& action); if (rsHandleAction(action)) return; }
  { extern bool spkSetupHandleAction(const String& action); if (spkSetupHandleAction(action)) return; }

  if (action == "get_n7_flags") {

    String j = getN7FlagsJson();
    extern bool isNetPoliceEnabled();
    extern bool isStproServerMaster();
    extern void noteStproServerSeen();
    if (serverApp.hasArg("panel")) noteStproServerSeen();
    j = j.substring(0, j.length() - 1) + ",\"marge_form\":" + String(getMargeForm()) +
        ",\"srv_master\":" + String(isStproServerMaster() ? "true" : "false") +
        ",\"net_police\":" + String(isNetPoliceEnabled() ? "true" : "false") + "}";
    serverApp.send(200, "application/json", j);
    return;
  }
  if (action == "set_srv_master") {
    extern void setStproServerMaster(bool on);
    setStproServerMaster(val == "1" || val == "true");
    extern void noteStproServerSeen();
    noteStproServerSeen();
    serverApp.send(200, "text/plain", "OK");
    return;
  }
  if (action == "set_net_police") {
    extern void setNetPoliceEnabled(bool on);
    setNetPoliceEnabled(val == "1" || val == "true");
    serverApp.send(200, "text/plain", "OK");
    return;
  }
  if (action == "set_marge_form") {
    int v = val.toInt();
    if (v < 0 || v > 3) { serverApp.send(400, "text/plain", "ERROR"); return; }
    setMargeForm((uint8_t)v);
    serverApp.send(200, "text/plain", "OK");
    return;
  }
  if (action == "set_n7_flag") {
    int fIdx = n7FlagIndexByName(serverApp.arg("name"));
    if (fIdx < 0) { serverApp.send(400, "text/plain", String("Unknown switch")); return; }
    setN7Flag(fIdx, val == "1" || val == "true");
    if (fIdx == N7_FLAG_SPOTIFY_TRUE) {
      extern void onSpotifyTrueFlagChanged();
      onSpotifyTrueFlagChanged();
    }
    serverApp.send(200, "application/json", getN7FlagsJson());
    return;
  }

  if (action == "save_spotify_dev") {
    String c = serverApp.arg("client"), s = serverApp.arg("secret");
    c.trim(); s.trim();

    { bool masked = s.length() > 0; for (unsigned i = 0; i < s.length(); i++) if (s[i] != '*') { masked = false; break; }
      if (masked) s = spot_secret; }
    // Client Secret is optional: without it the PKCE flow is used.
    if (c.length() < 10 || (s.length() > 0 && s.length() < 10)) { serverApp.send(400, "text/plain", "ERROR"); return; }
    extern void guardarConfigSpotify(String n_client, String n_secret);
    guardarConfigSpotify(c, s);
    extern void setVaultSynced(bool synced);
    setVaultSynced(true);
    serverApp.send(200, "text/plain", "OK");
    return;
  }
  if (action == "set_mode") {

    serverApp.send(200, "application/json", getN7FlagsJson());
    return;
  }
  if (action == "get_double_tap") {
    serverApp.send(200, "application/json", "{\"enabled\":" + String(isDoubleTapEnabled() ? "true" : "false") + "}");
    return;
  }

  if (action == "set_double_tap") {
    setDoubleTapEnabled(val == "1" || val == "true");
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "get_power_settings") {
    serverApp.send(200, "application/json", getPowerSettingsJson());
    return;
  }
  if (action == "set_auto_off") {
    setAutoOffMinutes(val.toInt());
    addSystemLog("POWER", "STPro auto-off: " + (getAutoOffMinutes() > 0 ? (String(getAutoOffMinutes()) + " min") : String("OFF")) +
                 " from " + serverApp.client().remoteIP().toString());
    serverApp.send(200, "text/plain", "OK");
    return;
  }
  if (action == "set_power_saving") {
    String psIp = serverApp.arg("ip");
    bool en = (val == "1" || val == "true");
    String psMac = getMacFromRadar(psIp);
    if (isPowerSavingCapable(psIp, psMac) != 1) {
      serverApp.send(200, "text/plain", "NOT_CAPABLE");
      return;
    }
    bool ok = setBosePowerSaving(psIp, en);
    if (ok && psMac.length() >= 6) preferencias.remove(("zs" + psMac).c_str());
    String psName = psIp;
    for (int i = 0; i < radarSpeakerCount; i++) if (radarSpeakers[i].ip == psIp) { psName = radarSpeakers[i].name; radarSpeakers[i].psOverridden = true; }
    addSystemLog("POWER", "Speaker power saving " + String(en ? "ON" : "OFF") + " on '" + psName + "' " +
                 (ok ? "" : "(NO ANSWER) ") + "from " + serverApp.client().remoteIP().toString());
    serverApp.send(200, "text/plain", ok ? "OK" : "ERROR");
    return;
  }

  if (action == "clear_logs") {
    extern void clearSystemLogs();
    extern void clearActivityLogs();
    extern void clearPresetLogs();
    clearSystemLogs();
    clearActivityLogs();
    clearPresetLogs();
    addSystemLog("LOG", "🗑️ Log cleared from " + serverApp.client().remoteIP().toString() + " (system, activity and presets)");
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "reset_health") {
    extern void resetHealthAlerts();
    resetHealthAlerts();
    extern void rsClearAllSuggestions();
    rsClearAllSuggestions();
    addSystemLog("ALERT", "Status alerts and 💡 tips cleared from " + serverApp.client().remoteIP().toString());
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "get_esp_ip") {
    serverApp.send(200, "application/json", "{\"ip\":\"" + myIp + "\"}");
    return;
  }

  if (action == "set_liberated") {
    extern void setSpeakerLiberatedState(const String& ip_or_mac, bool liberated);
    setSpeakerLiberatedState(ip, val == "1" || val == "true");
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "prime_zeroconf") {

    bool ok = primeZeroConfSpotify(ip, serverApp.arg("reset") == "1");
    serverApp.send(200, "text/plain", ok ? "OK" : "ERROR");
    return;
  }

  if (action == "get_presets_info") {
    String spk = serverApp.hasArg("speaker") ? serverApp.arg("speaker") : (serverApp.hasArg("ip") ? serverApp.arg("ip") : "");
    String spkMac = serverApp.hasArg("mac") ? serverApp.arg("mac") : "";
    if (spkMac == "" && spk != "") spkMac = getMacFromRadar(spk);

    extern const int PRESET_IDS[12];
    extern int getPresetsMode();
    extern String getPresetBocina(String mac, int num);
    extern String getVirtualPreset(int num);
    extern String escapeJsonString(const String& s);

    String json = "[";
    for (int i = 0; i < 12; i++) {
      int pId = PRESET_IDS[i];
      String data = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, pId) : getVirtualPreset(pId);
      String src = "", uri = "", name = "Preset " + String(pId);
      int vol = 0;
      if (data.length() > 0 && data != "|") {
        int s1 = data.indexOf('|');
        if (s1 != -1) {
          src = data.substring(0, s1);
          String rest = data.substring(s1 + 1);
          int s2 = rest.indexOf('|');
          uri = (s2 != -1) ? rest.substring(0, s2) : rest;
          String remaining = (s2 != -1) ? rest.substring(s2 + 1) : "";
          int s3 = remaining.indexOf('|');
          name = (s3 != -1) ? remaining.substring(0, s3) : (remaining.length() > 0 ? remaining : name);
          vol = (s3 != -1) ? remaining.substring(s3 + 1).toInt() : 0;
        }
      }
      if (i > 0) json += ",";
      json += "{\"id\":" + String(pId) + ",\"source\":\"" + escapeJsonString(src) + "\",\"uri\":\"" + escapeJsonString(uri) + "\",\"name\":\"" + escapeJsonString(name) + "\",\"volume\":" + String(vol) + "}";
    }
    json += "]";
    serverApp.send(200, "application/json", json);
    return;
  }

  if (action == "clear_active_preset") {
    String spk = serverApp.hasArg("speaker") ? serverApp.arg("speaker") : (serverApp.hasArg("ip") ? serverApp.arg("ip") : "");
    if (spk.length() > 0) {
      setSpeakerActivePreset(spk, 0);
      String spkMac = getMacFromRadar(spk);
      if (spkMac.length() >= 6) setSpeakerActivePreset(spkMac, 0);
    }
    serverApp.send(200, "text/plain", "OK");
    return;
  }

  if (action == "cloud_ipcheck") {

    extern String getCloudServerIp();
    serverApp.send(200, "text/plain", getCloudServerIp() + "|" + WiFi.localIP().toString());
    return;
  }

  if (ip == "") { serverApp.send(400, "text/plain", String("Missing IP")); return; }
  // The selected speaker is offline: empty answer at once (same as a failed read) and one real try every 10 s.
  if ((action == "now_playing" || action == "get_volume") && isSpeakerConfirmedOfflineByRadar(ip)) {
    static unsigned long offAskMs = 0;
    if (action != "now_playing" || (offAskMs != 0 && millis() - offAskMs < 10000UL)) {
      serverApp.send(200, "text/xml", "");
      return;
    }
    offAskMs = millis();
  }
  HTTPClient http;
  http.setConnectTimeout(1500);
  String url = "http://" + ip + ":8090/";

  if (action == "now_playing") {
    http.begin(url + "nowPlaying");
    http.setTimeout(2500);
    int code = http.GET();
    String npXml = (code == 200) ? http.getString() : "";
    http.end();
    if (code == 200 && isSpeakerConfirmedOfflineByRadar(ip)) registerRadarSpeaker(ip, "", mac); // it answered: it is back

    bool isLir = npXml.indexOf("source=\"LOCAL_INTERNET_RADIO\"") != -1;
    if (npXml.indexOf("source=\"UPNP\"") != -1 || npXml.indexOf("source=\"INTERNET_RADIO\"") != -1 || isLir) {

      int locIdx = npXml.indexOf("location=\"");
      String activeStreamUrl = "";
      if (locIdx != -1) {
        int locEnd = npXml.indexOf("\"", locIdx + 10);
        if (locEnd != -1) activeStreamUrl = npXml.substring(locIdx + 10, locEnd);
      }

      if (isLir) {
        String lirImg;
        activeStreamUrl = stproStreamFromLocation(activeStreamUrl, ip, &lirImg);

        if (lirImg.length() > 0 && npXml.indexOf("IMAGE_PRESENT") == -1) {
          String artTag = "<art artImageStatus=\"IMAGE_PRESENT\">" + escapeXmlString(lirImg) + "</art>";
          int a0 = npXml.indexOf("<art ");
          if (a0 == -1) a0 = npXml.indexOf("<art>");
          if (a0 != -1) {
            int a1 = npXml.indexOf("</art>", a0);
            int aSelf = npXml.indexOf("/>", a0);
            int aEnd = (a1 != -1 && (aSelf == -1 || a1 < aSelf)) ? a1 + 6 : (aSelf != -1 ? aSelf + 2 : -1);
            if (aEnd != -1) npXml = npXml.substring(0, a0) + artTag + npXml.substring(aEnd);
          } else {
            int tc = npXml.indexOf("</nowPlaying>");
            if (tc != -1) npXml = npXml.substring(0, tc) + artTag + npXml.substring(tc);
          }
        }
      }

      String liveTitle = "";
      if (activeStreamUrl.length() > 0) {
        updateRadioMetadataCache(activeStreamUrl);
        liveTitle = cachedStreamTitle;
      }

      if (liveTitle.length() > 0) {

        String liveArtist = "";
        int dash = liveTitle.indexOf(" - ");
        if (dash > 0 && dash + 3 < (int)liveTitle.length()) {
          liveArtist = liveTitle.substring(0, dash); liveArtist.trim();
          liveTitle = liveTitle.substring(dash + 3); liveTitle.trim();
        }
        if (liveArtist.length() > 0) {
          String safeArtist = escapeXmlString(liveArtist);
          int aIdx = npXml.indexOf("<artist>"), aEnd = npXml.indexOf("</artist>");
          if (aIdx != -1 && aEnd != -1) npXml = npXml.substring(0, aIdx + 8) + safeArtist + npXml.substring(aEnd);
          else if (npXml.indexOf("<artist />") != -1) npXml.replace("<artist />", "<artist>" + safeArtist + "</artist>");
          else {
            int tc = npXml.indexOf("</nowPlaying>");
            if (tc != -1) npXml = npXml.substring(0, tc) + "<artist>" + safeArtist + "</artist>" + npXml.substring(tc);
          }
        }
        String safeTitle = escapeXmlString(liveTitle);
        int trackIdx = npXml.indexOf("<track>");
        int trackEndIdx = npXml.indexOf("</track>");
        if (trackIdx != -1 && trackEndIdx != -1) {

          npXml = npXml.substring(0, trackIdx + 7) + safeTitle + npXml.substring(trackEndIdx);
        } else {

          int tagClose = npXml.indexOf("</nowPlaying>");
          if (tagClose != -1) {
            npXml = npXml.substring(0, tagClose) + "<track>" + safeTitle + "</track>" + npXml.substring(tagClose);
          }
        }
      }
    }

    int curActivePreset = getSpeakerActivePreset(ip);
    if (curActivePreset > 0) {
      String spkMac = getMacFromRadar(ip);
      extern int getPresetsMode();
      extern String getPresetBocina(String mac, int num);
      extern String getVirtualPreset(int num);
      String pData = (getPresetsMode() == 1 && spkMac != "") ? getPresetBocina(spkMac, curActivePreset) : getVirtualPreset(curActivePreset);
      int pipe1 = pData.indexOf('|');
      if (pipe1 != -1) {
        String pSrc = pData.substring(0, pipe1);
        String rest = pData.substring(pipe1 + 1);
        int pipe2 = rest.indexOf('|');
        String pUri = (pipe2 != -1) ? rest.substring(0, pipe2) : rest;
        if (pSrc == "SPOTIFY" && npXml.indexOf("source=\"SPOTIFY\"") != -1) {
          if (npXml.indexOf("/playback/container/") != -1 && pUri.length() > 0) {
            String b64Target = base64::encode(pUri);
            if (npXml.indexOf(b64Target) == -1) {
              setSpeakerActivePreset(ip, 0);
              if (spkMac.length() >= 6) setSpeakerActivePreset(spkMac, 0);
              curActivePreset = 0;
            }
          }
        }
      }
    }
    int tagClose = npXml.indexOf("</nowPlaying>");
    if (tagClose != -1) {
      extern unsigned long presetsRev;
      extern String esdkNowPlayingTags(const String& ip, const String& npXml);
      npXml = npXml.substring(0, tagClose) + "<activePreset>" + String(curActivePreset) + "</activePreset>" +
              "<presetsRev>" + String(presetsRev) + "</presetsRev>" + esdkNowPlayingTags(ip, npXml) + npXml.substring(tagClose);
    }

    serverApp.send(200, "text/xml", npXml);
  }
  else if (action == "get_volume") {
    http.begin(url + "volume");
    http.setTimeout(2000);
    http.GET();
    serverApp.send(200, "text/xml", http.getString());
    http.end();
  }
  else if (action == "volume") {
    int volVal = val.toInt();
    if (volVal < 0) volVal = 0;
    if (volVal > 100) volVal = 100;
    http.begin(url + "volume");
    http.setTimeout(1500);
    http.addHeader("Content-Type", "text/xml");
    http.POST("<volume>" + String(volVal) + "</volume>");
    http.end();
    serverApp.send(200, "text/plain", "OK");
  }
  else if (action == "get_bass") {
    bool caps = serverApp.hasArg("caps");
    http.begin(url + (caps ? "bassCapabilities" : "bass"));
    http.setTimeout(1500);
    int code = http.GET();
    if (code == 200) {
      serverApp.send(200, "text/xml", http.getString());
    } else {
      serverApp.send(200, "text/xml", caps ? "<bassCapabilities/>" : "<bass><targetbass>0</targetbass><actualbass>0</actualbass></bass>");
    }
    http.end();
  }

  else if (action == "bt_pair" || action == "bt_clear") {
    http.begin(url + (action == "bt_pair" ? "enterBluetoothPairing" : "clearBluetoothPaired"));
    http.setTimeout(3000);
    int code = http.GET();
    String body = (code > 0) ? http.getString() : String("");
    http.end();
    addSystemLog("SPEAKER", String(action == "bt_pair" ? "📲 Bluetooth: pairing mode" : "🗑️ Bluetooth: clear paired devices") + " on " + ip + " -> HTTP " + String(code));
    serverApp.send(200, "text/xml", code == 200 ? body : String("<errors><error name=\"HTTP_") + String(code) + "\">HTTP " + String(code) + "</error></errors>");
  }
  else if (action == "set_bass") {
    int bassVal = val.toInt();
    if (bassVal < -9) bassVal = -9;
    if (bassVal > 0) bassVal = 0;
    http.begin(url + "bass");
    http.setTimeout(1500);
    http.addHeader("Content-Type", "text/xml");
    int code = http.POST("<bass>" + String(bassVal) + "</bass>");
    http.end();
    serverApp.send((code >= 200 && code < 300) ? 200 : 500, "text/plain", (code >= 200 && code < 300) ? "OK" : "ERROR");
  }
  else if (action == "get_zone") {
    http.begin(url + "getZone");
    http.setTimeout(2000);
    int httpCode = http.GET();
    if (httpCode > 0) {
      serverApp.send(200, "text/xml", http.getString());
    } else {
      serverApp.send(200, "text/xml", "<zone master=\"\" />");
    }
    http.end();
  }
  else if (action == "update_zone") {
    registrarActividadWeb();
    lastManualZoneChangeTime = millis();
    int p1 = val.indexOf('|');
    int p2 = val.indexOf('|', p1 + 1);
    int p3 = val.indexOf('|', p2 + 1);

    if (p1 != -1 && p2 != -1 && p3 != -1) {
      String mMac = val.substring(0, p1);
      String sIP  = val.substring(p1 + 1, p2);
      String sMac = val.substring(p2 + 1, p3);
      String type = val.substring(p3 + 1);

      mMac.replace(":", "");
      mMac.toUpperCase();
      sMac.replace(":", "");
      sMac.toUpperCase();

      if (mMac.length() == 0) {
        HTTPClient hInfo;
        hInfo.begin("http://" + ip + ":8090/info");
        hInfo.setTimeout(1200);
        if (hInfo.GET() == 200) {
          String inf = hInfo.getString();
          int mIdx = inf.indexOf("deviceID=\"");
          if (mIdx != -1) {
            int mEnd = inf.indexOf("\"", mIdx + 10);
            mMac = inf.substring(mIdx + 10, mEnd);
            mMac.replace(":", "");
            mMac.toUpperCase();
          }
        }
        hInfo.end();
      }
      if (sMac.length() == 0) {
        HTTPClient hInfo;
        hInfo.begin("http://" + sIP + ":8090/info");
        hInfo.setTimeout(1200);
        if (hInfo.GET() == 200) {
          String inf = hInfo.getString();
          int mIdx = inf.indexOf("deviceID=\"");
          if (mIdx != -1) {
            int mEnd = inf.indexOf("\"", mIdx + 10);
            sMac = inf.substring(mIdx + 10, mEnd);
            sMac.replace(":", "");
            sMac.toUpperCase();
          }
        }
        hInfo.end();
      }

      int mRad = radarIdxByIp(ip);
      String radSl = (mRad >= 0 && radarSpeakers[mRad].isMaster) ? radarSpeakers[mRad].slaves : String("");

      bool lastSlave = (type == "REMOVE") && (radSl == sMac);
      String xml = "", endpoint = "";
      String mMember = "<member ipaddress=\"" + ip + "\">" + mMac + "</member>";
      String sMember = "<member ipaddress=\"" + sIP + "\">" + sMac + "</member>";
      if (type == "CREATE") {
        xml = "<zone master=\"" + mMac + "\">" + mMember + sMember + "</zone>";
        endpoint = "setZone";
      } else if (type == "ADD") {
        xml = "<zone master=\"" + mMac + "\">" + mMember + sMember + "</zone>";
        endpoint = "addZoneSlave";
      } else if (lastSlave) {
        xml = "<zone master=\"" + mMac + "\" />";
        endpoint = "setZone";
      } else {
        xml = "<zone master=\"" + mMac + "\">" + mMember + sMember + "</zone>";
        endpoint = "removeZoneSlave";
      }

      if (type == "CREATE" || type == "ADD") noteZoneJoin(sIP);
      Serial.println("[MULTIROOM ZONE] Command: " + type + " on master: " + ip + " (" + mMac + ") -> Slave: " + sIP + " (" + sMac + ")");
      Serial.println("[MULTIROOM ZONE] Endpoint: " + endpoint + " Payload: " + xml);

      http.begin(url + endpoint);
      http.setTimeout(2500);
      http.addHeader("Content-Type", "text/xml");
      int httpCode = http.POST(xml);
      String resp = http.getString();
      http.end();

      if (type == "CREATE" && httpCode != 200 && httpCode != 204) {
        Serial.println("[MULTIROOM ZONE] Retrying CREATE with the alternate format (slave member only)...");
        xml = "<zone master=\"" + mMac + "\" senderIPAddress=\"" + ip + "\"><member ipaddress=\"" + sIP + "\">" + sMac + "</member></zone>";
        http.begin(url + endpoint);
        http.setTimeout(2500);
        http.addHeader("Content-Type", "text/xml");
        httpCode = http.POST(xml);
        resp = http.getString();
        http.end();
      }

      Serial.println("[MULTIROOM ZONE] Speaker reply HTTP " + String(httpCode) + ": " + resp);

      lastManualZoneChangeTime = millis();
      if (httpCode == 200 || httpCode == 204) {
        if (type == "REMOVE") {
          if (lastSlave) releaseOrphanSlave(sIP, sMac, ip, mMac);
          int sk = radarIdxByIp(sIP);
          if (sk >= 0) radarFreeSlave(sk);
          if (mRad >= 0) {
            radarSpeakers[mRad].slaves = csvRemoveItem(radarSpeakers[mRad].slaves, sMac);
            if (radarSpeakers[mRad].slaves.length() == 0) { radarSpeakers[mRad].isMaster = false; radarSpeakers[mRad].masterMac = ""; }
          }
        } else {
          radarRefreshZoneNow(ip);
        }
      }
      addSystemLog("ZONE", type + " " + sIP + " in the zone of " + ip + " -> " + endpoint + " HTTP " + String(httpCode));
      serverApp.send(200, "text/xml", resp);
    } else {
      Serial.println("[MULTIROOM ZONE] Error: invalid syntax in val: " + val);
      serverApp.send(400, "text/plain", String("Invalid zone format"));
    }
  }
  else if (action == "play_radio") {
    String radioName = serverApp.hasArg("name") ? serverApp.arg("name") : "Radio";
    String origin = serverApp.hasArg("origin") ? serverApp.arg("origin") : "";
    bool ok = playRadioWapiSelect(ip, val, radioName, origin, serverApp.arg("img"));
    if (ok) {

      setSpeakerActivePreset(ip, 0);
      extern void queuePlaybackVerify(const String& ip, const String& label);
      queuePlaybackVerify(ip, "Search radio '" + radioName + "' on " + ip);
    }
    serverApp.send(ok ? 200 : 500, "text/plain", ok ? "OK" : "Error Radio");
  }
  else if (action == "set_clock_display") {
    String mode = serverApp.hasArg("mode") ? serverApp.arg("mode") : "ON";
    mode.toUpperCase();
    bool enableClock = (mode == "ON");

    http.begin(url + "clockDisplay");
    http.setTimeout(2500);
    int getCode = http.GET();
    String currentXml = (getCode == HTTP_CODE_OK) ? http.getString() : "";
    http.end();

    Serial.printf("[SPEAKER CLOCK] GET /clockDisplay on %s: HTTP %d | XML: %s\n", ip.c_str(), getCode, currentXml.c_str());

    String postXml = "";
    if (currentXml.indexOf("<clockConfig") != -1) {
      postXml = currentXml;
      if (enableClock) {
        postXml.replace("userEnable=\"false\"", "userEnable=\"true\"");
      } else {
        postXml.replace("userEnable=\"true\"", "userEnable=\"false\"");
      }
    } else {
      postXml = "<clockDisplay><clockConfig timezoneInfo=\"America/Mexico_City\" userEnable=\"" +
                String(enableClock ? "true" : "false") +
                "\" timeFormat=\"TIME_FORMAT_12HOUR_ID\" userOffsetMinute=\"0\" brightnessLevel=\"70\" userUtcTime=\"0\"/></clockDisplay>";
    }

    http.begin(url + "clockDisplay");
    http.setTimeout(2500);
    http.addHeader("Content-Type", "application/xml");
    int httpCode = http.POST(postXml);
    String resp = http.getString();
    http.end();

    if (httpCode != HTTP_CODE_OK) {
      String minXml = "<clockDisplay><clockConfig userEnable=\"" + String(enableClock ? "true" : "false") + "\"/></clockDisplay>";
      http.begin(url + "clockDisplay");
      http.setTimeout(2500);
      http.addHeader("Content-Type", "application/xml");
      httpCode = http.POST(minXml);
      resp = http.getString();
      http.end();
    }

    time_t now = time(nullptr);
    if (now > 1700000000 && enableClock) {
      struct tm timeinfo;
      if (localtime_r(&now, &timeinfo)) {
        char timeBuf[256];
        snprintf(timeBuf, sizeof(timeBuf),
          "<clockTime utcTime=\"%ld\" cueMusic=\"0\" timeFormat=\"TIME_FORMAT_12HOUR_ID\" brightness=\"70\" clockError=\"0\">"
          "<localTime year=\"%d\" month=\"%d\" dayOfMonth=\"%d\" dayOfWeek=\"%d\" hour=\"%d\" minute=\"%d\" second=\"%d\"/>"
          "</clockTime>",
          (long)now,
          timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday, timeinfo.tm_wday,
          timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);

        http.begin(url + "clockTime");
        http.setTimeout(2000);
        http.addHeader("Content-Type", "application/xml");
        int timePostCode = http.POST(timeBuf);
        http.end();
        Serial.printf("[SPEAKER CLOCK] Time sync sent to %s (HTTP %d)\n", ip.c_str(), timePostCode);
      }
    }

    http.begin(url + "clockTime");
    http.setTimeout(2000);
    int timeGetCode = http.GET();
    String timeXml = (timeGetCode == HTTP_CODE_OK) ? http.getString() : "";
    http.end();
    if (timeXml.length() > 0) {
      Serial.printf("[SPEAKER CLOCK] /clockTime on the speaker: %s\n", timeXml.c_str());
    }

    extern void setClockDisplayEnabled(bool enabled);
    setClockDisplayEnabled(enableClock);
    Serial.printf("[SPEAKER CLOCK] Display on %s set to %s (HTTP %d - %s)\n", ip.c_str(), mode.c_str(), httpCode, resp.c_str());
    serverApp.send(200, "text/plain", (httpCode == 200) ? "OK" : "ERROR");
    return;
  }
  else if (action == "get_clock_display") {
    http.begin(url + "clockDisplay");
    http.setTimeout(2500);
    int httpCode = http.GET();
    String resp = (httpCode > 0) ? http.getString() : "<clockDisplay><mode>UNKNOWN</mode></clockDisplay>";
    http.end();
    serverApp.send(200, "text/xml", resp);
    return;
  }
  else if (action == "play_chime" || action == "play_notification") {
    http.begin(url + "playNotification");
    http.setTimeout(1500);
    int httpCode = http.GET();
    http.end();
    serverApp.send(200, "text/plain", (httpCode == 200) ? "OK" : "ERROR");
    return;
  }
  else if (action == "dissolve_zone") {

    bool autoReq = serverApp.hasArg("auto") && serverApp.arg("auto") == "1";
    if (autoReq) {
      String npSrc = "";
      HTTPClient hChk;
      hChk.begin(url + "nowPlaying");
      hChk.setTimeout(2500);
      if (hChk.GET() == 200) {
        String npx = hChk.getString();
        int s0 = npx.indexOf("source=\"");
        if (s0 != -1) { int s1 = npx.indexOf("\"", s0 + 8); if (s1 != -1) npSrc = npx.substring(s0 + 8, s1); }
      }
      hChk.end();
      if (npSrc != "STANDBY") {
        addSystemLog("ZONE", "Dissolve zone of " + ip + " (automatic, from the WebApp) IGNORED: the master is still on " +
                     (npSrc.length() ? npSrc : String("? (no answer)")) + " -> slaves stay");
        serverApp.send(200, "text/plain", "KEPT");
        return;
      }
    }
    lastManualZoneChangeTime = millis();
    bool ok = dissolveZoneOnSpeaker(ip);
    addSystemLog("ZONE", String("Dissolve zone of ") + ip + (autoReq ? " (master in STANDBY)" : " (WebApp request)") +
                 (ok ? " -> slaves released" : " -> there was no zone"));
    serverApp.send(200, "text/plain", ok ? "DISSOLVED" : "NO_ZONE");
    return;
  }
  else if (action == "key") {
    if (val == "POWER") {
      lastManualZoneChangeTime = millis();
      powerOffZoneSlaves(ip);
      dissolveZoneOnSpeaker(ip);
    }
    if (val == "BLUETOOTH" || val == "AUX_INPUT") {
      handleSpeakerSwitchedToLocalSource(ip);
      http.begin(url + "select");
      http.setTimeout(1500);
      http.addHeader("Content-Type", "text/xml");
      http.POST("<ContentItem source=\"" + val + "\"></ContentItem>");
      http.end();
      serverApp.send(200, "text/plain", "OK");
      return;
    }
    http.begin(url + "key");
    http.setTimeout(1000);
    http.addHeader("Content-Type", "text/xml");
    http.POST("<key state=\"press\" sender=\"Gabbo\">" + val + "</key>");
    http.end();

    serverApp.send(200, "text/plain", "OK");

    delay(100);
    http.begin(url + "key");
    http.setTimeout(1000);
    http.addHeader("Content-Type", "text/xml");
    http.POST("<key state=\"release\" sender=\"Gabbo\">" + val + "</key>");
    http.end();
  }
  else if (action == "wake_spotify") {

    addSystemLog("WEBAPP", "wake_spotify (addUser HOUSE account) -> " + ip + " [" + cuentaLabelBocina(ip) + "] from " +
                 serverApp.client().remoteIP().toString());
    primeZeroConfSpotify(ip);
    serverApp.send(200, "text/plain", "OK");
  }
  else if (action == "play_spotify") {
    handleSpotifyTakeover(ip);
    recordSpotifyPlayIntent(ip, val, 0);
    primeSpeaker(ip, val);
    serverApp.send(200, "text/plain", "OK");
  }
  else if (action == "spotify_ctrl") {
    String spotCmd = val;
    bool spotDone = false;

    bool foreignAcc = isSpeakerForeignAccount(ip);
    addActivityLog("SPOTIFY", spotCmd + " -> " + ip + " [" + cuentaLabelBocina(ip) + "]" +
                 (foreignAcc ? " via local key" : " via Web API") + " from " + serverApp.client().remoteIP().toString());

    if (spot_access != "" && !foreignAcc) {
      WiFiClientSecure clientSpot;
      clientSpot.setInsecure();
      HTTPClient httpSpotCtrl;
      String spotUrl = "https://api.spotify.com/v1/me/player/" + spotCmd;
      if (spotCmd == "prev") spotUrl = "https://api.spotify.com/v1/me/player/previous";

      httpSpotCtrl.begin(clientSpot, spotUrl);
      httpSpotCtrl.addHeader("Authorization", "Bearer " + spot_access);
      httpSpotCtrl.addHeader("Content-Length", "0");
      int sCode = 0;
      if (spotCmd == "play" || spotCmd == "pause") {
        sCode = httpSpotCtrl.PUT("");
      } else {
        sCode = httpSpotCtrl.POST("");
      }
      httpSpotCtrl.end();
      Serial.printf("[SPOTIFY CTRL] %s -> HTTP %d\n", spotCmd.c_str(), sCode);
      if (sCode == 200 || sCode == 204) spotDone = true;
    }

    if (!spotDone) {
      String boseKey = (spotCmd == "play" || spotCmd == "pause") ? "PLAY_PAUSE" :
                       (spotCmd == "next") ? "NEXT_TRACK" : "PREV_TRACK";
      http.begin(url + "key");
      http.addHeader("Content-Type", "text/xml");
      http.POST("<key state=\"press\" sender=\"Gabbo\">" + boseKey + "</key>");
      http.end();
      delay(100);
      http.begin(url + "key");
      http.addHeader("Content-Type", "text/xml");
      http.POST("<key state=\"release\" sender=\"Gabbo\">" + boseKey + "</key>");
      http.end();
    }

    serverApp.send(200, "text/plain", "OK");
  }

  else if (action == "seek") {
    int seekSec = val.toInt();
    if (seekSec < 0) seekSec = 0;
    long seekMs = (long)seekSec * 1000L;
    bool seekSent = false;

    if (isSpeakerForeignAccount(ip)) {
      addActivityLog("SEEK", "to " + String(seekSec) + " s REJECTED on " + ip + " [" + cuentaLabelBocina(ip) +
                   "]: use the Spotify app of that account");
      serverApp.send(200, "text/plain", "FOREIGN");
      return;
    }
    addActivityLog("SEEK", "to " + String(seekSec) + " s -> " + ip + " [" + cuentaLabelBocina(ip) + "] from " +
                 serverApp.client().remoteIP().toString());

    asegurarSpotifyToken();

    if (spot_access != "") {
      String spotDev = serverApp.hasArg("spot_device") ? serverApp.arg("spot_device") : "";

      if (spotDev == "" && ip != "") {
        HTTPClient httpInfo;
        httpInfo.begin("http://" + ip + ":8090/info");
        httpInfo.setTimeout(1500);
        String boseName = "";
        if (httpInfo.GET() == 200) {
          String infoRes = httpInfo.getString();
          int n1 = infoRes.indexOf("<name>");
          if (n1 != -1) boseName = infoRes.substring(n1 + 6, infoRes.indexOf("</name>", n1));
        }
        httpInfo.end();

        if (boseName != "") {
          boseName.toLowerCase();
          WiFiClientSecure clientDev;
          clientDev.setInsecure();
          HTTPClient httpDevs;
          httpDevs.begin(clientDev, "https://api.spotify.com/v1/me/player/devices");
          httpDevs.addHeader("Authorization", "Bearer " + spot_access);
          httpDevs.setTimeout(2500);
          if (httpDevs.GET() == 200) {
            String devsJson = httpDevs.getString();
            int namePos = devsJson.indexOf("\"name\"");
            while (namePos != -1) {
              int valStart = devsJson.indexOf("\"", namePos + 7) + 1;
              int valEnd = devsJson.indexOf("\"", valStart);
              String cand = devsJson.substring(valStart, valEnd);
              cand.toLowerCase();
              if (cand.indexOf(boseName) != -1 || boseName.indexOf(cand) != -1) {
                String sub = devsJson.substring(0, namePos);
                int idPos = sub.lastIndexOf("\"id\"");
                if (idPos != -1) {
                  int idStart = sub.indexOf("\"", idPos + 4) + 1;
                  int idEnd = sub.indexOf("\"", idStart);
                  spotDev = sub.substring(idStart, idEnd);
                  break;
                }
              }
              namePos = devsJson.indexOf("\"name\"", valEnd + 1);
            }
          }
          httpDevs.end();
        }
      }

      auto executeSeek = [&](const String& targetDev) -> int {
        WiFiClientSecure clientSpot;
        clientSpot.setInsecure();
        HTTPClient httpSpotSeek;
        String spotUrl = "https://api.spotify.com/v1/me/player/seek?position_ms=" + String(seekMs);
        if (targetDev != "") spotUrl += "&device_id=" + targetDev;

        httpSpotSeek.begin(clientSpot, spotUrl);
        httpSpotSeek.addHeader("Authorization", "Bearer " + spot_access);
        httpSpotSeek.addHeader("Content-Length", "0");
        httpSpotSeek.setTimeout(3500);
        int sCode = httpSpotSeek.PUT("");
        httpSpotSeek.end();
        return sCode;
      };

      int sCode = executeSeek(spotDev);
      Serial.printf("[SPOTIFY SEEK] %d s (%ld ms) on device '%s' -> HTTP %d\n", seekSec, seekMs, spotDev.c_str(), sCode);

      if (sCode == 401 && spot_refresh != "") {
        Serial.println("[SPOTIFY SEEK] Token expirado (401). Refrescando token...");
        if (refrescarSpotifyToken()) {
          sCode = executeSeek(spotDev);
          Serial.printf("[SPOTIFY SEEK] Retry after refresh -> HTTP %d\n", sCode);
        }
      } else if (sCode == 404 && spotDev != "") {
        sCode = executeSeek("");
        Serial.printf("[SPOTIFY SEEK] Retry without device_id -> HTTP %d\n", sCode);
      }

      if (sCode == 200 || sCode == 204) seekSent = true;
    }

    serverApp.send(200, "text/plain", seekSent ? "OK" : "NOK");
  }
  else if (action == "sleep") {
    int minutos = val.toInt();

    if (ip.length() > 0 && isAlarmAutoOffArmed(ip)) {
      clearAlarmAutoOffMark(ip);
      addSystemLog("ALARM", "Manual sleep timer on " + ip + " replaces the alarm auto-off");
    }
    if (minutos > 0 && ip.length() > 0) {
      speakerSleepTargets[ip] = millis() + ((unsigned long)minutos * 60000UL);
      Serial.printf("[SLEEP] Set to %d minutes for %s\n", minutos, ip.c_str());
    } else if (ip.length() > 0) {
      speakerSleepTargets.erase(ip);
      Serial.printf("[SLEEP] Cancelled for %s\n", ip.c_str());
    }
    serverApp.send(200, "text/plain", "OK");
  }
  else if (action == "get_sleep") {
    long remainingSec = 0;
    bool active = false;
    if (ip.length() > 0 && speakerSleepTargets.find(ip) != speakerSleepTargets.end()) {
      long diff = (long)(speakerSleepTargets[ip] - millis());
      if (diff > 0) {
        remainingSec = diff / 1000;
        active = true;
      } else {
        speakerSleepTargets.erase(ip);
      }
    }
    serverApp.send(200, "application/json", "{\"active\":" + String(active ? "true" : "false") + ",\"remaining\":" + String(remainingSec) + ",\"ip\":\"" + ip + "\"}");
  }

  else if (action == "delete_preset") {
    int targetId = id.toInt();
    String targetMac = serverApp.hasArg("mac") ? serverApp.arg("mac") : getMacFromRadar(ip);
    extern int getPresetsMode();
    extern bool borrarVirtualPreset(int num);
    extern bool borrarPresetBocina(String mac, int num);
    bool ok = STPRO_BOSE_ONLY ? deletePresetBoseGroup(ip, targetId) :
              ((getPresetsMode() == 1 && targetMac != "") ? borrarPresetBocina(targetMac, targetId) : borrarVirtualPreset(targetId));
    addSystemLog("PRESET", "🗑️ Preset " + String(targetId) + (ok ? " DELETED" : " could not be deleted") +
                 (getPresetsMode() == 1 ? (" (speaker " + ip + ")") : " (universal)") + " from " + serverApp.client().remoteIP().toString());
    serverApp.send(200, "text/plain", ok ? "OK" : "ERROR");
  }
  else if (action == "save_preset") {

    auto spotifyPlaylistName = [&](const String& uri) -> String {
      if (!uri.startsWith("spotify:playlist:")) return "";
      String pid = uri.substring(17);
      int cut = pid.indexOf('#'); if (cut != -1) pid = pid.substring(0, cut);
      asegurarSpotifyToken();
      for (int attempt = 0; attempt < 2 && spot_access != ""; attempt++) {
        WiFiClientSecure cs; cs.setInsecure();
        HTTPClient hp; hp.setTimeout(4000);
        hp.begin(cs, "https://api.spotify.com/v1/playlists/" + pid + "?fields=name");
        hp.addHeader("Authorization", "Bearer " + spot_access);
        int c = hp.GET();
        String js = (c == 200) ? hp.getString() : "";
        hp.end();
        if (c == 401 && spot_refresh != "" && attempt == 0) { refrescarSpotifyToken(); continue; }
        String key = "\"name\"";
        if (c != 200) {

          WiFiClientSecure co; co.setInsecure();
          HTTPClient ho; ho.setTimeout(4000);
          ho.begin(co, "https://open.spotify.com/oembed?url=spotify:playlist:" + pid);
          int c2 = ho.GET();
          js = (c2 == 200) ? ho.getString() : "";
          ho.end();
          if (c2 != 200) { addSystemLog("PRESET", "Playlist name not available (Web API " + String(c) + ", oEmbed " + String(c2) + "): using the speaker's name"); return ""; }
          key = "\"title\"";
        }
        int p = js.indexOf(key);
        if (p == -1) return "";
        p = js.indexOf('"', js.indexOf(':', p) + 1);
        if (p == -1) return "";
        String out = "";
        for (int i = p + 1; i < (int)js.length(); i++) {
          char ch = js[i];
          if (ch == '\\' && i + 1 < (int)js.length()) { out += js[++i]; continue; }
          if (ch == '"') break;
          out += ch;
        }
        out.trim();
        if (out.startsWith("Daily Mix ")) out = "Mix diario " + out.substring(10);
        return out;
      }
      return "";
    };
    int targetId = id.toInt();
    int presetVol = serverApp.hasArg("vol") ? serverApp.arg("vol").toInt() : 0;

    if (serverApp.hasArg("type") && serverApp.hasArg("uri")) {
      String pType = serverApp.arg("type");
      String pUri  = serverApp.arg("uri");
      String pName = serverApp.hasArg("name") ? serverApp.arg("name") : ("Preset " + id);

      extern int getPresetsMode();
      extern void guardarPresetBocina(String mac, int num, String val, String src, int vol);
      String targetMac = serverApp.hasArg("mac") ? serverApp.arg("mac") : getMacFromRadar(ip);

      if (STPRO_BOSE_ONLY) {
        String img = (pType != "SPOTIFY" && serverApp.hasArg("img")) ? serverApp.arg("img") : "";
        storePresetBoseGroup(ip, targetId, pUri, pName, pType, presetVol, img, true, true, false);
        if (targetId > 6 && ip.length() >= 7) { HTTPClient hb; hb.begin("http://" + ip + ":8090/playNotification"); hb.setTimeout(1500); hb.GET(); hb.end(); }
        serverApp.send(200, "text/plain", "OK");
        return;
      }

      if (targetId >= 1 && targetId <= 66) {
        String cleanM = targetMac; cleanM.replace(":", ""); cleanM.toUpperCase();
        if (pType != "SPOTIFY") setPresetImageUrl(cleanM, targetId, serverApp.hasArg("img") ? serverApp.arg("img") : "");
      }

      if (getPresetsMode() == 1 && targetMac != "") {
        guardarPresetBocina(targetMac, targetId, pUri + "|" + pName, pType, presetVol);
        if (targetId >= 1 && targetId <= 6) {
          String triggerUrl = "http://" + myIp + "/preset/" + id + ".mp3";
          pushDirectPreset(ip, targetId, pName, triggerUrl);
        }
      } else {
        guardarVirtualPreset(targetId, pUri + "|" + pName, pType, presetVol);
        if (targetId >= 1 && targetId <= 6) {
          String triggerUrl = "http://" + myIp + "/preset/" + id + ".mp3";
          for (int k = 0; k < radarSpeakerCount; k++) {
            if (radarSpeakers[k].ip.length() >= 7) {
              pushDirectPreset(radarSpeakers[k].ip, targetId, pName, triggerUrl, (radarSpeakers[k].ip == ip));
            }
          }
        }
      }

      serverApp.send(200, "text/plain", "OK");
      return;
    }

    http.begin(url + "nowPlaying");
    int code = http.GET();
    if (code == 200) {
      String np = http.getString();
      int srcStart = np.indexOf("source=\"");
      if (srcStart != -1) {
        srcStart += 8;
        String source = np.substring(srcStart, np.indexOf("\"", srcStart));
        int locStart = np.indexOf("location=\"") + 10;
        String location = np.substring(locStart, np.indexOf("\"", locStart));

        int nameStart = np.indexOf("<itemName>");
        String itemName = "Preset " + id;
        if (nameStart != -1) {
            nameStart += 10;
            itemName = np.substring(nameStart, np.indexOf("</itemName>", nameStart));
        }

        if (source == "SPOTIFY" && location.indexOf("/playback/") != -1) {
            String b64 = location.substring(location.lastIndexOf('/') + 1);
            while (b64.length() % 4 != 0) b64 += "=";
            unsigned char out[257];
            size_t olen = 0;
            int b64rc = mbedtls_base64_decode(out, sizeof(out) - 1, &olen, (const unsigned char*)b64.c_str(), b64.length());

            if (b64rc != 0) olen = 0;
            if (olen > 0) {
                if (olen >= sizeof(out)) olen = sizeof(out) - 1;
                out[olen] = '\0';
                location = String((char*)out);
            }
        }

        if (source == "SPOTIFY") {
          String realName = spotifyPlaylistName(location);
          if (realName.length() && realName != itemName) {
            addSystemLog("PRESET", "Preset " + id + ": the speaker said '" + itemName + "', Spotify says '" + realName + "' -> using Spotify's");
            itemName = realName;
          }
        }
        if (source != "" && location != "") {
          extern int getPresetsMode();
          extern void guardarPresetBocina(String mac, int num, String val, String src, int vol);
          String targetMac = serverApp.hasArg("mac") ? serverApp.arg("mac") : getMacFromRadar(ip);

          if (STPRO_BOSE_ONLY) {

            String sImg = "";
            String real = stproStreamFromLocation(location, ip, &sImg);
            if (real.length()) { location = real; source = "RADIO"; }
            if (location.indexOf("/preset/") != -1 || !(location.startsWith("spotify:") || location.startsWith("http"))) {
              serverApp.send(400, "text/plain", String("Content cannot be saved"));
              http.end();
              return;
            }
            storePresetBoseGroup(ip, targetId, location, itemName, source, presetVol, sImg, real.length() > 0, true, false);
            if (targetId > 6) { HTTPClient hb; hb.begin("http://" + ip + ":8090/playNotification"); hb.setTimeout(1500); hb.GET(); hb.end(); }
          } else if (getPresetsMode() == 1 && targetMac != "") {
            guardarPresetBocina(targetMac, targetId, location + "|" + itemName, source, presetVol);
            if (targetId >= 1 && targetId <= 6) {
              String triggerUrl = "http://" + myIp + "/preset/" + id + ".mp3";
              pushDirectPreset(ip, targetId, itemName, triggerUrl);
            } else {
              HTTPClient httpBeep;
              httpBeep.begin("http://" + ip + ":8090/playNotification");
              httpBeep.setTimeout(1500);
              httpBeep.GET();
              httpBeep.end();
            }
          } else {
            guardarVirtualPreset(targetId, location + "|" + itemName, source, presetVol);
            if (targetId >= 1 && targetId <= 6) {
              String triggerUrl = "http://" + myIp + "/preset/" + id + ".mp3";
              for (int k = 0; k < radarSpeakerCount; k++) {
                if (radarSpeakers[k].ip.length() >= 7) {
                  pushDirectPreset(radarSpeakers[k].ip, targetId, itemName, triggerUrl, (radarSpeakers[k].ip == ip));
                }
              }
            } else {
              HTTPClient httpBeep;
              httpBeep.begin("http://" + ip + ":8090/playNotification");
              httpBeep.setTimeout(1500);
              httpBeep.GET();
              httpBeep.end();
            }
          }

          serverApp.send(200, "text/plain", "OK");
        } else {
          serverApp.send(400, "text/plain", String("Nothing is playing"));
        }
      } else {
        serverApp.send(400, "text/plain", String("Could not parse the speaker XML"));
      }
    }
    http.end();
  }
  else if (action == "play_preset") {
    int pId = id.toInt();
    String targetMac = serverApp.hasArg("mac") ? serverApp.arg("mac") : getMacFromRadar(ip);
    notePresetSelectionForZone(ip);
    extern int getPresetsMode();
    extern String getPresetBocina(String mac, int num);
    String saved = (getPresetsMode() == 1 && targetMac != "") ? getPresetBocina(targetMac, pId) : getVirtualPreset(pId);
    String pName = "Preset " + id;
    String pSource = "EMPTY";
    if (saved.length() > 0 && saved != "|") {
      int s1 = saved.indexOf('|');
      if (s1 != -1) {
        pSource = saved.substring(0, s1);
        String rest = saved.substring(s1 + 1);
        int s2 = rest.indexOf('|');
        if (s2 != -1) {
          String rem = rest.substring(s2 + 1);
          int s3 = rem.indexOf('|');
          pName = (s3 != -1) ? rem.substring(0, s3) : rem;
        }
      }
      extern void registrarPresetLog(String ip, int rawP, int finalP, String tapType, String source, String title, String status);
      registrarPresetLog(ip, pId, pId, "WebApp", pSource, pName, "TRIGGERED");

      extern void noteCommandOrigin(const String& speakerIp, const String& origin);
      noteCommandOrigin(ip, "WebApp (selectPreset)");
      triggerPresetPlayback(pId, ip, targetMac);
      serverApp.send(200, "text/plain", "OK|" + pName);
    } else {
      serverApp.send(200, "text/plain", "EMPTY");
    }
  }

  else if (action == "audit_presets") {
    String auditJson = auditSpeakerPresets(ip, myIp);
    serverApp.send(200, "application/json", auditJson);
  }
  else if (action == "simulate_preset") {
    int pId = id.toInt();
    triggerPresetPlayback(pId, ip);
    serverApp.send(200, "text/plain", "OK|Simulated press for Preset " + id);
  }

  else if (action == "inject_cloud") {

    addSystemLog("CLOUD", "Connecting speaker " + ip + " to the STPro (Marge http://" + stproMargeHost(myIp) + "/marge; reboot)...");
    bool res = injectNvramCloudConfig(ip, myIp, bose_account_id, true);
    if (res) { noteCloudServerIpInUse(myIp); ipSetFactoryHeld(ip, false); }
    serverApp.send(res ? 200 : 500, "text/plain", res ? "OK" : "ERROR");
  }
  else if (action == "cloud_status") {

    int st = cloudRedirectState(ip, myIp);

    if (st == 2) noteCloudServerIpInUse(myIp);

    String acct = "-", spt = "0", mg = "i";
    if (st != -1) {
      extern String bose_account_id;
      HTTPClient h1; h1.setConnectTimeout(1200); h1.setTimeout(2000);
      h1.begin(url + "info");
      if (h1.GET() == 200) {
        String s = h1.getString();
        int a = s.indexOf("<margeAccountUUID>");
        if (a != -1) { a += 18; String id = s.substring(a, s.indexOf("<", a)); id.trim();
          acct = (id == bose_account_id) ? "s" : (id.length() ? "o" : "-"); }
        int m = s.indexOf("<margeURL>");
        if (m != -1) { m += 10; int e = s.indexOf("</margeURL>", m);
          if (e != -1) mg = String(stproMargeKind(s.substring(m, e), myIp)); }
      }
      h1.end();
      HTTPClient h2; h2.setConnectTimeout(1200); h2.setTimeout(2500);
      h2.begin(url + "sources");
      if (h2.GET() == 200) {
        String s = h2.getString();
        int p = 0;
        while ((p = s.indexOf("<sourceItem source=\"SPOTIFY\"", p)) != -1) {
          int e = s.indexOf(">", p);
          String tag = s.substring(p, e);
          if (tag.indexOf("status=\"READY\"") != -1 && tag.indexOf("SpotifyConnectUserName") == -1 &&
              tag.indexOf("SpotifyAlexaUserName") == -1) { spt = "1"; break; }
          p = e;
        }
      }
      h2.end();
    }
    serverApp.send(200, "text/plain", String(st) + "|" + acct + "|" + spt + "|" + mg + "|" + (ipFactoryHeld(ip) ? "1" : "0"));
  }
  else if (action == "gabbo_rescue") {

    String name = serverApp.hasArg("name") ? serverApp.arg("name") : "Bose Speaker";
    bool res = gabboClient.rescueSpeaker(ip, mac, name, bose_account_id);
    if (res) {
      gabboListener.registerSpeaker(ip);
      bool existe = false;
      for (const String& sIp : bocinas_conocidas) {
        if (sIp == ip) { existe = true; break; }
      }
      if (!existe) bocinas_conocidas.push_back(ip);
    }
    serverApp.send(res ? 200 : 500, "text/plain", res ? "OK" : "ERROR");
  }
  else if (action == "revert_nvram") {

    addSystemLog("CLOUD", "↩️ User set '" + ip + "' back to FACTORY (factory cloud; reboot). The STPro will not re-point it; without the STPro its Spotify/radio presets and alarm will not work");
    bool res = revertNvramCloudConfig(ip);
    if (res) ipSetFactoryHeld(ip, true);
    serverApp.send(res ? 200 : 500, "text/plain", res ? "OK" : "ERROR");
  }
  else if (action == "mini_bose_prepare") {

    extern void queueMiniBosePrepare(const String& ip);
    if (ip.length() >= 7) { queueMiniBosePrepare(ip); serverApp.send(200, "text/plain", "OK"); }
    else serverApp.send(400, "text/plain", "ERROR: IP");
  }
  else if (action == "reboot_speaker") {
    bool res = rebootBoseSpeaker(ip);
    serverApp.send(res ? 200 : 500, "text/plain", res ? "OK" : "ERROR");
  }
  else if (action == "set_name") {
    String newName = serverApp.hasArg("name") ? serverApp.arg("name") : "";
    if (newName.length() > 0) {
      extern String escapeXmlString(const String& s);
      http.begin(url + "name");
      http.addHeader("Content-Type", "application/xml");
      int code = http.POST("<name>" + escapeXmlString(newName) + "</name>");
      http.end();
      serverApp.send((code >= 200 && code < 300) ? 200 : 500, "text/plain", (code >= 200 && code < 300) ? "OK" : "ERROR");
    } else {
      serverApp.send(400, "text/plain", String("Missing name"));
    }
  }
  else if (action == "factory_reset_esp") {
    if (serverApp.method() != HTTP_POST) {
      serverApp.send(405, "text/plain", String("POST method required"));
      return;
    }
    extern void borrarMemoria();
    borrarMemoria();
    serverApp.send(200, "text/plain", "OK");
    delay(1000);
    ESP.restart();
    return;
  }
  else {
    serverApp.send(400, "text/plain", String("Unknown action"));
  }
}

bool isAnySpeakerPlaying() {
  for (int i = 0; i < radarSpeakerCount; i++) {
    if ((radarSpeakers[i].state == "PLAY_STATE" || radarSpeakers[i].state == "BUFFERING_STATE") &&
        radarSpeakers[i].source != "STANDBY" && radarSpeakers[i].source != "INVALID_SOURCE") {
      return true;
    }
  }
  return false;
}

void supervisorMantenimientoSemanal() {
  extern bool isWeeklyRebootEnabled();
  if (!isWeeklyRebootEnabled()) return;

  static unsigned long proximaVerificacion = 0;
  static bool reinicioPendiente = false;
  static unsigned long ultimoAvisoPospuesto = 0;
  unsigned long ahora = millis();

  if (proximaVerificacion != 0 && (long)(ahora - proximaVerificacion) < 0) return;
  proximaVerificacion = ahora + 60000UL;

  if (!reinicioPendiente) {

    time_t nowTime;
    time(&nowTime);
    struct tm timeinfo;
    if (localtime_r(&nowTime, &timeinfo)) {
      if (timeinfo.tm_year > (2020 - 1900)) {
        if (timeinfo.tm_wday == 0 && timeinfo.tm_hour == 4 && timeinfo.tm_min == 0) {
          reinicioPendiente = true;
        }
      }
    }

    if (ahora >= 604800000UL) {
      reinicioPendiente = true;
    }
  }

  if (!reinicioPendiente) return;

  if (isAnySpeakerPlaying()) {

    if (ultimoAvisoPospuesto == 0 || ahora - ultimoAvisoPospuesto >= 3600000UL) {
      ultimoAvisoPospuesto = ahora;
      Serial.println("[MAINTENANCE] Weekly reboot postponed: speakers are playing. It will run when they stop.");
    }
    return;
  }

  extern volatile unsigned long lastWebActivityTime;
  if (ahora - lastWebActivityTime < 60000UL) return;
  struct tm tAl;
  if (getLocalTime(&tAl, 5)) {
    extern std::map<String, SpeakerAlarm> speakerAlarms;
    int curMin = tAl.tm_hour * 60 + tAl.tm_min;
    for (auto const& pair : speakerAlarms) {
      if (!pair.second.enabled || pair.second.timeStr.length() < 5) continue;
      int alMin = pair.second.timeStr.substring(0, 2).toInt() * 60 + pair.second.timeStr.substring(3, 5).toInt();
      int diff = alMin - curMin;
      if (diff < -720) diff += 1440;
      if (diff > 720) diff -= 1440;
      if (diff >= -3 && diff <= 10) return;
    }
  }

  Serial.println("\n=======================================================");
  Serial.println("  [MAINTENANCE] RUNNING THE WEEKLY PREVENTIVE REBOOT");
  Serial.println("  Flushing buffers and rebooting the ESP32...");
  Serial.println("=======================================================\n");
  delay(1000);
  ESP.restart();
}

#include "bose_native_presets.h"
#include "esdk_introspect.h"
#include "resume_state.h"

#endif
