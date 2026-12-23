#include <Arduino.h>
#include <osc_lib.hpp>
#include "private/credentials.hpp"

void setup() {  //Arduino setup.
  Serial.begin(115200); //9600 is necessary when using osc-remote

  // Initialise web page with wifi station config
  initialiseWebServer(ssid, password, OTAhostname, OTApassword);
  
  // Initialise motors with defaults.hpp values
  jointDefaultInit("joint1");
  jointDefaultInit("joint2");
  jointDefaultInit("joint3");
  jointDefaultInit("joint4");
  jointDefaultInit("joint5");
  jointDefaultInit("joint6");
  jointDefaultInit("joint7");
  jointDefaultInit("joint8");
}

void loop() {  //Arduino loop.
  // Handle HTTP requests.
  handleWebServer();

  // Use pot remote to create target rotations if present, otherwise does nothing.
  usePotRotations();

  // Send PWM signals for motors to approach target rotations.
  turnAllMotors();
}