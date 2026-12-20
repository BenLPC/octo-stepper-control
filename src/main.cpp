#include <Arduino.h>
#include <osc_lib.hpp>
#include "private/credentials.hpp"
#include "defaults.hpp"


void setup() {  //Arduino setup.
  Serial.begin(9600);
  Serial1.begin(11520);

  initialiseWebServer(ssid, password);
  
  jointInit("joint1", 1, joint1_pinStep, joint1_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint2", 2, joint2_pinStep, joint2_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint3", 3, joint3_pinStep, joint3_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint4", 4, joint4_pinStep, joint4_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint5", 5, joint5_pinStep, joint5_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint6", 6, joint6_pinStep, joint6_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint7", 7, joint7_pinStep, joint7_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
  jointInit("joint8", 8, joint8_pinStep, joint8_pinDir, DFLT_TOTALSTEP, DFLT_STARTINGROTATION, DFLT_MINROTATION, DFLT_MAXROTATION, DFLT_ROTATIONTYPE, DFLT_DEADBAND, DFLT_MAXSTEPPING);
}

int joint7Pos = 0;
int joint8Pos = 0;

void loop() {  //Arduino loop.
  handleWebServer();
  
  usePotRotations();
  jointSetTargetRotation("joint7",joint7Pos);
  jointSetTargetRotation("joint8",joint8Pos);
  turnAllMotors();
  joint7Pos += 90;
  joint8Pos += 90;
}