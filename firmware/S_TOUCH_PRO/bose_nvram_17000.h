#ifndef BOSE_NVRAM_17000_H
#define BOSE_NVRAM_17000_H

#include <WiFi.h>

extern uint8_t getMargeForm();
static String stproDashedIp(const String& ip) { String d = ip; d.replace(".", "-"); return d; }
static bool stproHostResolves(const String& host) {
  IPAddress r;
  return WiFi.hostByName(host.c_str(), r) == 1 && r != IPAddress(0, 0, 0, 0);
}

String stproMargeHost(const String& espIp) {
  uint8_t f = getMargeForm();
  String d = stproDashedIp(espIp);
  if (f == 1) {
    String s = "stpro." + d + ".sslip.io";
    if (stproHostResolves(s)) return s;
    String n = "stpro." + d + ".nip.io";
    if (stproHostResolves(n)) { Serial.println("[NVRAM 17000] sslip.io does not resolve: using nip.io"); return n; }
    return s;
  }
  if (f == 2) return "stpro." + d + ".nip.io";
  if (f == 3) return espIp;
  return "s.t@" + espIp;
}

char stproMargeKind(String marge, const String& espIp, String* outIp = nullptr) {
  marge.trim();
  if (outIp) *outIp = "";
  if (marge.length() == 0) return '-';
  if (marge.indexOf("bose.com") != -1 || marge.indexOf("bose.io") != -1 || marge.indexOf("bosecm.com") != -1) return 'b';
  String a = marge;
  int p = a.indexOf("://"); if (p != -1) a = a.substring(p + 3);
  p = a.indexOf('/'); if (p != -1) a = a.substring(0, p);
  String user = "";
  p = a.lastIndexOf('@'); if (p != -1) { user = a.substring(0, p); a = a.substring(p + 1); }
  p = a.indexOf(':'); if (p != -1) a = a.substring(0, p);
  a.toLowerCase();
  String ip = "";
  bool named = false;
  for (const char* suf : { ".sslip.io", ".nip.io" }) {
    if (a.endsWith(suf)) {
      String h = a.substring(0, a.length() - strlen(suf));
      int q = h.lastIndexOf('.'); if (q != -1) h = h.substring(q + 1);
      h.replace("-", ".");
      ip = h; named = true;
    }
  }
  if (!named) {
    IPAddress t;
    if (!t.fromString(a)) return 'o';
    ip = a;
  }
  if (outIp) *outIp = ip;
  bool same = (ip == espIp);
  if (named) return same ? 'n' : 'x';
  if (user.indexOf('.') != -1) return same ? 't' : 'x';
  return same ? 'i' : 'o';
}

bool injectNvramCloudConfig(const String& speakerIp, const String& espIp, const String& accountId, bool rebootAfter = true,
                            const String& margeHostIn = "") {

  String margeHost = margeHostIn.length() ? margeHostIn : stproMargeHost(espIp);
  Serial.printf("[NVRAM 17000] Connecting to %s:17000 to set the server address (Marge http://%s/marge)...\n", speakerIp.c_str(), margeHost.c_str());

  WiFiClient client;
  client.setTimeout(5000);

  if (!client.connect(speakerIp.c_str(), 17000, 5000)) {
    Serial.println("[NVRAM 17000] Could not open a TCP connection on port 17000.");
    return false;
  }

  Serial.println("[NVRAM 17000] Connected. Sending the settings...");

  client.print("\r\n");
  delay(1000);
  while (client.available()) { Serial.write(client.read()); }

  client.print("sys configuration\r\n");
  delay(1200);
  while (client.available()) { Serial.write(client.read()); }

  String commands[] = {
    "sys configuration bmxRegistryUrl http://" + espIp + "/bmx/registry/v1/services",
    "sys configuration statsServerUrl http://" + espIp,
    "sys configuration margeServerUrl http://" + margeHost + "/marge",
    "envswitch boseurls set http://" + margeHost + "/marge https://worldwide.bose.com/updates/soundtouch",
    "getpdo CurrentSystemConfiguration"
  };

  for (int i = 0; i < 5; i++) {
    if (!client.connected()) {
      Serial.println("[NVRAM 17000] The speaker closed the connection early.");
      client.stop();
      return false;
    }
    Serial.printf("[NVRAM 17000] [%d/5] Enviando: %s\n", i + 1, commands[i].c_str());
    client.print(commands[i] + "\r\n");
    delay(1000);
    while (client.available()) { Serial.write(client.read()); }
  }

  Serial.println("\n[NVRAM 17000] Waiting 3 s so the speaker saves to flash...");
  delay(3000);

  if (rebootAfter && client.connected()) {
    Serial.println("[NVRAM 17000] Rebooting the speaker to apply...");
    client.print("sys reboot\r\n");
    delay(500);
    while (client.available()) { Serial.write(client.read()); }
  }

  client.stop();
  Serial.println("[NVRAM 17000] Server address set.");
  return true;
}

bool revertNvramCloudConfig(const String& speakerIp) {
  Serial.printf("[NVRAM 17000] Connecting to %s:17000 to restore the factory address...\n", speakerIp.c_str());
  WiFiClient client;
  client.setTimeout(5000);
  if (!client.connect(speakerIp.c_str(), 17000, 5000)) {
    Serial.println("[NVRAM 17000] Could not open port 17000 to restore.");
    return false;
  }
  client.print("\r\n");
  delay(1000);
  while (client.available()) { Serial.write(client.read()); }
  client.print("sys configuration\r\n");
  delay(1200);
  while (client.available()) { Serial.write(client.read()); }

  String commands[] = {
    "sys configuration bmxRegistryUrl https://content.api.bose.io/bmx/registry/v1/services",
    "sys configuration statsServerUrl https://events.api.bosecm.com",
    "sys configuration margeServerUrl https://streaming.bose.com",
    "envswitch boseurls set https://streaming.bose.com https://worldwide.bose.com/updates/soundtouch",
    "getpdo CurrentSystemConfiguration"
  };

  for (int i = 0; i < 5; i++) {

    if (!client.connected()) {
      Serial.println("[NVRAM 17000] The speaker closed the connection during the restore.");
      client.stop();
      return false;
    }
    client.print(commands[i] + "\r\n");
    Serial.printf("[NVRAM 17000] Restore [%d/5]: %s\n", i + 1, commands[i].c_str());
    delay(1000);
    while (client.available()) { Serial.write(client.read()); }
  }
  delay(3000);
  if (client.connected()) {
    client.print("sys reboot\r\n");
    delay(500);
  }
  client.stop();
  Serial.println("[NVRAM 17000] Factory address restored. Speaker rebooting.");
  return true;
}

int cloudRedirectState(const String& speakerIp, const String& espIp) {
  HTTPClient h; h.setConnectTimeout(1200); h.setTimeout(2000);
  h.begin("http://" + speakerIp + ":8090/info");
  String marge = "";
  bool ok = (h.GET() == 200);
  if (ok) {
    String s = h.getString();
    int a = s.indexOf("<margeURL>");
    if (a != -1) { a += 10; int b = s.indexOf("</margeURL>", a); if (b != -1) marge = s.substring(a, b); }
  }
  h.end();
  if (!ok) return -1;
  marge.trim();

  char k = stproMargeKind(marge, espIp);
  bool pointsHere = (k == 't' || k == 'n' || k == 'i');
  if (!pointsHere) {

    if (k == 'x' || k == 'o') return 1;
    return 0;
  }

  HTTPClient h2; h2.setConnectTimeout(1200); h2.setTimeout(2000);
  h2.begin("http://" + speakerIp + ":8090/sources");
  int ready = 1;
  if (h2.GET() == 200) {
    if (h2.getString().indexOf("LOCAL_INTERNET_RADIO") != -1) ready = 2;
  }
  h2.end();
  return ready;
}

bool rebootBoseSpeaker(const String& speakerIp) {
  WiFiClient client;
  client.setTimeout(3000);
  if (!client.connect(speakerIp.c_str(), 17000, 3000)) return false;
  client.print("\r\n");
  delay(500);
  client.print("sys reboot\r\n");
  delay(500);
  client.stop();
  Serial.printf("[NVRAM 17000] Reboot command sent to %s\n", speakerIp.c_str());
  return true;
}

#endif
