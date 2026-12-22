#include <QNEthernet.h>
#include <ArduinoJson.h>

using namespace qindesign::network;

#if !defined(QNETHERNET_INTERNAL_WIFI_DRIVER_OPS)
#error "Define ARDUINO_TEENSY41_CYW4343W=1 to compile in WiFi"
#endif

// --------------------------------------------------------------------------
//  Configuration
// --------------------------------------------------------------------------

// Set these here or with build flags, for example: -DWIFI_SSID=\"mySSID\"
#ifndef WIFI_SSID
#define WIFI_SSID "yourSSID"
#endif
#ifndef WIFI_PASSPHRASE
#define WIFI_PASSPHRASE "yourPassphrase"  // Empty for an open network
#endif

// NOTE: If using the Dogbone06 CYW4343W card change "#define WIFI_DEVICE CYW43439"
//       line #43 in "QNEthernet_WIFI_0.37.0/src/qnethernet/drivers/cyw4343w/src/misc_defs.h"
//       to #define WIFI_DEVICE CYW4343W. Default is "#define WIFI_DEVICE CYW43439".
//       Also, this sketch requires use of the ArduinoJson library. Install it with
//       the Arduino library manager.

const char *server = "geocoding-api.open-meteo.com";
const int port = 80;
const char *resource = "/v1/search?name=DisneyLand";
constexpr uint32_t kDHCPTimeout = 15000;  // 15 seconds

WiFiClient client;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 4000)
    ;

  printf("%cGeo Coding example\n\n",12);
  // Initialize Ethernet (DHCP)
  if (!WiFi.begin(WIFI_SSID, WIFI_PASSPHRASE)) {
    printf("begin() failed: errno=%d\r\n", errno);
    return;
  }

  uint8_t mac[6];
  WiFi.macAddress(mac);  // This is informative; it retrieves, not sets
  printf("MAC = %02x:%02x:%02x:%02x:%02x:%02x\r\n",
         mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);

  printf("Waiting for local IP...\r\n");
  if (!WiFi.waitForLocalIP(kDHCPTimeout)) {
    printf("Failed to get IP address from DHCP\r\n");
    return;
  }

  IPAddress ip = WiFi.localIP();
  printf("    Local IP    = %u.%u.%u.%u\r\n", ip[0], ip[1], ip[2], ip[3]);
  ip = WiFi.subnetMask();
  printf("    Subnet mask = %u.%u.%u.%u\r\n", ip[0], ip[1], ip[2], ip[3]);
  ip = WiFi.gatewayIP();
  printf("    Gateway     = %u.%u.%u.%u\r\n", ip[0], ip[1], ip[2], ip[3]);
  ip = WiFi.dnsServerIP();
  printf("    DNS         = %u.%u.%u.%u\r\n", ip[0], ip[1], ip[2], ip[3]);

  printf("\r\n");



  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  // Connect to server
  if (client.connect(server, port)) {
    Serial.println("Connected to server. Sending request...");

    // Send HTTP GET Request
    client.printf("GET %s HTTP/1.1\r\n", resource);
    client.printf("Host: %s\r\n", server);
    client.println("User-Agent: Teensy-QNEthernet");
    client.println("Connection: close");
    client.println();
  } else {
    Serial.println("Connection failed.");
  }
}




JsonDocument doc;
void loop() {
  // Read response stream
  uint8_t state = 0;
  while (client.available()) {
    char c = client.read();

    // search for blank line:
    switch (state) {
      case 0:
        state = (c == '\r') ? 1 : 0;
        break;

      case 1:
        state = (c == '\n') ? 2 : 0;
        break;
      case 2:
        state = (c == '\r') ? 3 : 0;
        break;
      case 3:
        state = (c == '\n') ? 4 : 0;
        break;
    }
    if (state == 4) {
      DeserializationError error = deserializeJson(doc, client);

      if (!error) {
        const char *name = doc["results"][0]["name"];
        double latitude = doc["results"][0]["latitude"];
        double longitude = doc["results"][0]["longitude"];

        Serial.printf("Location: %s (Lat: %f, Lon: %f)\n", name, latitude, longitude);
      }
    }
  }

  // If server disconnects, stop client
  if (!client.connected() && !client.available()) {
    client.stop();
  }
}
