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
#include "munch/computer.hpp"
#include "munch/odometry.hpp"
#include "pros/misc.h"

using namespace pros;

// Update drivetrain motor voltage according to joystick values
void updateDrivetrain(int rotation, int lateral){
    // cubic drive curve equation is: y= x^3/127^2
    float rotationPower = pow(rotation, 3)/16129;
    // This adds another drivecurve that scales the power to a max velocity
    inputVelocity = 70 * (rotationPower/127);

    leftMotors.move(lateral + inputVelocity); //pow(lateral + rotation, 3)/ 16129);
    rightMotors.move(lateral - inputVelocity); //pow(lateral - rotation, 3)/ 16129);
}

// These are the controls for the composite lift
bool loweringLift = false, lowerLiftFlag = false;
bool manualControls = false;
void updateLift(){
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)){
        manualControls = !manualControls;
        // turn off wrist control for automatic lift macros
        wristControllerActive = manualControls;
    } else if (flipFlag){
        if (!manualControls){
            usingLift = false; // activate lift pid
            // This blocks all other lift controls
            if (armHeight == 1){
                setLiftPos(3);
            } else if (armHeight == 0){
                setLiftPos(1);
            }
            armHeight = !armHeight; // move the arm to the opposite position
        }
    }else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)){ // Raise lift
        usingLift = true;
        lift.move(127);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)){ // Lower lift
        usingLift = true;
        // Lower lift if not all the way lowered
        if (liftLimit.get_value()==1){
            lift.brake();
            lift.set_zero_position(0);
        } else {
            lift.move(-100);
        }
    } else if (lift.get_position() < 300){ // if the lift is below a certian height
        // Pass controls to macro if nothing is pressed
        usingLift = false;
        liftPosition = 220; // loader height
    } else{
        // Stop lift if nothing is pressed
        if (!loweringLift){
            lift.brake();
        }
        // Prevent all movement if the lower limit switch is pressed
        if (liftLimit.get_value() == 1){
            lift.brake();
            loweringLift = false;
        }
    }

    // Cotrol 2 bar
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y) && !manualControls){
        armHeight = !armHeight;
    } else if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)){
        armSide = !armSide;
    }

    if (lowerLiftFlag){
        // Lower lift fully with one press
        if (liftLimit.get_value()==1){
            lift.brake();
            loweringLift = false;
            lift.set_zero_position_all(0); // reset lift position to correct drift
            usingLift = false; // turn on lift_controller
            liftPosition = 175; // raise lift to collect pins easier
            lowerLiftFlag = false;
        } else {
            lift.move(-127);
            loweringLift = true;
        }
    }
}

void updateClaw(){
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L1)){
        claw.toggle();
    }
    if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_L2)){
        wrist.toggle();
    }
}

// void updateClaw(){
//     if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)){
//         clawInUse = true;
//         openClaw = false;
//         claw.move(127);
//     } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
//         clawInUse = true;
//         openClaw = true;
//         claw.move(-40);
//     } else if (openClaw == false) {
//         claw.brake();
//     } else {
//         clawInUse = false;
//     }
// }

void updateRoller(){
    if (master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
        roller.move(127);
        changeTrackingCenter(rearClaw);
    } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_RIGHT)){
        roller.move(-127);
        changeTrackingCenter(frontClaw);
    } else {
        roller.brake();
        // if (SKILLS){
        //     togglePosition = -515;
        // } else {
        //     roller.brake();
        // }
    }
}