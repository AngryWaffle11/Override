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

#include "main.h" // IWYU pragma: keep
#include "pros/misc.h"
#include "pros/misc.hpp"

// define the controller
inline pros::Controller master(CONTROLLER_MASTER);

// define the drivetrain motors
inline pros::MotorGroup leftMotors({-10, -9, -8});
inline pros::MotorGroup rightMotors({20, 19, 18});