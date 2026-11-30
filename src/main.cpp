#include "main.h"
#include "munch/vars.hpp"
#include "munch/gui.hpp"
#include "munch/controls.hpp"
#include "munch/odometry.hpp"
#include "munch/autonomous.hpp"
#include "munch/data_recorder.hpp"
#include "munch/task_manager.hpp"
#include "pros/abstract_motor.hpp"

using namespace pros;


/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	/* These tasks are separate from task manager because
	they freeze up if another task interferes with the display.
	Task manager can be disabled to troubleshoot without removing
	the robot's ui. */
	Task TASKUPDATEBRAIN(taskUpdateBrain); // <--
	Task TASKUPDATECONTROLLER(taskUpdateController); // <--

	// Set lift to hold
	lift.set_brake_mode(MotorBrake::hold);
	lift.set_zero_position(0);

	// Calibrate imu
	imu.reset(true);
	imu.set_pitch(0);


	// Set encoder zeros
	initialize_odom();
	lift.set_zero_position_all(0);

	// Initialize aivision sensor
	clawCam.enable_detection_types(AivisionModeType::objects);
	clawCam.set_color(yellow_pin);
	clawCam.set_color(red_pin);
	clawCam.set_color(blue_pin);

	// Start task manager
	start_task_manager();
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
void competition_initialize() {
	// enable any macros as per code
	// This is done so that they only activate in a real match
	if (autonIndex == 2){
		// This flips the toggle perfectly for skills
		enableSkillsMacro = true;
	}
}

void autonomous() {
	if (autonIndex == -1){
		// This slot is for testing functions for auton
	} else if (autonIndex == 0){
		runFarsideAuto();
	} else if (autonIndex == 1){
		runSkillsAuto();
	} else if (autonIndex == 2){
		pros::delay(2000);
		newSkills();
	}
}

void opcontrol() {
	// Perform macro check before the start
	if (enableSkillsMacro){
		
	}

	// Yeild control to the driver
	driverControl = true;
	usingLift = true;

	// All operator controls go here
	while (false) {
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