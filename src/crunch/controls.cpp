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
#include "pros/misc.h"

using namespace pros;

// Update drivetrain motor voltage according to joystick values
void updateDrivetrain(int rotation, int lateral){
    leftMotors.move(lateral + rotation);
    rightMotors.move(lateral - rotation);
}

// This is a test layout for the lift
bool loweringLift = false, lowerLiftFlag = false;
void updateLift(){
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_RIGHT)){
        lowerLiftFlag = true;
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){
        usingLift = true;
        // Raise lift
        lift.move(127);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){
        usingLift = true;
        // Lower lift if not all the way lowered
        if (liftLimit.get_value()==1){
            lift.brake();
        } else {
            lift.move(-127);
        }
    } else if (usingLift){
        // Stop lift if nothing is pressed
        if (!loweringLift){
            lift.brake();
        }
        if (liftLimit.get_value() == 1){
            lift.brake();
            loweringLift = false;
        }
    }

    if (lowerLiftFlag){
        // Lower lift fully with one press
        if (liftLimit.get_value()==1){
            lift.brake();
            loweringLift = false;
            lift.set_zero_position_all(0); // reset lift position to correct drift
            usingLift = false; // turn on lift_controller
            liftPosition = 100; // raise lift to collect pins easier
            lowerLiftFlag = false;
        } else {
            lift.move(-127);
            loweringLift = true;
        }
    }
}

void updateClaw(){
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
        clawInUse = true;
        openClaw = false;
        claw.move(127);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
        clawInUse = true;
        openClaw = true;
        claw.move(-40);
    } else if (openClaw == false) {
        claw.brake();
    } else {
        clawInUse = false;
    }
}

void updateRoller(){
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
        roller.move(55);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_B)){
        roller.move(-55);
    } else {
        roller.brake();
    }
}