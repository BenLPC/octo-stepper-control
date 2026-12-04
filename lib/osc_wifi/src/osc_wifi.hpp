#include <WiFi.h>

#ifndef OSC_WIFI_H
#define OSC_WIFI_H

int initialiseServer(WiFiServer& server, const char* ssid, const char* password);
int handleWiFiServer(WiFiServer& server);

#endif