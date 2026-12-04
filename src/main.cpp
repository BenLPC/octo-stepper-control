#include <Arduino.h>
#include <osc_lib.hpp>
#include "private/credentials.hpp"

//defaults for ROTATIONTYPE, TOTALSTEP, STEPPOSITION, MINROTATION, MAXROTATION. Used if .init() function isn't called.
#define DFLT_ROTATIONTYPE 1
#define DFLT_TOTALSTEP 200
#define DFLT_STEPPOSITION 0
#define DFLT_TARGETROTATION 0
#define DFLT_MINROTATION 0.00
#define DFLT_MAXROTATION 360.00
#define DFLT_DEADBAND 5
#define DFLT_STARTINGROTATION 0
#define DFLT_MAXSTEPPING 10

//motor 1 pins
#define joint1_pinDir 15
#define joint1_pinStep 2
//motor 2 pins
#define joint2_pinDir 4
#define joint2_pinStep 5
//motor 3 pins
#define joint3_pinDir 18
#define joint3_pinStep 19
//motor 4 pins
#define joint4_pinDir 21
#define joint4_pinStep 22
//motor 5 pins
#define joint5_pinDir 23
#define joint5_pinStep 13
//motor 6 pins
#define joint6_pinDir 14
#define joint6_pinStep 27
//motor 7 pins
#define joint7_pinDir 26 //undefined as of now, controller box only has six controllers atm
#define joint7_pinStep 25
//motor 8 pins
#define joint8_pinDir 33
#define joint8_pinStep 32

WiFiServer server(80);

void setup() {  //Arduino setup.
  Serial.begin(9600);
  Serial1.begin(11520);

  initialiseServer(server, ssid, password);
  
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
  handleWiFiServer(server);
  
  usePotRotations();
  jointSetTargetRotation("joint7",joint7Pos);
  jointSetTargetRotation("joint8",joint8Pos);
  turnAllMotors();
  joint7Pos += 90;
  joint8Pos += 90;
}