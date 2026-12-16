#pragma once

#include "main.h" // IWYU pragma: keep

void lowerLift();
void setLiftPos(short position);
void updateHeading(float setPoint, int timeout, const char * comment = "No task specified", bool instantTimeout = false);
void turnToPoint(float x, float y, int timeout, const char * comment = "No task specified", bool instantTimeout = false);
void moveToPoint(float x, float y, int timeout, const char * comment = "No task specified", bool instantTimeout = false);
void moveToPoint(float setx, float sety);
void driveFor(float setpoint, int maxSpeed, int timeout, const char * comment = "No task specified", float addToExitRange = 0.0, bool instantTimeout = false);
float controlLift(float setPoint);
float controlArm(float setPoint);
float controlRoller(float setPoint);
int controlAngularVelocity();
float updateVisionGuidance(float setPoint);