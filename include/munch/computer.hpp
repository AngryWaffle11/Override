#pragma once

void lowerLift();
void setLiftPos(short position);
void updateHeading(float setPoint, int timeout);
void moveToPoint(float setx, float sety);
void driveFor(float setpoint, int maxSpeed, int timeout);
float controlLift(float setPoint);
float updateVisionGuidance(float setPoint);