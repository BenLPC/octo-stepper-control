//defaults for ROTATIONTYPE, TOTALSTEP, STEPPOSITION, MINROTATION, MAXROTATION. Used if .init() function isn't called.
#define DFLT_ROTATIONTYPE 1 //1 = degrees, 0 = radians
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