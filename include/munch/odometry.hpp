#pragma once

#include "munch/vars.hpp"

void initialize_odom();
double getDriveDistance();
void setPosition(float x, float y, float theta);
void changeTrackingCenter(Position newCenter);