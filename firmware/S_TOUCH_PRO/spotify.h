#ifndef SPOTIFY_H
#define SPOTIFY_H

#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <mbedtls/base64.h>

extern String spot_client;
extern String spot_secret;
extern String spot_refresh;
extern String spot_access;
extern String spot_user;
extern void guardarTokensSpotify(String n_refresh, String n_access, String n_user);
extern volatile bool forceHighLoadIndicator;

String getSpotifyAuthHeader() {
  String authString = spot_client + ":" + spot_secret;
  unsigned char output[256];
  size_t olen = 0;
  mbedtls_base64_encode(output, 256, &olen, (const unsigned char*)authString.c_str(), authString.length());
  return "Basic " + String((char*)output);
}

extern unsigned long spotifyTokenExpiresAt;
time_t lastSpotifyTokenRefreshEpoch = 0;

String urlEncode(String str) {
  String encodedString = "";
  for (int i = 0; i < str.length(); i++) {
    char c = str.charAt(i);
    if (isalnum((unsigned char)c) || c == '-' || c == '_' || c == '.' || c == '~') {
      encodedString += c;
    } else {
      char hex[5];
      sprintf(hex, "%%%02X", (uint8_t)c);
      encodedString += hex;
    }
  }
  return encodedString;
}

// --- PKCE helpers (RFC 7636) -----------------------------------------------------------------
#include <mbedtls/sha256.h>

static String base64UrlNoPad(const unsigned char* data, size_t len) {
  unsigned char out[96];
  size_t olen = 0;
  mbedtls_base64_encode(out, sizeof(out), &olen, data, len);
  String s = String((const char*)out).substring(0, olen);
  s.replace("+", "-"); s.replace("/", "_"); s.replace("=", "");
  return s;
}

// 64 random characters from the unreserved set (hardware RNG).
String spotifyPkceNewVerifier() {
  static const char cs[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._~";
  String v;
  v.reserve(64);
  for (int i = 0; i < 64; i++) v += cs[esp_random() % (sizeof(cs) - 1)];
  return v;
}

// code_challenge = BASE64URL(SHA256(verifier))
String spotifyPkceChallenge(const String& verifier) {
  unsigned char hash[32];
  mbedtls_sha256((const unsigned char*)verifier.c_str(), verifier.length(), hash, 0);
  return base64UrlNoPad(hash, 32);
}

bool refrescarSpotifyToken();

bool asegurarSpotifyToken() {
  if (spot_refresh == "") return false;
  if (spot_access == "" || (long)(millis() - spotifyTokenExpiresAt) >= 0) {
    return refrescarSpotifyToken();
  }
  return true;
}

bool refrescarSpotifyToken() {
  if (spot_refresh == "") return false;

  forceHighLoadIndicator = true;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(4500);

  int httpCode = 0;
  String response = "";

  // Everything goes straight to Spotify from the ESP32; no third-party server is involved.
  //  - Client ID + Client Secret: classic refresh with HTTP Basic auth.
  //  - Client ID only (PKCE): refresh with client_id; Spotify rotates the refresh token.
  http.begin(client, "https://accounts.spotify.com/api/token");
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  String payload = "grant_type=refresh_token&refresh_token=" + urlEncode(spot_refresh);
  if (spot_secret != "") {
    http.addHeader("Authorization", getSpotifyAuthHeader());
  } else {
    payload += "&client_id=" + urlEncode(spot_client);
  }
  httpCode = http.POST(payload);
  if (httpCode == HTTP_CODE_OK) {
    response = http.getString();
  }

  if (httpCode == HTTP_CODE_OK && response.length() > 0) {
    int access_start = response.indexOf("\"access_token\":\"") + 16;
    int access_end = response.indexOf("\"", access_start);

    if (access_start > 15 && access_end != -1) {
      String nuevo_access = response.substring(access_start, access_end);

      int refresh_start = response.indexOf("\"refresh_token\":\"");
      if (refresh_start != -1) {
        refresh_start += 17;
        int refresh_end = response.indexOf("\"", refresh_start);
        if (refresh_end != -1) {
          spot_refresh = response.substring(refresh_start, refresh_end);
          Serial.println("[SPOTIFY] New refresh token saved.");
        }
      }

      guardarTokensSpotify(spot_refresh, nuevo_access, spot_user);
      spotifyTokenExpiresAt = millis() + (3300UL * 1000UL);
      Serial.println("[SPOTIFY] Access token refreshed (valid for 55 min).");

      lastSpotifyTokenRefreshEpoch = time(nullptr);
      http.end();
      forceHighLoadIndicator = false;
      return true;
    }
  }

  spotifyTokenExpiresAt = 0;
  spot_access = "";
  http.end();
  forceHighLoadIndicator = false;

  extern bool spotify_reauth_needed;
  if (httpCode == 400 || httpCode == 401) {
    spotify_reauth_needed = true;
    Serial.println("[SPOTIFY] Refresh token rejected: link the Spotify account again.");
  }
  Serial.printf("[SPOTIFY] Token refresh failed (HTTP %d)\n", httpCode);
  extern void addSystemLog(const String& tag, const String& msg);
  addSystemLog("SPOTIFY", "Token refresh failed (HTTP " + String(httpCode) + ")");
  extern void raiseHealthAlert(uint8_t level, const String& msg);
  if (httpCode == 400 || httpCode == 401) raiseHealthAlert(2, "Spotify rejected the link (HTTP " + String(httpCode) + "): link the account again");
  else raiseHealthAlert(1, "Network error refreshing the Spotify token (HTTP " + String(httpCode) + ")");
  return false;
}

extern String spot_uid;
extern void guardarSpotifyUid(const String& uid);

bool obtenerSpotifyUid() {
  if (spot_access == "") return false;
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.setTimeout(4000);
  http.begin(client, "https://api.spotify.com/v1/me");
  http.addHeader("Authorization", "Bearer " + spot_access);
  int code = http.GET();
  String uid = "";
  if (code == 200) {
    String res = http.getString();

    int k = res.indexOf("\"id\"");
    if (k != -1) {
      int colon = res.indexOf(':', k);
      int q1 = (colon != -1) ? res.indexOf('"', colon) : -1;
      int q2 = (q1 != -1) ? res.indexOf('"', q1 + 1) : -1;
      if (q2 > q1 + 1) uid = res.substring(q1 + 1, q2);
    }
  }
  http.end();
  extern void addSystemLog(const String& tag, const String& msg);
  if (uid.length() > 0) {
    guardarSpotifyUid(uid);
    addSystemLog("SPOTIFY", "Account ID read: " + uid + " (display name: '" + spot_user + "')");
    return true;
  }
  Serial.printf("[SPOTIFY] Could not read /v1/me (HTTP %d). Will retry.\n", code);
  return false;
}

void loopSpotifyUid() {
  static unsigned long lastTryMs = 0;
  static bool firstTry = true;
  if (spot_uid.length() > 0 || spot_refresh == "") return;
  if (WiFi.status() != WL_CONNECTED) return;
  if (!firstTry && (millis() - lastTryMs < 300000UL)) return;
  if (millis() < 20000UL) return;
  firstTry = false;
  lastTryMs = millis();
  if (asegurarSpotifyToken()) obtenerSpotifyUid();
}

void loopSpotifyTokenWarm() {
  static unsigned long lastTryMs = 0;
  static unsigned long waitMs = 60000UL;
  if (spot_refresh == "" || WiFi.status() != WL_CONNECTED) return;
  unsigned long now = millis();
  if (now < 30000UL) return;
  long remain = (long)(spotifyTokenExpiresAt - now);
  if (spot_access.length() && remain > 20L * 60000L) return;
  if (lastTryMs != 0 && now - lastTryMs < waitMs) return;
  extern volatile unsigned long lastUserCommandTime;
  if (now - lastUserCommandTime < 5000UL) return;
  lastTryMs = now;
  bool ok = refrescarSpotifyToken();
  waitMs = ok ? 60000UL : 300000UL;
}

int compararCuentaBocina(const String& speakerActiveUser) {
  if (speakerActiveUser == "") return -1;
  if (spot_uid.length() > 0) return speakerActiveUser.equalsIgnoreCase(spot_uid) ? 1 : 0;

  if (spot_user.length() > 0 && speakerActiveUser.equalsIgnoreCase(spot_user)) return 1;
  return -1;
}

void sendSpeakerKeyPressRelease(const String& ip, const String& keyName, int& codePress, int& codeRelease, unsigned long gapMs = 80) {
  extern void blockLongPressDetection(const String& ip, unsigned long ms);
  blockLongPressDetection(ip, 5000UL);
  HTTPClient hp;
  hp.begin("http://" + ip + ":8090/key");
  hp.setTimeout(1000);
  hp.addHeader("Content-Type", "text/xml");
  codePress = hp.POST("<key state=\"press\" sender=\"Gabbo\">" + keyName + "</key>");
  hp.end();
  delay(gapMs);
  HTTPClient hr;
  hr.begin("http://" + ip + ":8090/key");
  hr.setTimeout(1000);
  hr.addHeader("Content-Type", "text/xml");
  codeRelease = hr.POST("<key state=\"release\" sender=\"Gabbo\">" + keyName + "</key>");
  hr.end();
}

bool getSpeakerZeroConfInfo(const String& ip, String& outDevId, String& outRemoteName, String& outActiveUser) {
  outDevId = "";
  outRemoteName = "";
  outActiveUser = "";

  WiFiClient client;
  if (!client.connect(ip.c_str(), 8200, 1500)) {
    return false;
  }

  String req = "GET /zc?action=getInfo HTTP/1.1\r\n"
               "Host: " + ip + ":8200\r\n"
               "Connection: close\r\n\r\n";
  client.write((const uint8_t*)req.c_str(), req.length());

  unsigned long start = millis();
  String resp = "";
  while (client.connected() && millis() - start < 1200) {
    while (client.available()) {
      char c = client.read();
      if (resp.length() < 1024) resp += c;
    }
    // The speaker keeps the connection open: stop waiting once the whole JSON is here.
    if (resp.endsWith("}") && resp.indexOf("\"activeUser\":\"") != -1) break;
    delay(2);
  }
  client.stop();

  int dPos = resp.indexOf("\"deviceID\":\"");
  if (dPos != -1) {
    int s = dPos + 12;
    int e = resp.indexOf("\"", s);
    if (e != -1) outDevId = resp.substring(s, e);
  }
  int nPos = resp.indexOf("\"remoteName\":\"");
  if (nPos != -1) {
    int s = nPos + 14;
    int e = resp.indexOf("\"", s);
    if (e != -1) outRemoteName = resp.substring(s, e);
  }
  bool userRead = false;
  int uPos = resp.indexOf("\"activeUser\":\"");
  if (uPos != -1) {
    int s = uPos + 14;
    int e = resp.indexOf("\"", s);
    if (e != -1) { outActiveUser = resp.substring(s, e); userRead = true; }
  }
  // A partial reply (deviceID but no activeUser) is "no answer", not "speaker without a user".
  return (outDevId.length() > 0 && userRead);
}

bool resetZeroConfUsers(const String& target_ip) {
  WiFiClient client;
  if (!client.connect(target_ip.c_str(), 8200, 1500)) {
    return false;
  }
  String payload = "action=resetUsers";
  String req = "POST /zc HTTP/1.1\r\n"
               "Host: " + target_ip + ":8200\r\n"
               "User-Agent: S_TOUCH_PRO\r\n"
               "Connection: close\r\n"
               "Content-Type: application/x-www-form-urlencoded\r\n"
               "Content-Length: " + String(payload.length()) + "\r\n\r\n" +
               payload;
  client.write((const uint8_t*)req.c_str(), req.length());
  unsigned long start = millis();
  String resp = "";
  while (client.connected() && millis() - start < 900) {
    while (client.available()) {
      char c = client.read();
      if (resp.length() < 256) resp += c;
    }
  }
  client.stop();
  bool ok = (resp.indexOf("200 OK") != -1 || resp.indexOf("\"status\":101") != -1);
  Serial.printf("[ZEROCONF 8200] Soft-kick resetUsers on '%s' -> %s\n", target_ip.c_str(), ok ? "stale session cleared" : "no answer");
  return ok;
}

bool primeZeroConfSpotify(const String& target_ip, bool forceReset = false) {
  if (spot_refresh != "") {
    asegurarSpotifyToken();
  }
  if (spot_access == "" || spot_user == "") {
    Serial.println("[ZEROCONF 8200] No Spotify credentials on the ESP32.");
    return false;
  }

  (void)forceReset;

  WiFiClient client;
  if (!client.connect(target_ip.c_str(), 8200, 2000)) {
    Serial.printf("[ZEROCONF 8200] Could not connect to %s:8200\n", target_ip.c_str());
    return false;
  }

  String zcUserName = (spot_uid.length() > 0) ? spot_uid : spot_user;
  String payload = "action=addUser&userName=" + urlEncode(zcUserName) +
                   "&blob=" + spot_access +
                   "&clientKey=&tokenType=accesstoken&clientID=79ebcb219e8e4e9a892e796607931810";

  String req = "POST /zc HTTP/1.1\r\n"
               "Host: " + target_ip + ":8200\r\n"
               "User-Agent: S_TOUCH_PRO\r\n"
               "Connection: close\r\n"
               "Content-Type: application/x-www-form-urlencoded\r\n"
               "Content-Length: " + String(payload.length()) + "\r\n\r\n" +
               payload;

  client.write((const uint8_t*)req.c_str(), req.length());

  unsigned long start = millis();
  String resp = "";
  while (client.connected() && millis() - start < 1500) {
    while (client.available()) {
      char c = client.read();
      if (resp.length() < 256) resp += c;
    }
  }
  client.stop();

  bool ok = (resp.indexOf("200 OK") != -1 || resp.indexOf("\"status\":101") != -1);
  Serial.printf("[ZEROCONF 8200] Session handover to '%s' -> %s\n", target_ip.c_str(), ok ? "200 OK" : "error");
  return ok;
}

struct PendingZeroConfPrime {
  String ip;
  unsigned long triggerTime;
  int retriesLeft;
};
#define MAX_PENDING_PRIMES 4
static PendingZeroConfPrime pendingPrimes[MAX_PENDING_PRIMES];
static int pendingPrimesCount = 0;

void queueZeroConfPrime(const String& ip) {
  if (ip == "" || ip == "UNKNOWN" || ip == "127.0.0.1" || ip == "0.0.0.0") return;
  for (int i = 0; i < pendingPrimesCount; i++) {
    if (pendingPrimes[i].ip == ip) {
      pendingPrimes[i].triggerTime = millis() + 4000;
      pendingPrimes[i].retriesLeft = 2;
      return;
    }
  }
  if (pendingPrimesCount < MAX_PENDING_PRIMES) {
    pendingPrimes[pendingPrimesCount].ip = ip;
    pendingPrimes[pendingPrimesCount].triggerTime = millis() + 4000;
    pendingPrimes[pendingPrimesCount].retriesLeft = 2;
    pendingPrimesCount++;
    Serial.printf("[ZC8200] Priming scheduled: %s (4 s)\n", ip.c_str());
  }
}

// Background priming must never touch a speaker that is on: an addUser with the same account closes the current Spotify
// session and stops the music. Returns 1 = standby, 0 = on, -1 = no answer.
static int zcPrimeIsStandby(const String& ip) {
  HTTPClient h;
  h.begin("http://" + ip + ":8090/now_playing");
  h.setConnectTimeout(1000);
  h.setTimeout(1200);
  int r = -1;
  if (h.GET() == 200) {
    String x = h.getString();
    if (x.indexOf("<nowPlaying") != -1) r = (x.indexOf("source=\"STANDBY\"") != -1) ? 1 : 0;
  }
  h.end();
  return r;
}

void loopZeroConfPrime() {
  if (pendingPrimesCount == 0) return;
  unsigned long now = millis();
  for (int i = 0; i < pendingPrimesCount; i++) {
    if ((long)(now - pendingPrimes[i].triggerTime) >= 0) {
      String ip = pendingPrimes[i].ip;
      Serial.printf("[ZC8200] Priming %s...\n", ip.c_str());
      extern void addSystemLog(const String& tag, const String& msg);
      int sb = zcPrimeIsStandby(ip);
      bool ok = false;
      if (sb == 0) {
        addSystemLog("ZC8200", "Background Spotify session for " + ip + " skipped: the speaker is on");
        ok = true; // drop it from the queue; the radar asks again in 10 min if it is still needed
      } else if (sb == 1) {
        ok = primeZeroConfSpotify(ip);
        addSystemLog("ZC8200", "Background Spotify session for " + ip + (ok ? ": OK" : ": no answer"));
      }
      if (ok || pendingPrimes[i].retriesLeft <= 0) {
        for (int j = i; j < pendingPrimesCount - 1; j++) {
          pendingPrimes[j] = pendingPrimes[j + 1];
        }
        pendingPrimesCount--;
        i--;
      } else {
        pendingPrimes[i].retriesLeft--;
        pendingPrimes[i].triggerTime = now + 6000;
        Serial.printf("[ZC8200] Retry %s (%d left)\n", ip.c_str(), pendingPrimes[i].retriesLeft);
      }
    }
  }
}

void primeSpeaker(String target_ip, String uri, int initialVolume = 0, bool isPhysicalTrigger = false) {
  extern void delayWithSilenceFeed(unsigned long durationMs);
  extern void feedActivePresetSilence();

  extern void blockLongPressDetection(const String& ip, unsigned long ms);
  blockLongPressDetection(target_ip, 15000UL);

  if (spot_access == "" && spot_refresh == "") {
    Serial.println("[PRIMER] No Spotify credentials. Aborting.");
    return;
  }
  extern void addSystemLog(const String& tag, const String& msg);
  extern String getCommandOrigin(const String& speakerIp);
  String cmdOrigin = getCommandOrigin(target_ip);
  if (!asegurarSpotifyToken()) {
    Serial.println("[PRIMER] Access token missing or expired. Aborting.");
    addSystemLog("SPOTIFY", "❌ Play cancelled on " + target_ip + " [" + cmdOrigin + "]: no Spotify token");
    return;
  }

  forceHighLoadIndicator = true;
  unsigned long primeStartMs = millis();
  String devMatchHow = "";
  int cloudLookups = 0;

  String hwDevId = "";
  String hwRemoteName = "";
  String hwActiveUser = "";
  getSpeakerZeroConfInfo(target_ip, hwDevId, hwRemoteName, hwActiveUser);

  String bose_name = hwRemoteName;
  if (bose_name == "") {
    HTTPClient http;
    http.begin("http://" + target_ip + ":8090/info");
    http.setTimeout(2000);
    if (http.GET() == 200) {
      String res = http.getString();
      int n1 = res.indexOf("<name>");
      if (n1 != -1) bose_name = res.substring(n1 + 6, res.indexOf("</name>", n1));
    }
    http.end();
  }
  if (bose_name == "") bose_name = "Bose Speaker";

  bool wasStandby = false;
  bool webWakeNoPower = false;
  bool isPhysicalOrColdWake = false;
  String initialState = "no answer";
  String initialUser = hwActiveUser;

  {
    feedActivePresetSilence();
    HTTPClient httpNp;
    httpNp.begin("http://" + target_ip + ":8090/nowPlaying");
    httpNp.setTimeout(1200);
    if (httpNp.GET() == 200) {
      String npStr = httpNp.getString();
      {
        int sI = npStr.indexOf("source=\"");
        String s0 = (sI != -1) ? npStr.substring(sI + 8, npStr.indexOf("\"", sI + 8)) : "?";
        int pI = npStr.indexOf("<playStatus>");
        String p0 = (pI != -1) ? npStr.substring(pI + 12, npStr.indexOf("</playStatus>", pI)) : "";
        p0.replace("_STATE", "");
        initialState = s0 + (p0.length() ? ("/" + p0) : "");
      }
      if (npStr.indexOf("source=\"STANDBY\"") != -1) {
        wasStandby = true;
        isPhysicalOrColdWake = true;
        if (!isPhysicalTrigger) {

          Serial.printf("[PRIMER] '%s' in STANDBY. No POWER: the Spotify Play wakes it.\n", target_ip.c_str());
          webWakeNoPower = true;
          delayWithSilenceFeed(300);
        } else {
          Serial.printf("[PRIMER] '%s' woken by a physical button. No POWER toggle.\n", target_ip.c_str());
          delayWithSilenceFeed(600);
        }
      } else if (npStr.indexOf("/preset/") != -1 || npStr.indexOf("LOCAL_INTERNET_RADIO") != -1 || npStr.indexOf("INVALID_SOURCE") != -1) {
        isPhysicalOrColdWake = true;
      }
    }
    httpNp.end();
  }

  if (!wasStandby && initialVolume > 0 && initialVolume <= 100) {
    HTTPClient httpVol;
    httpVol.begin("http://" + target_ip + ":8090/volume");
    httpVol.setTimeout(800);
    httpVol.addHeader("Content-Type", "text/xml");
    httpVol.POST("<volume>" + String(initialVolume) + "</volume>");
    httpVol.end();
    Serial.printf("[PRIMER] 🔊 Volume set to %d%%\n", initialVolume);
  }

  Serial.printf("[PRIMER] Speaker: '%s' (IP: %s | HW DevID: %s | Session: '%s')\n",
                bose_name.c_str(), target_ip.c_str(),
                hwDevId.length() > 0 ? hwDevId.c_str() : "N/D",
                hwActiveUser.length() > 0 ? hwActiveUser.c_str() : "empty");

  extern void notePresetSelectionForZone(const String& ip);
  notePresetSelectionForZone(target_ip);
  bool coldBootInjection = false;
  bool accountResetDone = false;
  int cuenta = compararCuentaBocina(hwActiveUser);
  bool sessionEmpty = (hwActiveUser == "");
  bool switchingFromOtherAccount = (cuenta == 0);
  bool unknownAccount = (!sessionEmpty && cuenta == -1);
  {
    String decision = sessionEmpty ? "EMPTY session -> addUser"
                    : (cuenta == 1) ? "same account -> nothing to do"
                    : (cuenta == 0) ? "OTHER account (by ID) -> resetUsers+addUser"
                    : "own ID still unknown -> addUser WITHOUT reset";
    addSystemLog("ACCOUNT", "'" + bose_name + "': speaker=" + (sessionEmpty ? String("(empty)") : hwActiveUser) +
                 " expected=" + (spot_uid.length() ? spot_uid : String("(no ID)")) + " -> " + decision);
  }

  auto refreshZcSafe = [&]() -> bool {
    String d = "", n = "", u = "";
    bool ok = getSpeakerZeroConfInfo(target_ip, d, n, u);
    if (d.length() > 0) hwDevId = d;
    if (n.length() > 0) hwRemoteName = n;
    if (ok) hwActiveUser = u;
    return ok;
  };

  const int extraWaitSteps = isPhysicalTrigger ? 2 : 6;

  if (sessionEmpty || switchingFromOtherAccount || unknownAccount) {
    coldBootInjection = true;
    if (switchingFromOtherAccount) {
      Serial.printf("[PRIMER] Account handover on '%s' ('%s' -> '%s'): step 1 = addUser without reset\n",
                    bose_name.c_str(), hwActiveUser.c_str(), spot_uid.c_str());
    } else if (sessionEmpty) {
      Serial.printf("[PRIMER] Empty eSDK session on '%s'. Waking it through ZeroConf 8200...\n", bose_name.c_str());
    } else {
      Serial.printf("[PRIMER] '%s' has user '%s' and our ID is unknown: addUser without reset.\n",
                    bose_name.c_str(), hwActiveUser.c_str());
    }

    primeZeroConfSpotify(target_ip, false);
    delayWithSilenceFeed(1200);
    refreshZcSafe();
    for (int w = 0; w < extraWaitSteps && compararCuentaBocina(hwActiveUser) != 1; w++) {
      delayWithSilenceFeed(700);
      refreshZcSafe();

      if (hwActiveUser == "" && w == (extraWaitSteps / 2)) {
        primeZeroConfSpotify(target_ip, false);
      }
    }

    if (switchingFromOtherAccount && compararCuentaBocina(hwActiveUser) == 0) {
      addSystemLog("ACCOUNT", "'" + bose_name + "': still on the other account after addUser -> step 2: resetUsers + addUser");
      primeZeroConfSpotify(target_ip, true);
      accountResetDone = true;
      delayWithSilenceFeed(1200);
      refreshZcSafe();
      for (int w = 0; w < extraWaitSteps && compararCuentaBocina(hwActiveUser) != 1; w++) {
        delayWithSilenceFeed(700);
        refreshZcSafe();
        if (hwActiveUser == "" && w == 1) primeZeroConfSpotify(target_ip, false);
      }
    }
    notePresetSelectionForZone(target_ip);
    {
      int c2 = compararCuentaBocina(hwActiveUser);
      addSystemLog("ACCOUNT", "'" + bose_name + "' after the session handover: " +
                   String(hwActiveUser == "" ? "EMPTY" : (c2 == 1 ? "HOUSE account ✅" : (c2 == 0 ? "still OTHER account" : "?"))) +
                   " (" + String((millis() - primeStartMs) / 1000.0, 1) + " s)");
    }
    Serial.printf("[PRIMER] eSDK after handover: user = '%s'\n", hwActiveUser.c_str());
  }

  String dev_id = "";
  auto buscarDispositivo = [&](int timeoutMs) -> String {
    cloudLookups++;
    feedActivePresetSilence();
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient httpSpot;
    httpSpot.begin(client, "https://api.spotify.com/v1/me/player/devices");
    httpSpot.addHeader("Authorization", "Bearer " + spot_access);
    httpSpot.setTimeout(timeoutMs);

    int getDevCode = httpSpot.GET();
    if (getDevCode == 401) {
      httpSpot.end();
      if (refrescarSpotifyToken()) {
        httpSpot.begin(client, "https://api.spotify.com/v1/me/player/devices");
        httpSpot.addHeader("Authorization", "Bearer " + spot_access);
        httpSpot.setTimeout(timeoutMs);
        getDevCode = httpSpot.GET();
      }
    }

    String foundId = "";
    if (getDevCode == 200) {
      String res = httpSpot.getString();
      Serial.println("[SPOTIFY CLOUD] Devices on the account:");

      int searchPos = 0;
      int devCount = 0;
      while ((searchPos = res.indexOf("\"id\"", searchPos)) != -1) {
        int startObj = res.lastIndexOf('{', searchPos);
        int endObj = res.indexOf('}', searchPos);
        if (startObj == -1 || endObj == -1 || endObj <= searchPos) {
          searchPos += 4;
          continue;
        }
        String block = res.substring(startObj, endObj + 1);
        searchPos = endObj + 1;

        String dId = "";
        int idKey = block.indexOf("\"id\"");
        if (idKey != -1) {
          int colon = block.indexOf(':', idKey);
          if (colon != -1) {
            int q1 = block.indexOf('"', colon);
            if (q1 != -1) {
              int q2 = block.indexOf('"', q1 + 1);
              if (q2 != -1) dId = block.substring(q1 + 1, q2);
            }
          }
        }

        String dName = "";
        int nameKey = block.indexOf("\"name\"");
        if (nameKey != -1) {
          int colon = block.indexOf(':', nameKey);
          if (colon != -1) {
            int q1 = block.indexOf('"', colon);
            if (q1 != -1) {
              int q2 = block.indexOf('"', q1 + 1);
              if (q2 != -1) dName = block.substring(q1 + 1, q2);
            }
          }
        }

        String dType = "";
        int typeKey = block.indexOf("\"type\"");
        if (typeKey != -1) {
          int colon = block.indexOf(':', typeKey);
          if (colon != -1) {
            int q1 = block.indexOf('"', colon);
            if (q1 != -1) {
              int q2 = block.indexOf('"', q1 + 1);
              if (q2 != -1) dType = block.substring(q1 + 1, q2);
            }
          }
        }

        int actKey = block.indexOf("\"is_active\"");
        bool isActive = false;
        if (actKey != -1) {
          int colon = block.indexOf(':', actKey);
          if (colon != -1 && block.substring(colon, min((int)block.length(), colon + 15)).indexOf("true") != -1) {
            isActive = true;
          }
        }

        if (dId.length() > 0) {
          devCount++;
          Serial.printf("  [%d] '%s' (%s) | Active: %s | ID: %s\n",
                        devCount, dName.c_str(), dType.c_str(), isActive ? "YES" : "NO", dId.c_str());

          if (hwDevId != "" && dId.equalsIgnoreCase(hwDevId)) {
            foundId = dId;
            devMatchHow = "ID-HW";
          }

          if (foundId == "" && dName != "") {
            String cand_lower = dName; cand_lower.toLowerCase();
            String bose_lower = bose_name; bose_lower.toLowerCase();
            String remote_lower = hwRemoteName; remote_lower.toLowerCase();

            if (cand_lower.indexOf(bose_lower) != -1 || bose_lower.indexOf(cand_lower) != -1 ||
                (remote_lower != "" && (cand_lower.indexOf(remote_lower) != -1 || remote_lower.indexOf(cand_lower) != -1))) {
              foundId = dId;
              devMatchHow = "nombre '" + dName + "'";
            }
          }
        }
      }
      if (devCount == 0) {
        Serial.println("  (Spotify device list is empty)");
      }
    } else {
      Serial.printf("[SPOTIFY CLOUD] Query returned HTTP %d\n", getDevCode);
    }
    httpSpot.end();
    return foundId;
  };

  dev_id = buscarDispositivo(2200);

  if (dev_id == "" && coldBootInjection) {

    Serial.printf("[PRIMER] '%s' just primed; waiting 1 s for Spotify to see it...\n", bose_name.c_str());

    int extraLookups = isPhysicalTrigger ? 1 : 3;
    for (int k = 0; k < extraLookups && dev_id == ""; k++) {
      delayWithSilenceFeed(k == 0 ? 1000 : 1500);
      dev_id = buscarDispositivo(2200);
    }
  } else if (dev_id == "") {

    Serial.printf("[PRIMER] '%s' not visible to Spotify (idle/zombie eSDK session). Waking it through ZeroConf 8200...\n", bose_name.c_str());
    primeZeroConfSpotify(target_ip, true);
    coldBootInjection = true;
    delayWithSilenceFeed(1200);
    dev_id = buscarDispositivo(2200);
    if (dev_id == "") {
      Serial.println("[PRIMER] Waiting 1.5 s for Spotify to see it...");
      delayWithSilenceFeed(1500);
      dev_id = buscarDispositivo(2200);
    }
  }
  (void)accountResetDone;

  if (dev_id == "" && hwDevId == "") {
    delayWithSilenceFeed(800);
    refreshZcSafe();
  }

  if (dev_id == "" && hwDevId != "") {
    Serial.printf("[PRIMER] Using the eSDK hardware DeviceID: %s\n", hwDevId.c_str());
    dev_id = hwDevId;
    devMatchHow = "direct HW ID (not visible in the cloud)";
  }

  if (dev_id == "") {
    Serial.printf("[PRIMER] Speaker '%s' not found by Spotify. Aborting.\n", bose_name.c_str());
    addSystemLog("SPOTIFY", "❌ '" + bose_name + "' (" + target_ip + ") [" + cmdOrigin + "] not found by Spotify after " +
                 String(cloudLookups) + " lookups. Play cancelled.");
    forceHighLoadIndicator = false;
    return;
  }

  if (uri != "") {
    String body = "";
    if (uri.indexOf("#") != -1) {
      int hPos = uri.indexOf('#');
      String ctx = uri.substring(0, hPos);
      String trk = uri.substring(hPos + 1);

      long posMs = -1;
      int atPos = trk.indexOf('@');
      if (atPos != -1) { posMs = trk.substring(atPos + 1).toInt(); trk = trk.substring(0, atPos); }
      if (ctx.indexOf("artist") != -1 || trk.length() == 0) {
        body = "{\"context_uri\":\"" + ctx + "\"}";
      } else {
        body = "{\"context_uri\":\"" + ctx + "\",\"offset\":{\"uri\":\"" + trk + "\"}" +
               (posMs > 0 ? (",\"position_ms\":" + String(posMs)) : String("")) + "}";
      }
    } else if (uri.indexOf("artist") != -1) {

      body = "{\"context_uri\":\"" + uri + "\"}";
    } else if (uri.indexOf("playlist") != -1 || uri.indexOf("album") != -1) {
      body = "{\"context_uri\":\"" + uri + "\",\"offset\":{\"position\":0}}";
    } else if (uri.indexOf(",") != -1) {
      body = "{\"uris\":[";
      int start = 0;
      bool first = true;
      while (start < uri.length()) {
        int comma = uri.indexOf(',', start);
        String singleUri = (comma != -1) ? uri.substring(start, comma) : uri.substring(start);
        singleUri.trim();
        if (singleUri.length() > 0) {
          if (!first) body += ",";
          body += "\"" + singleUri + "\"";
          first = false;
        }
        if (comma == -1) break;
        start = comma + 1;
      }
      body += "]}";
    } else {
      body = "{\"uris\":[\"" + uri + "\"]}";
    }

    WiFiClientSecure client2;
    client2.setInsecure();
    HTTPClient httpPlay;
    httpPlay.setTimeout(4000);
    String url_play = "https://api.spotify.com/v1/me/player/play?device_id=" + dev_id;
    feedActivePresetSilence();
    httpPlay.begin(client2, url_play);
    httpPlay.addHeader("Authorization", "Bearer " + spot_access);
    httpPlay.addHeader("Content-Type", "application/json");

    int code = httpPlay.PUT(body);
    Serial.printf("[PRIMER] Spotify Play on '%s' -> HTTP %d\n", bose_name.c_str(), code);

    String codesTrail = String(code);
    {
      String ctx = "before=" + initialState;
      if (wasStandby) ctx += (isPhysicalTrigger ? ", woken by button" : ", no POWER (Spotify wakes it)");
      {
        int c0 = compararCuentaBocina(initialUser);
        ctx += ", eSDK=" + String(initialUser == "" ? "EMPTY" : (c0 == 1 ? "ok" : (c0 == 0 ? "OTHER ACCOUNT" : "? no ID")));
      }
      if (coldBootInjection) ctx += ", primed 8200";
      ctx += ", disp=" + (devMatchHow.length() ? devMatchHow : String("?"));
      if (cloudLookups > 1) ctx += " (" + String(cloudLookups) + " consultas)";
      ctx += ", " + String((millis() - primeStartMs) / 1000.0, 1) + "s";
      addSystemLog("SPOTIFY", "Play on '" + bose_name + "' (" + target_ip + ") -> HTTP " + String(code) +
                   " [" + cmdOrigin + "] " + ctx);
    }

    if (code == 401 || code == -11 || code == 403) {
      Serial.printf("[PRIMER] HTTP %d on /play. Refreshing and priming 8200...\n", code);
      if (refrescarSpotifyToken()) {
        primeZeroConfSpotify(target_ip, true);
        delayWithSilenceFeed(800);
        feedActivePresetSilence();
        httpPlay.begin(client2, url_play);
        httpPlay.addHeader("Authorization", "Bearer " + spot_access);
        httpPlay.addHeader("Content-Type", "application/json");
        httpPlay.setTimeout(5000);
        code = httpPlay.PUT(body);
        Serial.printf("[PRIMER] Retry after priming -> HTTP %d\n", code);
        codesTrail += " > primed+retry " + String(code);
      }
    } else if (code == 404) {
      Serial.printf("[PRIMER] 404: device offline in Spotify (zombie 1/2). Forcing a ZeroConf 8200 soft-kick...\n");
      primeZeroConfSpotify(target_ip, true);
      coldBootInjection = true;
      delayWithSilenceFeed(1500);
      String cloudDev = buscarDispositivo(2200);
      if (cloudDev != "") dev_id = cloudDev;
      String retryUrl = "https://api.spotify.com/v1/me/player/play?device_id=" + dev_id;
      httpPlay.begin(client2, retryUrl);
      httpPlay.addHeader("Authorization", "Bearer " + spot_access);
      httpPlay.addHeader("Content-Type", "application/json");
      code = httpPlay.PUT(body);
      Serial.printf("[PRIMER] Spotify Play retry on '%s' -> HTTP %d\n", bose_name.c_str(), code);
      codesTrail += " > session+retry " + String(code);
    } else if (coldBootInjection && code != 200 && code != 204 && code != 202) {
      Serial.printf("[PRIMER] Cold link after power loss (HTTP %d). Waiting 1.5 s...\n", code);
      delayWithSilenceFeed(1500);
      feedActivePresetSilence();
      httpPlay.begin(client2, url_play);
      httpPlay.addHeader("Authorization", "Bearer " + spot_access);
      httpPlay.addHeader("Content-Type", "application/json");
      code = httpPlay.PUT(body);
      Serial.printf("[PRIMER] Cold retry after power loss -> HTTP %d\n", code);
      codesTrail += " > cold retry " + String(code);
    }
    httpPlay.end();
    if (codesTrail.indexOf('>') != -1) {
      addSystemLog("SPOTIFY", "'" + bose_name + "' Play retries: " + codesTrail);
    }

    if (wasStandby || isPhysicalOrColdWake || coldBootInjection) {
      extern void armColdStartWatchdog(const String& ip);
      armColdStartWatchdog(target_ip);
    }

    String wantCtx = "";
    if (uri.indexOf('#') != -1) wantCtx = uri.substring(0, uri.indexOf('#'));
    else if (uri.indexOf(',') == -1 && (uri.indexOf("playlist") != -1 || uri.indexOf("album") != -1 || uri.indexOf("artist") != -1)) wantCtx = uri;

    delayWithSilenceFeed(1200);
    feedActivePresetSilence();
    HTTPClient httpNpCheck;
    httpNpCheck.begin("http://" + target_ip + ":8090/nowPlaying");
    httpNpCheck.setTimeout(1500);
    if (httpNpCheck.GET() == 200) {
      String npXml = httpNpCheck.getString();

      if (webWakeNoPower && npXml.indexOf("source=\"STANDBY\"") != -1) {
        httpNpCheck.end();
        int pk1 = 0, pk2 = 0;
        sendSpeakerKeyPressRelease(target_ip, "POWER", pk1, pk2, 60);
        delayWithSilenceFeed(1800);
        feedActivePresetSilence();
        httpPlay.begin(client2, url_play);
        httpPlay.addHeader("Authorization", "Bearer " + spot_access);
        httpPlay.addHeader("Content-Type", "application/json");
        int rc = httpPlay.PUT(body);
        httpPlay.end();
        addSystemLog("SPOTIFY", "'" + bose_name + "' was still in STANDBY after Play without POWER -> fallback POWER + Play -> HTTP " + String(rc));
        npXml = "";
        httpNpCheck.begin("http://" + target_ip + ":8090/nowPlaying");
        httpNpCheck.setTimeout(1500);
        if (httpNpCheck.GET() == 200) npXml = httpNpCheck.getString();
      }

      if (npXml.indexOf("source=\"SPOTIFY\"") != -1 && (npXml.indexOf("PAUSE_STATE") != -1 || npXml.indexOf("STOP_STATE") != -1)) {
        Serial.printf("[PRIMER] Speaker '%s' paused/buffering after wake. Sending a PLAY kick...\n", target_ip.c_str());
        int kc1 = 0, kc2 = 0;
        sendSpeakerKeyPressRelease(target_ip, "PLAY", kc1, kc2, 80);
        addSystemLog("SPOTIFY", "Kick PLAY +1.2s on " + target_ip + " (was paused/buffering) -> press " +
                     String(kc1) + " / release " + String(kc2));
      } else if (coldBootInjection && npXml.indexOf("source=\"SPOTIFY\"") != -1 && npXml.indexOf("PLAY_STATE") == -1) {
        Serial.printf("[PRIMER] Cold link after power loss: speaker ready but silent. Sending Play again...\n");
        httpPlay.begin(client2, url_play);
        httpPlay.addHeader("Authorization", "Bearer " + spot_access);
        httpPlay.addHeader("Content-Type", "application/json");
        int rCode = httpPlay.PUT(body);
        Serial.printf("[PRIMER] Second Play after power loss -> HTTP %d\n", rCode);
        addSystemLog("SPOTIFY", "Second Play after power loss on " + target_ip + " -> HTTP " + String(rCode));
        httpPlay.end();
      }
    }
    httpNpCheck.end();

    if (uri.indexOf('#') != -1 && uri.lastIndexOf('@') > uri.indexOf('#')) {
      long wantMs = uri.substring(uri.lastIndexOf('@') + 1).toInt();
      String wantTrk = uri.substring(uri.indexOf('#') + 1, uri.lastIndexOf('@'));
      unsigned long playSentMs = millis() - 1200UL;
      for (int t = 0; t < 4 && wantMs > 8000; t++) {
        if (t > 0) delayWithSilenceFeed(1200);
        HTTPClient hs;
        hs.begin("http://" + target_ip + ":8090/nowPlaying");
        hs.setTimeout(1200);
        String np2 = (hs.GET() == 200) ? hs.getString() : String("");
        hs.end();
        if (np2.indexOf("PLAY_STATE") == -1) continue;
        int ti = np2.indexOf("<trackID>");
        if (ti != -1 && np2.indexOf(wantTrk, ti) == -1) break;
        long curS = -1;
        int tm = np2.indexOf("<time ");
        if (tm != -1) { int gt = np2.indexOf('>', tm); if (gt != -1) curS = np2.substring(gt + 1).toInt(); }
        long target = wantMs + (long)(millis() - playSentMs);
        if (curS >= 0 && curS * 1000L >= target - 8000L) break;
        WiFiClientSecure cs;
        cs.setInsecure();
        HTTPClient hk;
        hk.setTimeout(3000);
        hk.begin(cs, "https://api.spotify.com/v1/me/player/seek?position_ms=" + String(target) + "&device_id=" + dev_id);
        hk.addHeader("Authorization", "Bearer " + spot_access);
        hk.addHeader("Content-Length", "0");
        int sc = hk.PUT("");
        hk.end();
        addSystemLog("SPOTIFY", "'" + bose_name + "' started at " + String(curS) + " s -> seek to " + String(target / 1000) +
                     " s (align position) -> HTTP " + String(sc));
        break;
      }
    }

    if (wantCtx.length() > 0 && (wasStandby || isPhysicalOrColdWake || coldBootInjection)) {
      extern void armSpotifyContextGuard(const String& ip, const String& wantCtx, const String& uri, int vol);
      armSpotifyContextGuard(target_ip, wantCtx, uri, initialVolume);
    }

    extern void queuePlaybackVerify(const String& ip, const String& label);
    queuePlaybackVerify(target_ip, "'" + bose_name + "' [" + cmdOrigin + "] HTTP " + codesTrail);
  }

  forceHighLoadIndicator = false;
}

#endif
