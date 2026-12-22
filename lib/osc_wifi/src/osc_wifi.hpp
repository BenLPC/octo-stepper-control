#include <WiFi.h>

#ifndef OSC_WIFI_H
#define OSC_WIFI_H

int initialiseWebServer(const char* ssid, const char* password,
    const char* OTAhostname, const char* OTApassword);
void combinedSerial(String message, bool printLine = false);
void oscWebSerial(String message);
void handleWebServer();

#endif