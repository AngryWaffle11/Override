#pragma once

void lowerLift();
void setLiftPos(short position);
void updateHeading(float setPoint, int timeout, bool instantTimeout = false, bool visionGuidance = false);
void moveToPoint(float setx, float sety);
void driveFor(float setpoint, int maxSpeed, int timeout, float addToExitRange = 0.0, bool instantTimeout = false);
float controlLift(float setPoint);
float controlRoller(float setPoint);
int controlAngularVelocity();
float updateVisionGuidance(float setPoint);