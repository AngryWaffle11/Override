#pragma once

void lowerLift();
void setLiftPos(short position);
void updateHeading(float setPoint, int timeout, bool visionGuidance = false);
void moveToPoint(float setx, float sety);
void driveFor(float setpoint, int maxSpeed, int timeout);
float controlLift(float setPoint);
float updateVisionGuidance(float setPoint);