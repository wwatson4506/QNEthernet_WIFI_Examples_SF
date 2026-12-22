// SPDX-FileCopyrightText: (c) 2025-2026 Shawn Silverman <shawn@pobox.com>
// SPDX-License-Identifier: AGPL-3.0-or-later

// SimplePing demonstrates a simpler Ping program.
//
// In order to use this example, the `QNETHERNET_ENABLE_PING_SEND` macro must be
// defined to `1`, either externally or in the _qnethernet_opts.h_ file. The
// default is enabled.
//
// Note: the configuration macros must either be defined in the
//       project build options or in the qnethernet_opts.h
//       library file.
//
// This file is part of the QNEthernet library.

#include <cinttypes>
#include <cstdint>

#include <QNEthernet.h>

using namespace qindesign::network;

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

constexpr uint32_t kDHCPTimeout = 15000;  // 15 seconds

constexpr unsigned long kPingInterval = 1000;  // 1 second

constexpr char kHostname[]{"arduino.cc"};

// --------------------------------------------------------------------------
//  Program State
// --------------------------------------------------------------------------

namespace {  // Internal linkage section

bool running = false;  // Whether the program is still running

IPAddress hostIP;
unsigned long pingTimer = millis() - kPingInterval;  // Start expired
uint32_t pingCounter = 0;

}  // namespace

// --------------------------------------------------------------------------
//  Main Program
// --------------------------------------------------------------------------

// Program setup.
void setup() {
  Serial.begin(115200);
  while (!Serial && (millis() < 4000)) {
    // Wait for Serial
  }
  printf("Starting...\r\n");

  printf("Starting WiFi with DHCP...\r\n");
  printf("Please Wait...\n");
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

  if (!WiFi.hostByName(kHostname, hostIP)) {
    printf("Failed to look up host (%s)\r\n", kHostname);
    return;
  }

  printf("Pinging %s (%u.%u.%u.%u)...\r\n",
         kHostname, hostIP[0], hostIP[1], hostIP[2], hostIP[3]);

  running = true;
}

// Main program loop.
void loop() {
  if (!running || ((millis() - pingTimer) < kPingInterval)) {
    return;
  }

  ++pingCounter;

  printf("%" PRIu32 ". ", pingCounter);
  long rtt = WiFi.ping(hostIP);
  if (rtt >= 0) {
    printf("Time = %ld ms\r\n", rtt);
    pingTimer = millis() - rtt;
  } else {
    printf("Ping failed\r\n");
    pingTimer = millis();
  }
}
