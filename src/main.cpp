#include "main.h"
#include "munch/vars.hpp"
#include "munch/gui.hpp"
#include "munch/controls.hpp"
#include "munch/computer.hpp"
#include "munch/odometry.hpp"
#include "munch/autonomous.hpp"
#include "munch/data_recorder.hpp"
#include "munch/task_manager.hpp"
#include "pros/abstract_motor.hpp"
#include "pros/misc.h"

using namespace pros;

		float num;
		int index = 1;
		float setDistance = 45;
int tuningTask(){
	while (true){
		num = 0;
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)) num += 0.1;
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_B)) num -= 0.1;
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)) num += 0.01;
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_DOWN)) num -= 0.01;

		// control what gets added
		if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)) index += 1;
		if (index>4) index =1;

		if (index == 1) temporary.kp += num;
		else if(index == 2) temporary.ki += num;
		else if(index == 3) temporary.kd += num;
		else if (index == 4) setDistance += (num*100);
		pros::delay(20);
	}
}
int tuningPrintTask(){
	while(true){
		master.print(0, 0, "%.2f, %.2f, %.2f", temporary.kp, temporary.ki, temporary.kd);
		pros::delay(50);
		master.print(1, 0, "%0.1f || %i", moretemp, index);
		pros::delay(50);
		master.print(2, 0, "value: %f", setDistance);
		pros::delay(150);
		master.clear();
		pros::delay(50);
	}
}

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
//		pros::Task TUNINGTASK(tuningTask);
//		pros::Task TUNINGPRINTTASK(tuningPrintTask);

	// Set lift to hold
	lift.set_brake_mode(MotorBrake::hold);
	lift.set_zero_position(0);

	// Calibrate imu
	imu.reset(true);
	imu.set_pitch(0);


	// Set encoder zeros
	initialize_odom();
	lift.set_zero_position_all(0);
	roller.set_zero_position(0);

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
		enableSkillsMacro = true;
	}
}

void autonomous() {
	if (autonIndex == -1){
// 		// This slot is for testing functions for auton
// 		leftMotors.move(127);
// 		rightMotors.move(-127);
// 		pros::delay(1000);
// //		tempPosition = imu.get_rotation();
// 		leftMotors.brake();
// 		rightMotors.brake();
	} else if (autonIndex == 0){
		runFarsideAuto();
	} else if (autonIndex == 1){
		runSkillsAuto();
	} else if (autonIndex == 2){
		newSkills();
	}
}

void opcontrol() {

	// This is strictly for tuning pid atm. It is disabled
			while (false){
				pros::delay(20);
				if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)){
					imu.set_rotation(0);
					updateHeading(setDistance, 9999999);
				}
			}

	// Perform macro check before the start
	if (enableSkillsMacro){
		SKILLS = true;

		// // Flip Toggle
		// roller.move(127);
		// lowerLift(); // reset lift
		// setLiftPos(2);
		// pros::delay(20);

		// // Score matchload
		// updateHeading(-62, 1000); // face goal
		// driveFor(17.9, 127, 1000, -0.25); // drive to goal
		// roller.brake(); // stop roller
		// setLiftPos(1); // lower pin
		// pros::delay(250); // wait for lift
		// claw.move(-127); // open claw
		// pros::delay(150);

		// // Collect wallstack
		// setLiftPos(2); // raise above pin
	}

	// Yeild control to the driver
	driverControl = true;
	usingLift = true;

	// this activates angular velocity pid and rotation
	pros::Task CONTROL_ANGULAR_VELOCITY(controlAngularVelocity);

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
//			updateOdometry();
		}
		
		pros::delay(20);                               // Run for 20 ms then update
	}
}