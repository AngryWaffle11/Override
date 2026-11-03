#include "main.h"
#include "munch/vars.hpp"
#include "munch/gui.hpp"
#include "munch/controls.hpp"
#include "munch/odometry.hpp"
#include "munch/computer.hpp"
#include "munch/autonomous.hpp"
#include "munch/data_recorder.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/motors.h"

using namespace pros;


/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	Task TASKUPDATEBRAIN(taskUpdateBrain);
	Task TASKUPDATECONTROLLER(taskUpdateController);

	// Set lift to hold
	lift.set_brake_mode(MotorBrake::hold);
	lift.set_zero_position(0);

	// Calibrate imu
	imu.reset(true);
	imu.set_pitch(0);

	// Set drivetrain to hold
	leftMotors.set_brake_mode(MotorBrake::hold);
	leftMotors.set_zero_position_all(0);
	rightMotors.set_brake_mode(MotorBrake::hold);
	rightMotors.set_zero_position_all(0);

	// Set encoder zeros
	initialize_odom();
}

void disabled() {
	// This loop should end automatically when the competition switch
	// is changed to a different state
}

/** xcment System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

void autonomous() {

	driveFor(10, 127, 999999);

	pros::delay(99999999);

	pros::delay(3000);

	runFarsideAuto();
	
	pros::delay(99999999);

	leftMotors.move(127);
	rightMotors.move(127);
	pros::delay(500);
	rightMotors.move(-60);
	leftMotors.move(-60);
	pros::delay(410);
	

	leftMotors.move(-25);
	rightMotors.move(25);
	pros::delay(1150);

	lift.move(100);
	pros::delay(200);

	pros::delay(400);
	leftMotors.move(-80);
	rightMotors.move(-80);
	pros::delay(400);

	
	leftMotors.move(-60);
	rightMotors.move(-60);
	pros::delay(400);

	lift.move(-115);
	pros::delay(800);

	pros::delay(200);
//	claw.toggle();
	pros::delay(200);

	lift.move(127);
	pros::delay(200);	

	leftMotors.move(-100);
	rightMotors.move(-100);
	pros::delay(400);

	
	
	
	leftMotors.brake();
	rightMotors.brake();
}

void opcontrol() {


	// All operator controls go here
	while (true) {
		if (!recording){
			// Arcade control scheme
			int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
			int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
			
			updateDrivetrain(turn, dir);

			updateLift();
			updateClaw();
			updateRoller();
			// Update robot control functions
			updateOdometry();
		}
		
		pros::delay(20);                               // Run for 20 ms then update
	}
}