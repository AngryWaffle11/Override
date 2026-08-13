#include "main.h"
#include "munch/vars.hpp"
#include "munch/gui.hpp"

using namespace pros;

void on_center_button() {
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	
}

void disabled() {
	// This loop should end automatically when the competition switch
	// is changed to a different state
	while (true){
		// Continue printing to the brain screen even if the robot is disabled
		updateScreen();
	}
}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

void autonomous() {
	// Start a task to update screen information to not interfere with auton routes
	Task TASKUPDATESCREEN(taskUpdateScreen);

	// Auton selector logic should be here

	TASKUPDATESCREEN.remove(); // ends the task to preserve processing power
}

void opcontrol() {
	// All operator controls go here
	while (true) {
		// Update the brain screen if printWhileDriving is set to true
		if (printWhileDriving){
			updateScreen();
		}

		// Arcade control scheme
		int dir = master.get_analog(ANALOG_LEFT_Y);    // Gets amount forward/backward from left joystick
		int turn = master.get_analog(ANALOG_RIGHT_X);  // Gets the turn left/right from right joystick
		pros::delay(20);                               // Run for 20 ms then update
	}
}