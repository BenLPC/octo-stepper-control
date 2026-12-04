#include <Arduino.h>
#include <WiFi.h>
#include <osc_joint.hpp>

int initialiseServer(WiFiServer& server, const char* ssid, const char* password) {
    try {
        WiFi.mode(WIFI_STA);
        WiFi.setAutoReconnect(true);
        WiFi.begin(ssid, password);
        while (WiFi.status() != WL_CONNECTED) {
            delay(500);
            Serial.print(".");
        }

        IPAddress IP = WiFi.localIP();
        Serial.print("IP: ");
        Serial.println(IP);

        server.begin();
        return 1;
    }
    catch (...) {
        return 0;
    }
}

const long timeoutTime = 2000;

int handleWiFiServer(WiFiServer& server) {
    try {
        WiFiClient client = server.available();
        
        if (client) {
            Serial.println("New client.");
            String currentLine = "";
            String header = "";
            unsigned long previousTime = millis();
            while (client.connected() && millis() - previousTime <= timeoutTime) {
                if (client.available()) {
                    char c = client.read();
                    Serial.write(c);
                    header += c;
                    if (header == "[[") {
                        //new settings
                    }
                    if (c == '\n') {
                        if (currentLine.length() == 0) {
                            client.println("HTTP/1.1 200 OK");
                            client.println("Content-Type: text/html; charset=utf-8");
                            client.println("Connection: close");
                            client.println();

                            client.println("<!DOCTYPE html><html>");
                            client.println("<head><title>Octo Stepper Controller</title></head>");
                            client.println("<body><h1>Octo Stepper Controller</h1>");
                            client.println("<p>StepPin, DirPin, RotationType, Rotation, StepPosition, ");
                            client.println("TargetRotation, Total Step, Deadband, MaxStepping</p>");
                            
                            client.println("<h2>Joint 1 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint1"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint1"));
                            client.print(", ");
                            if (jointGetRotationType("joint1")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint1"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint1"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint1"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint1"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint1"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint1"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 2 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint2"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint2"));
                            client.print(", ");
                            if (jointGetRotationType("joint2")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint2"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint2"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint2"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint2"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint2"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint2"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 3 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint3"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint3"));
                            client.print(", ");
                            if (jointGetRotationType("joint3")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint3"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint3"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint3"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint3"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint3"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint3"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 4 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint4"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint4"));
                            client.print(", ");
                            if (jointGetRotationType("joint4")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint4"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint4"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint4"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint4"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint4"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint4"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 5 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint5"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint5"));
                            client.print(", ");
                            if (jointGetRotationType("joint5")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint5"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint5"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint5"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint5"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint5"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint5"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 6 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint6"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint6"));
                            client.print(", ");
                            if (jointGetRotationType("joint6")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint6"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint6"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint6"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint6"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint6"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint6"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 7 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint7"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint7"));
                            client.print(", ");
                            if (jointGetRotationType("joint7")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint7"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint7"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint7"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint7"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint7"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint7"));
                            client.println("</p>");
                            
                            client.println("<h2>Joint 8 settings:</h2>");
                            client.print("<p>");
                            client.print(jointGetStepPin("joint8"));
                            client.print(", ");
                            client.print(jointGetDirPin("joint8"));
                            client.print(", ");
                            if (jointGetRotationType("joint8")) {client.print("Degrees");} else {client.print("Radians");}
                            client.print(", ");
                            client.print(jointGetRotation("joint8"), 2);
                            client.print(", ");
                            client.print(jointGetStepPin("joint8"));
                            client.print(", ");
                            client.print(jointGetTargetRotation("joint8"), 2);
                            client.print(", ");
                            client.print(jointGetTotalStep("joint8"));
                            client.print(", ");
                            client.print(jointGetDeadband("joint8"), 2);
                            client.print(", ");
                            client.print(jointGetMaxStepping("joint8"));
                            client.println("</p>");

                            client.println("</body></html>");
                            client.println();
                            break;
                        } else {
                            currentLine = "";
                        }
                    } else if (c != '\r') {
                        currentLine += c;
                    }
                }
            }
            header = "";
            client.stop();
            Serial.println("Client disconnected");
            Serial.println();
        }
    return 1;
    }
    catch (...) {
        return 0;
    }
}