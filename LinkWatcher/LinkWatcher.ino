// SPDX-FileCopyrightText: (c) 2023,2025-2026 Shawn Silverman <shawn@pobox.com>
// SPDX-License-Identifier: AGPL-3.0-or-later

// LinkWatcher is a simple application that watches the link state
// using a listener. It doesn't try to set an address.
//
// This file is part of the QNEthernet library.

#include <QNEthernet.h>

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

// -------------------------------------------------------------------
//  Main Program
// -------------------------------------------------------------------

// Program setup.
void setup() {
  Serial.begin(115200);
  while (!Serial && (millis() < 4000)) {
    // Wait for Serial
  }
  printf("Starting...\r\n");

  // Listen for link changes
  WiFi.onLinkState([](bool state) {
    if (state) {
      printf("[WiFi] Link ON");
/*
      // We can use driver capabilities to determine what to print
      const DriverCapabilities& dc = WiFi.driverCapabilities();
      LinkInfo li = Ethernet.linkInfo();
      if (dc.isLinkSpeedDetectable) {
        printf(", %d Mbps", li.speed);
      }
      if (dc.isLinkFullDuplexDetectable) {
        printf(", %s duplex", li.fullNotHalfDuplex ? "full" : "half");
      }
      if (dc.isLinkCrossoverDetectable) {
        printf(", %s crossover", li.isCrossover ? "is" : "not");
      }
*/
      printf("\r\n");
    } else {
      printf("[WiFi] Link OFF\r\n");
    }
  });

  // We just want to watch the link in this example, so don't start DHCP
  WiFi.setDHCPEnabled(false);
  printf("Starting WiFi with DHCP...\r\n");
  printf("Please Wait...\n");
  if (!WiFi.begin(WIFI_SSID, WIFI_PASSPHRASE)) {
    printf("begin() failed: errno=%d\r\n", errno);
    return;
  }
}

// Program loop.
void loop() {
}
