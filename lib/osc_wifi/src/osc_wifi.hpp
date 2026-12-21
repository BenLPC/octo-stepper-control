#include <WiFi.h>

#ifndef OSC_WIFI_H
#define OSC_WIFI_H

int initialiseWebServer(const char* ssid, const char* password);
void handleWebServer();

#endif