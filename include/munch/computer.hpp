#pragma once

#include "main.h" // IWYU pragma: keep

void homeLift();
void setLiftPos(short position);
void waitForLift(int timeout = 2000);
void waitForArm(int timeout = 2000);
void waitForClick();
void press(int voltage, int timeout);
void updateHeading(float setPoint, int maxSpeed, int timeout, const char * comment = "No task specified", bool instantTimeout = false);
void turnToPoint(float x, float y, int timeout, const char * comment = "No task specified", int direction = 1, bool instantTimeout = false);
void moveToPoint(float x, float y, int maxSpeed, int timeout, const char * comment = "No task specified", int direction = 1, int minSpeed = 0, bool instantTimeout = false);
void driveFor(float setpoint, int maxSpeed, int timeout, const char * comment = "No task specified", float addToExitRange = 0.0, bool instantTimeout = false);
float controlLift(float setPoint);
float controlArm(float setPoint);
float controlRoller(float setPoint);
float updateVisionGuidance(float setPoint);