/**
 * @file vars.hpp
 * @author Logan Glover loganglover11@outlook.com
 * @brief declare all public variables and storage containers here.
 * @version 0.1
 * @date 2026-08-12
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#include "main.h" // IWYU pragma: keep
#include "pros/ai_vision.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"
#include "pros/optical.hpp"
#include "pros/rotation.hpp"

// Global definitions
struct Position {
    float x;
    float y;
    float theta;
};
struct Pid_Tuning {
    float kp;
    float ki;
    float kd;
    float slew; // slew is an acceleration cap
};

// Define the controller
inline pros::Controller master(CONTROLLER_MASTER);

// Define the drivetrain motors
inline pros::MotorGroup leftMotors({-1, -2, -3});
inline pros::MotorGroup rightMotors({10, 9, 8});
// Define imu
inline pros::Imu imu(13);
// Define variables related to the drivetrain specs
// TODO - change this to a real value later
inline float trackWidth = 12;

// Define subsystem motors
inline pros::MotorGroup lift({4, -7});
inline pros::Motor claw(5);
inline pros::Motor roller(6);

// Define Odometers
inline pros::Rotation verticalPod(-11);
inline pros::Rotation horizontalPod(-12);

// Define v5 sensors
inline pros::Distance clawProx(15);
inline pros::Optical toggle(16);

// Define 3 wire sensors
inline pros::adi::Button liftLimit('a');

// Define variables related to vision sensor
inline pros::AIVision clawCam(14);

// Define globals used in odometry
inline Position global = {0, 0, 0};

// Define colors used for the gui
inline lv_color_t CHERRY_PINK = lv_color_hex(0xFFB7C5);
inline lv_color_t IRON = lv_color_hex(0x48494B);
// Other variables used for the gui
inline short updateDelay = 50; // this is how many milliseconds until next gui update

// Define variables used for control tasks
inline float liftPosition = 0;
inline float liftPositions[] = {450, 1080, 1640, 2223, 2654, 3050};
inline short liftSpeed = 127; // controls the automated lift control speeds
inline bool usingLift = true; // is active when the lift is resetting

// Define misc globals
inline bool driverControl = false; // ends auton related tasks
inline short autonIndex = -1; // this is the index of the currently selected autonomous