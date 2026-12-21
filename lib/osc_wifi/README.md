# osc_wifi Implementation Documentation

## `initialiseWebServer()`

### Description

Connects the ESP32 to the configured Wi-Fi network in station mode and starts
the HTTP server. The client device must join the same network and open the
printed IP address in a browser using `http://`.

### Parameters

**`const char* ssid`**
: the WiFi network name.
**`const char* password`**
: the WiFi network password.

### Returns

Boolean-like `int` for success/fail.

## `handleWebServer()`

### Description

Calls WebServer::handleClient() using internal Webserver pointer.

### Parameters

None.

### Returns

Void.