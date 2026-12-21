#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <osc_joint.hpp>
#include <osc_rotation.hpp>
#include <ESPmDNS.h>
#include <string>
#include "style.hpp"

WebServer server(80);
String received = "";

void __printJointCard(String* webpagePtr, std::string name) {
    *webpagePtr += "<div class=\"jointCard\">";
    *webpagePtr += "<h2>Joint ";
    *webpagePtr += (String)getJointNumber(jointGetDirPin(name));
    *webpagePtr += "</h2>";
    *webpagePtr += "<p>Step pin: ";
    *webpagePtr += (String)jointGetStepPin(name);
    *webpagePtr += R"rawliteral(</p>
                    <p>Dir pin: )rawliteral";
    *webpagePtr += (String)jointGetDirPin(name);
    *webpagePtr += R"rawliteral(</p>
                    <p>Rotation type: )rawliteral";
    if (jointGetRotationType(name)) {*webpagePtr += "Degrees";} else {*webpagePtr += "Radians";}
    *webpagePtr += R"rawliteral(</p>
                    <p>Rotation: <span class="rotation" data-joint=)rawliteral";
    *webpagePtr += name.c_str();
    *webpagePtr += R"rawliteral(>)rawliteral";
    *webpagePtr += (String)jointGetRotation(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p>Step position: <span class="position" data-joint=)rawliteral";
    *webpagePtr += name.c_str();
    *webpagePtr += R"rawliteral(>)rawliteral";
    *webpagePtr += (String)jointGetPosition(name);
    *webpagePtr += R"rawliteral(</span></p>
                    <p>Target rotation: <input type="text" id=")rawliteral";
    *webpagePtr += (String)name.c_str();
    *webpagePtr += R"rawliteral(TargetRotation" name=")rawliteral";
    *webpagePtr += (String)name.c_str();
    *webpagePtr += R"rawliteral(TargetRotation" placeholder="Target Rotation"
                    onblur="updateTargetRotations(); this.timer = setTimeout(() => updateTargetRotations(), 3000)"
                    onfocus="clearTimeout(this.timer)"
                    onkeydown="if(event.key === 'Enter') {clearTimeout(this.timer); updateTargetRotations();
                    this.timer = setTimeout(() => updateTargetRotations(), 3000)}" value=")rawliteral";
    *webpagePtr += (String)jointGetTargetRotation(name);
    *webpagePtr += R"rawliteral("></p>
                    <p>Total steps: )rawliteral";
    *webpagePtr += (String)jointGetTotalStep(name);
    *webpagePtr += R"rawliteral(</p>
                    <p>Deadband: )rawliteral";
    *webpagePtr += (String)jointGetDeadband(name);
    *webpagePtr += R"rawliteral(</p>
                    <p>Max stepping: )rawliteral";
    *webpagePtr += (String)jointGetMaxStepping(name);
    *webpagePtr += "</p></div>";
}

void __handleRoot() {
    String webpage = R"rawliteral(
        <!DOCTYPE html>
        <html>
        <head>
            <meta name="viewport" content="width=device-width, initial-scale=1.0">
            <title>Octo Stepper Controller</title>)rawliteral";
            webpage += style;
            webpage += R"rawliteral(
            <script>
                async function updateTargetRotations() {
                    const message1 = document.getElementById("joint1TargetRotation").value;
                    const message2 = document.getElementById("joint2TargetRotation").value;
                    const message3 = document.getElementById("joint3TargetRotation").value;
                    const message4 = document.getElementById("joint4TargetRotation").value;
                    const message5 = document.getElementById("joint5TargetRotation").value;
                    const message6 = document.getElementById("joint6TargetRotation").value;
                    const message7 = document.getElementById("joint7TargetRotation").value;
                    const message8 = document.getElementById("joint8TargetRotation").value;

                    const response = await fetch("/submit", {
                        method: "POST",
                        headers: {
                            "Content-Type": "application/x-www-form-urlencoded"
                        },
                        body: "joint1TargetRotation=" + encodeURIComponent(message1)
                        + "&joint2TargetRotation=" + encodeURIComponent(message2)
                        + "&joint3TargetRotation=" + encodeURIComponent(message3)
                        + "&joint4TargetRotation=" + encodeURIComponent(message4)
                        + "&joint5TargetRotation=" + encodeURIComponent(message5)
                        + "&joint6TargetRotation=" + encodeURIComponent(message6)
                        + "&joint7TargetRotation=" + encodeURIComponent(message7)
                        + "&joint8TargetRotation=" + encodeURIComponent(message8)
                    });

                    if (!response.ok) {
                        console.error("Submission failed:", response.status);
                    }
                }

                async function refreshStatus() {
                    const response = await fetch("/status");
                    if (!response.ok) throw new Error(`Status request failed: ${response.status}`);

                    const { joints } = await response.json();
                    for (const joint of joints) {
                        document.querySelector(
                            `.rotation[data-joint="${joint.name}"]`
                        ).textContent = joint.rotation;

                        document.querySelector(
                            `.position[data-joint="${joint.name}"]`
                        ).textContent = joint.position;
                    }
                }

                refreshStatus();
                setInterval(refreshStatus, 1000);
            </script>
        </head>
        <body>
            <div id="titleBox">
                <h1><a href="http://osc.local">Octo Stepper Controller</a></h1>
                <p><i>version 1.0.6</i></p>
            </div>
            <div id="sideTitleBox">
                <p><i>serial options</i></p>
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
                <p><i>serial monitor</i></p>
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

void __handleSubmit() {
    if (server.hasArg("joint1TargetRotation")) {
        received = server.arg("joint1TargetRotation");

        Serial.print("Received: joint1TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint1", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    } else if (server.hasArg("joint2TargetRotation")) {
        received = server.arg("joint2TargetRotation");

        Serial.print("Received: joint2TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint2", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint3TargetRotation")) {
        received = server.arg("joint3TargetRotation");

        Serial.print("Received: joint3TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint3", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint4TargetRotation")) {
        received = server.arg("joint4TargetRotation");

        Serial.print("Received: joint4TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint4", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint5TargetRotation")) {
        received = server.arg("joint5TargetRotation");

        Serial.print("Received: joint5TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint5", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint6TargetRotation")) {
        received = server.arg("joint6TargetRotation");

        Serial.print("Received: joint6TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint6", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint7TargetRotation")) {
        received = server.arg("joint7TargetRotation");

        Serial.print("Received: joint7TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint7", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else if (server.hasArg("joint8TargetRotation")) {
        received = server.arg("joint8TargetRotation");

        Serial.print("Received: joint8TargetRotation = ");
        Serial.println(received);
        jointSetTargetRotation("joint8", received.toFloat());

        server.sendHeader("Location", "/");
        server.send(303);
    
    } else {
        server.send(400, "text/plain", "No message!");
    }
}

int initialiseWebServer(const char* ssid, const char* password) {
    try {
        WiFi.mode(WIFI_STA);
        WiFi.setAutoReconnect(true);
        WiFi.begin(ssid, password);
        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
        }

        IPAddress IP = WiFi.localIP();
        Serial.print("IP address: http://");
        Serial.println(IP);

        if(!MDNS.begin("osc")) {
            Serial.println("Error in MDNS responder! Use IP only.");
        } else {
            MDNS.addService("_http", "_tcp", 80);
            Serial.println("MDNS address: http://osc.local");
        }

        server.on("/", HTTP_GET, __handleRoot);
        server.on("/status", HTTP_GET, __handleStatus);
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
}