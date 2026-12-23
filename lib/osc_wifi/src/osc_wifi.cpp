#include <Arduino.h>
#include "osc_wifi.hpp"
#include <WiFi.h>
#include <WebServer.h>
#include <osc_joint.hpp>
#include <osc_rotation.hpp>
#include <ESPmDNS.h>
#include <Update.h>
#include <string>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <ArduinoOTA.h>
#include "style.hpp"
#include "script.hpp"

WebServer server(80);
bool firmwareUploadFailed = false;
bool firmwareUploadSucceeded = false;
String firmwareUploadError;
String firmwareOtaPassword;
size_t firmwareUploadLastLoggedBytes = 0;

bool __parseTargetRotation(const String& input, float& value) {
    String trimmed = input;
    trimmed.trim();
    const char* start = trimmed.c_str();
    char* end = nullptr;

    errno = 0;
    float parsed = strtof(start, &end);
    if (start == end || *end != '\0' || errno == ERANGE || !std::isfinite(parsed)) {
        return false;
    }

    value = parsed;
    return true;
}

void __printJointCard(String* webpagePtr, std::string name) {
    *webpagePtr += "<div class=\"jointCard\">";
    *webpagePtr += "<h2>Joint ";
    *webpagePtr += (String)getJointNumber(jointGetDirPin(name));
    *webpagePtr += "</h2>";
    *webpagePtr += "<p><span>Step pin:</span><span class=\"jointValue\">";
    *webpagePtr += (String)jointGetStepPin(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Dir pin:</span><span class="jointValue">)rawliteral";
    *webpagePtr += (String)jointGetDirPin(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Rotation type:</span><span class="jointValue">)rawliteral";
    if (jointGetRotationType(name)) {*webpagePtr += "Degrees";} else {*webpagePtr += "Radians";}
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Rotation:</span><span class="jointValue rotation" data-joint=)rawliteral";
    *webpagePtr += name.c_str();
    *webpagePtr += R"rawliteral(>)rawliteral";
    *webpagePtr += (String)jointGetRotation(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Step position:</span><span class="jointValue position" data-joint=)rawliteral";
    *webpagePtr += name.c_str();
    *webpagePtr += R"rawliteral(>)rawliteral";
    *webpagePtr += (String)jointGetPosition(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Target rotation:</span><input class="jointValue" id=")rawliteral";
    *webpagePtr += (String)name.c_str();
    *webpagePtr += R"rawliteral(TargetRotation" name=")rawliteral";
    *webpagePtr += (String)name.c_str();
    *webpagePtr += R"rawliteral(TargetRotation" type="number" step="any" required placeholder="Target Rotation"
                    onblur="updateTargetRotations(); this.timer = setTimeout(() => updateTargetRotations(), 3000)"
                    onfocus="clearTimeout(this.timer)"
                    onkeydown="if(event.key === 'Enter') {clearTimeout(this.timer); updateTargetRotations();
                    this.timer = setTimeout(() => updateTargetRotations(), 3000)}" value=")rawliteral";
    *webpagePtr += (String)jointGetTargetRotation(name);
    *webpagePtr += R"rawliteral("></p>
                    <p><span>Total steps:</span><span class="jointValue">)rawliteral";
    *webpagePtr += (String)jointGetTotalStep(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Deadband:</span><span class="jointValue">)rawliteral";
    *webpagePtr += (String)jointGetDeadband(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p><span>Max stepping:</span><span class="jointValue">)rawliteral";
    *webpagePtr += (String)jointGetMaxStepping(name);
    *webpagePtr += "</span></p></div>";
}

const int serialBufferSize = 100;
String serialBuffer[serialBufferSize];
int serialBufferFilled = 0;

void oscWebSerial(String message) {
    if (serialBufferFilled == serialBufferSize) {
        for (int i = 0; i < (serialBufferSize - 1); i++) {
            serialBuffer[i] = serialBuffer[i+1];
        }
        serialBuffer[serialBufferSize - 1] = message;
    } else{
        serialBuffer[serialBufferFilled] = message;
        serialBufferFilled += 1;
    }
}

void combinedSerial(String message, bool printLine) {
    oscWebSerial(message);
    if (printLine) {
        Serial.println(message);
    } else {
        Serial.print(message);
    }
}

String __escapeHtml(const String& value) {
    String escaped;
    escaped.reserve(value.length());

    for (size_t i = 0; i < value.length(); ++i) {
        switch (value[i]) {
            case '&': escaped += "&amp;"; break;
            case '<': escaped += "&lt;"; break;
            case '>': escaped += "&gt;"; break;
            case '"': escaped += "&quot;"; break;
            case '\'': escaped += "&#39;"; break;
            default: escaped += value[i];
        }
    }
    return escaped;
}

void __printSerialMonitor(String* webpagePtr) {
    *webpagePtr += "<div id=\"serialText\">";
    for (int i = 0; i < serialBufferFilled; i++) {
        *webpagePtr += "<p class=\"serialLine\">";
        *webpagePtr += __escapeHtml(serialBuffer[i]);
        *webpagePtr += "</p>";
    }
    *webpagePtr += "</div>";
}

void __handleRoot() {
    String webpage = R"rawliteral(
        <!DOCTYPE html>
        <html>
        <head>
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>Octo Stepper Controller</title>)rawliteral";
            webpage += style;
            webpage += script;
            webpage += R"rawliteral(
        </head>
        <body>
            <div id="titleBox">
                <h1><a href="http://osc.local">Octo Stepper Controller</a></h1>
                <p><i>version a1.0.6</i></p>
            </div>
            <div id="sideTitleBox">
                <p><i>serial options</i></p>
                <div id="serialButtonParent">
                    <p><button type="button" class="serialButton" onclick="pingSerial()">Ping</button></p>
                    <p><button type="button" class="serialButton" onclick="chooseOtaBin()">Choose OTA bin</button></p>
                    <p><button type="button" class="serialButton" id="flashOtaButton" onclick="flashOta()" disabled>Flash OTA</button></p>
                    <input type="file" id="otaBin" accept=".bin,application/octet-stream" hidden onchange="otaBinSelected()">
                    <p><button class="serialButton">Upload gcode</button></p>
                </div>
            </div>

            <div id="jointsBox">
                <p><i>joint settings</i></p>
                <form id="jointCardsForm" action="/submit" method="POST">
                    )rawliteral";
                    __printJointCard(&webpage, "joint1");
                    __printJointCard(&webpage, "joint2");
                    __printJointCard(&webpage, "joint3");
                    __printJointCard(&webpage, "joint4");
                    __printJointCard(&webpage, "joint5");
                    __printJointCard(&webpage, "joint6");
                    __printJointCard(&webpage, "joint7");
                    __printJointCard(&webpage, "joint8");
                        
                    webpage += R"rawliteral(
                </form>
            </div>

            <div id="serialMonitor">
                <p><i>serial monitor</i></p>)rawliteral";
                __printSerialMonitor(&webpage);
                webpage += R"rawliteral(
            </div>

            <div id="quickActions">
                <p><i>quick actions</i></p>
            </div>

            <div id="terminalMonitor">
                <p><i>terminal monitor</i></p>
            </div>

            <div id="terminal">

            </div>

            <div id="footer">
                <p><i><a href=https://github.com/BenLPC/octo-stepper-control>octo-stepper-control</a> made by <a href=https://github.com/BenLPC>BenLPC</a>.<i></p>
            </div>
        </body>
        </html>
    )rawliteral";

    server.send(200, "text/html", webpage);
}

void __handleStatus() {
    const char* names[] = {
        "joint1", "joint2", "joint3", "joint4",
        "joint5", "joint6", "joint7", "joint8"
    };

    String json = "{\"joints\":[";
    for (int i = 0; i < 8; ++i) {
        if (i > 0) json += ",";

        json += "{\"name\":\"";
        json += names[i];
        json += "\",\"rotation\":";
        json += String(jointGetRotation(names[i]), 2);
        json += ",\"position\":";
        json += String(jointGetPosition(names[i]));
        json += "}";
    }
    json += "]}";

    server.send(200, "application/json", json);
}

String __escapeJson(const String& value) {
    String escaped;
    escaped.reserve(value.length());

    for (size_t i = 0; i < value.length(); ++i) {
        switch (value[i]) {
            case '"': escaped += "\\\""; break;
            case '\\': escaped += "\\\\"; break;
            case '\b': escaped += "\\b"; break;
            case '\f': escaped += "\\f"; break;
            case '\n': escaped += "\\n"; break;
            case '\r': escaped += "\\r"; break;
            case '\t': escaped += "\\t"; break;
            default:
                if ((unsigned char)value[i] < 0x20) {
                    char hex[7];
                    snprintf(hex, sizeof(hex), "\\u%04x", (unsigned char)value[i]);
                    escaped += hex;
                } else {
                    escaped += value[i];
                }
        }
    }
    return escaped;
}

void __handleSerial() {
    String json = "{\"lines\":[";
    for (int i = 0; i < serialBufferFilled; ++i) {
        if (i > 0) json += ",";
        json += "\"";
        json += __escapeJson(serialBuffer[i]);
        json += "\"";
    }
    json += "]}";

    server.send(200, "application/json", json);
}

void __handlePing() {
    oscWebSerial("Pong!");
    server.send(200, "text/plain", "Pong!");
}

void __handleSerialMessage() {
    if (!server.hasArg("message")) {
        server.send(400, "text/plain", "Missing serial message.");
        return;
    }

    String message = server.arg("message");
    if (message.isEmpty() || message.length() > 256) {
        server.send(400, "text/plain", "Serial message must be 1 to 256 characters.");
        return;
    }

    oscWebSerial(message);
    server.send(200, "text/plain", "Logged.");
}

void __handleFirmwareUpload() {
    HTTPUpload& upload = server.upload();

    if (upload.status == UPLOAD_FILE_START) {
        firmwareUploadFailed = false;
        firmwareUploadSucceeded = false;
        firmwareUploadError = "";
        firmwareUploadLastLoggedBytes = 0;

        if (!server.authenticate("ota", firmwareOtaPassword.c_str())) {
            firmwareUploadFailed = true;
            firmwareUploadError = "OTA authentication required.";
            return;
        }

        String filename = upload.filename;
        filename.toLowerCase();
        if (!filename.endsWith(".bin")) {
            firmwareUploadFailed = true;
            firmwareUploadError = "Choose a firmware .bin file.";
            return;
        }

        oscWebSerial("OTA upload started: " + upload.filename);

        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
            firmwareUploadFailed = true;
            firmwareUploadError = "Could not start firmware update.";
        }
    } else if (upload.status == UPLOAD_FILE_WRITE && !firmwareUploadFailed) {
        const size_t uploadedBytes = upload.totalSize + upload.currentSize;
        if (uploadedBytes - firmwareUploadLastLoggedBytes >= 64 * 1024) {
            firmwareUploadLastLoggedBytes = uploadedBytes;
            oscWebSerial("OTA upload received " + String(uploadedBytes) + " bytes");
        }

        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
            firmwareUploadFailed = true;
            firmwareUploadError = "Could not write firmware image.";
            Update.abort();
        }
    } else if (upload.status == UPLOAD_FILE_END && !firmwareUploadFailed) {
        if (Update.end(true)) {
            firmwareUploadSucceeded = true;
            oscWebSerial("Firmware upload complete: " + String(upload.totalSize) + " bytes. Restarting...");
        } else {
            firmwareUploadFailed = true;
            firmwareUploadError = "Firmware image is invalid or does not fit.";
            Update.abort();
        }
    }
}

void __handleSubmit() {
    const char* names[] = {
        "joint1", "joint2", "joint3", "joint4",
        "joint5", "joint6", "joint7", "joint8"
    };
    float targetRotations[8] = {};
    bool hasTargetRotation[8] = {};
    bool receivedArg = false;

    for (int i = 0; i < 8; ++i) {
        const char* name = names[i];
        String argName = String(name) + "TargetRotation";
        if (server.hasArg(argName)) {
            receivedArg = true;
            hasTargetRotation[i] = true;
            if (!__parseTargetRotation(server.arg(argName), targetRotations[i])) {
                server.send(400, "text/plain", "Invalid numeric value for " + argName);
                return;
            }
        }
    }

    if (!receivedArg) {
        server.send(400, "text/plain", "No message!");
        return;
    }

    for (int i = 0; i < 8; ++i) {
        if (hasTargetRotation[i] && targetRotations[i] != jointGetTargetRotation(names[i])) {
            jointSetTargetRotation(names[i], targetRotations[i]);
            String argName = String(names[i]) + "TargetRotation";
            combinedSerial("Received: " + argName + " = " + jointGetTargetRotation(names[i]), 1);
        }
    }

    server.sendHeader("Location", "/");
    server.send(303);
}

int initialiseWebServer(const char* ssid, const char* password, const char* OTAhostname, const char* OTApassword) {
    try {
        firmwareOtaPassword = OTApassword ? OTApassword : "";
        WiFi.mode(WIFI_STA);
        WiFi.setAutoReconnect(true);
        WiFi.begin(ssid, password);
        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            combinedSerial(".");
        }

        ArduinoOTA.setHostname(OTAhostname);
        ArduinoOTA.setPassword(OTApassword);
        ArduinoOTA.begin();

        IPAddress IP = WiFi.localIP();
        combinedSerial("IP address: http://" + IP.toString(), 1);

        if(!MDNS.begin("osc")) {
            combinedSerial("Error in MDNS responder! Use IP only.");
        } else {
            MDNS.addService("_http", "_tcp", 80);
            combinedSerial("MDNS address: http://osc.local");
        }

        server.on("/", HTTP_GET, __handleRoot);
        server.on("/status", HTTP_GET, __handleStatus);
        server.on("/serial", HTTP_GET, __handleSerial);
        server.on("/ping", HTTP_POST, __handlePing);
        server.on("/serial-message", HTTP_POST, __handleSerialMessage);
        server.on("/update", HTTP_POST, []() {
            if (!server.authenticate("ota", firmwareOtaPassword.c_str())) {
                oscWebSerial("OTA upload rejected: authentication failed.");
                server.requestAuthentication();
                return;
            }

            if (!firmwareUploadSucceeded) {
                const String error = firmwareUploadFailed
                    ? firmwareUploadError
                    : "Firmware upload did not complete.";
                oscWebSerial(error);
                server.send(400, "text/plain", error);
                return;
            }

            server.send(200, "text/plain", "Firmware uploaded. Device restarting...");
            delay(500);
            ESP.restart();
        }, __handleFirmwareUpload);
        server.on("/submit", HTTP_POST, __handleSubmit);

        server.begin();
        return 1;
    }
    catch (...) {
        return 0;
    }
}

void handleWebServer() {
    server.handleClient();
    ArduinoOTA.handle();
}