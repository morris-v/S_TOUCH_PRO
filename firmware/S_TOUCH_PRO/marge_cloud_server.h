#ifndef MARGE_CLOUD_SERVER_H
#define MARGE_CLOUD_SERVER_H

#include <WebServer.h>
#include <WiFi.h>

bool bmxRegistryDelivered = false;

class MargeCloudServer {
public:
  static void registerRoutes(WebServer& server) {

    server.on("/bmx/registry/v1/services", HTTP_GET, [&server]() {
      bmxRegistryDelivered = true;
      String espIp = WiFi.localIP().toString();
      String json = "{\n"
                    "  \"_links\": { \"bmx_services_availability\": { \"href\": \"../servicesAvailability\" } },\n"
                    "  \"askAgainAfter\": 604800000,\n"
                    "  \"bmx_services\": [\n"
                    "    {\n"
                    "      \"id\": { \"name\": \"LOCAL_INTERNET_RADIO\", \"value\": 11 },\n"
                    "      \"baseUrl\": \"http://" + espIp + "/radio\",\n"
                    "      \"_links\": { \"bmx_token\": { \"href\": \"/token\" }, \"self\": { \"href\": \"/\" } },\n"
                    "      \"askAdapter\": false,\n"
                    "      \"authenticationModel\": { \"anonymousAccount\": { \"autoCreate\": true, \"enabled\": true } },\n"
                    "      \"streamTypes\": [\"liveRadio\"],\n"
                    "      \"assets\": { \"name\": \"Hybrid Radio\" }\n"
                    "    }\n"
                    "  ]\n"
                    "}";
      server.sendHeader("Content-Type", "application/json");
      server.send(200, "application/json", json);
      Serial.println("[CLOUD] BMX registry sent.");
    });

    auto sendSourceProviders = [&server]() {
      bmxRegistryDelivered = true;
      String xml = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                   "<sourceProviders>\n"
                   "    <sourceprovider id=\"2\">\n"
                   "        <name>INTERNET_RADIO</name>\n"
                   "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                   "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                   "    </sourceprovider>\n"
                   "    <sourceprovider id=\"7\">\n"
                   "        <name>SPOTIFY</name>\n"
                   "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                   "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                   "    </sourceprovider>\n"
                   "    <sourceprovider id=\"9\">\n"
                   "        <name>AUX</name>\n"
                   "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                   "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                   "    </sourceprovider>\n"
                   "    <sourceprovider id=\"11\">\n"
                   "        <name>LOCAL_INTERNET_RADIO</name>\n"
                   "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                   "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                   "    </sourceprovider>\n"
                   "    <sourceprovider id=\"25\">\n"
                   "        <name>TUNEIN</name>\n"
                   "        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>\n"
                   "        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>\n"
                   "    </sourceprovider>\n"
                   "</sourceProviders>";
      server.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      server.send(200, "application/xml", xml);
      Serial.println("[CLOUD] SourceProviders sent (INTERNET_RADIO, SPOTIFY, AUX, LOCAL_INTERNET_RADIO, TUNEIN).");
    };

    server.on("/streaming/sourceproviders", HTTP_GET, sendSourceProviders);
    server.on("/marge/streaming/sourceproviders", HTTP_GET, sendSourceProviders);

    auto sendPowerOn = [&server]() {
      server.sendHeader("Content-Type", "application/vnd.bose.streaming-v1.2+xml");
      server.send(200, "application/xml", "<status>success</status>");
      Serial.println("[CLOUD] Power-on signal confirmed.");

      String clientIp = server.client().remoteIP().toString();
      if (clientIp != "" && clientIp != "127.0.0.1" && clientIp != "0.0.0.0") {
        extern void queueZeroConfPrime(const String& ip);
        queueZeroConfPrime(clientIp);
      }
    };
    server.on("/streaming/support/power_on", HTTP_POST, sendPowerOn);
    server.on("/marge/streaming/support/power_on", HTTP_POST, sendPowerOn);

    auto sendProviderSettings = [&server]() {
      server.send(200, "application/vnd.bose.streaming-v1.2+xml", "");
    };
    server.on("/streaming/account/provider_settings", HTTP_GET, sendProviderSettings);
    server.on("/marge/streaming/account/provider_settings", HTTP_GET, sendProviderSettings);
  }

  static String buildAccountFullXml(const String& accountId, const String& espIp, String devId = "UNKNOWN", String devName = "Bose Speaker",
                                    const String& spUser = "") {
    extern String nativeSpotifyLocation(const String& uri);
    extern String stationTriggerUrl(const String& streamUrl, const String& title, const String& img);
    extern String getPresetImageUrl(const String& mac, int slot);
    extern void parsePresetFields(const String& saved, String& src, String& uri, String& name);
    extern String getVirtualPreset(int num);
    extern String getPresetBocina(String mac, int num);
    extern int getPresetsMode();
    extern String escapeXmlString(const String& s);
    if (devId == "" || devId == "0000000") devId = "UNKNOWN";
    if (devName == "") devName = "Bose Speaker";

    bool perSpeaker = (getPresetsMode() == 1 && devId.length() >= 6 && devId != "UNKNOWN");

    String presetsXml = "<presets>";
    for (int i = 1; i <= 6; i++) {
      String pData = perSpeaker ? getPresetBocina(devId, i) : getVirtualPreset(i);
      String name = "Preset " + String(i);
      if (pData.length() > 0 && pData != "|") {
        int s1 = pData.indexOf('|');
        if (s1 != -1) {
          int s2 = pData.indexOf('|', s1 + 1);
          if (s2 != -1) {
            name = pData.substring(s2 + 1);
            int s3 = name.indexOf('|');
            if (s3 != -1) name = name.substring(0, s3);
          }
        }
      }

      String cType = "stationurl";
      String loc = "";
      String srcBlk = "\n        <source id=\"10003\" type=\"Audio\">"
                      "\n          <credential type=\"token\">stpro-token</credential>"
                      "\n          <sourceproviderid>11</sourceproviderid>"
                      "\n        </source>";
      {
        String fs, fu, fn;
        parsePresetFields(pData, fs, fu, fn);
        if (fs == "SPOTIFY" && spUser.length() > 0 && nativeSpotifyLocation(fu).length() > 0) {
          cType = "tracklisturl";
          loc = nativeSpotifyLocation(fu);
          srcBlk = "\n        <source id=\"10005\" type=\"Audio\">"
                   "\n          <credential type=\"token_version_3\">stpro-spotify</credential>"
                   "\n          <username>" + escapeXmlString(spUser) + "</username>"
                   "\n          <sourceproviderid>7</sourceproviderid>"
                   "\n        </source>";
        } else if (fs != "SPOTIFY" && (fu.startsWith("http://") || fu.startsWith("https://"))) {
          loc = stationTriggerUrl(fu, name, getPresetImageUrl(devId, i));
        }
      }
      if (loc.length() == 0) continue;
      presetsXml += "\n      <preset buttonNumber=\"" + String(i) + "\">"
                    "\n        <contentItemType>" + cType + "</contentItemType>"
                    "\n        <location>" + escapeXmlString(loc) + "</location>"
                    "\n        <name>" + escapeXmlString(name) + "</name>"
                    "\n        <createdOn>2012-09-19T12:43:00.000+00:00</createdOn>"
                    "\n        <updatedOn>2012-09-19T12:43:00.000+00:00</updatedOn>" + srcBlk +
                    "\n      </preset>";
    }
    presetsXml += "\n    </presets>";

    String xml = "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n"
                 "<account id=\"" + escapeXmlString(accountId) + "\">\n"
                 "  <accountStatus>OK</accountStatus>\n"
                 "  <updateTimestamp>1710000000</updateTimestamp>\n"
                 "  <devices>\n"
                 "    <device deviceid=\"" + escapeXmlString(devId) + "\">\n"
                 "      <name>" + escapeXmlString(devName) + "</name>\n"
                 "      <serialnumber>" + escapeXmlString(devId) + "</serialnumber>\n"
                 "      <setupState>SETUP_READY</setupState>\n"
                 "      " + presetsXml + "\n"
                 "    </device>\n"
                 "  </devices>\n"
                 "  <mode>global</mode>\n"
                 "  <sources>\n"

                 "    <source id=\"10001\" type=\"Audio\">\n"
                 "      <credential type=\"token\">stpro-token</credential>\n"
                 "      <sourceproviderid>9</sourceproviderid>\n"
                 "    </source>\n"
                 "    <source id=\"10002\" type=\"Audio\">\n"
                 "      <credential type=\"token\">stpro-token</credential>\n"
                 "      <sourceproviderid>2</sourceproviderid>\n"
                 "    </source>\n"
                 "    <source id=\"10003\" type=\"Audio\">\n"
                 "      <credential type=\"token\">stpro-token</credential>\n"
                 "      <sourceproviderid>11</sourceproviderid>\n"
                 "    </source>\n"
                 "    <source id=\"10004\" type=\"Audio\">\n"
                 "      <credential type=\"token\">stpro-token</credential>\n"
                 "      <sourceproviderid>25</sourceproviderid>\n"
                 "    </source>\n"
                 "  </sources>\n"
                 "</account>";
    return xml;
  }
};

#endif
