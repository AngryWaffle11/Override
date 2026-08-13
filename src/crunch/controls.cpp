/**
 * @file controls.cpp
 * @author Logan Glover loganglover11@outlook.com
 * @brief This contains all logic that is used to allow the driver to control the robot
 * @version 0.1
 * @date 2026-08-12
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "munch/vars.hpp"

using namespace pros;

// Update drivetrain motor voltage according to joystick values
void updateDrivetrain(int rotation, int lateral){
    leftMotors.move(lateral + rotation);
    rightMotors.move(lateral - rotation);
}