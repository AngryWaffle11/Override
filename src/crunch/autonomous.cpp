#include "munch/vars.hpp"
#include "munch/computer.hpp"

void runFarsideAuto(){
    // Flip toggle
    roller.move(127);
    lift.move(127);
    pros::delay(300);
    lift.brake();
    pros::delay(350);
    roller.brake();

    // Score preload
    driveFor(13, 80, 900);
    lift.move(-80);
    pros::delay(350);
    lift.brake();
    claw.move(-127);
    pros::delay(150);

    // Collect pinstack 1
    driveFor(-8, 90, 500); // back away from goal
    claw.brake(); // stop claw
    updateHeading(-45, 500); // turn to loader
    driveFor(24.5, 127, 1500); // drive towards loader
    updateHeading(7.5, 700); // face stack
    lowerLift(); // lower lift all the way
    claw.move(-127); // open claw
    driveFor(7.3, 50, 1500); // drive into stack
    claw.move(127); // close claw
    driveFor(3, 127, 400); // finish collection
    pros::delay(100);
    lift.move(127); // pick up pinstack
    pros::delay(100);
    lift.brake();

    // Score pinstack 1
    updateHeading(124, 800); // turn to goal
    claw.brake(); // stop claw movement
    lift.move(90); // lift pinstack
    driveFor(15.2, 90, 1100); // drive to goal
    lift.brake();
    lift.move(-90); // lower lift
    pros::delay(450);
    lift.brake();
    claw.move(-127); // release pinstack

    // Collect pinstack 2
    driveFor(-10, 75, 900); // back away from goal
    claw.brake(); // stop claw movement
    updateHeading(80, 500); // turn towards pinstack 2
    lowerLift();
    driveFor(20, 90, 1300); // move towards pinstack
    claw.move(-127); // open claw
    driveFor(6, 60, 500); // drive into stack
    claw.move(127); // close claw
    pros::delay(150);
    lift.move(127); // pick up pinstack
    pros::delay(300);
    lift.brake();

    // Score pinstack 2
    updateHeading(216, 800); // face goal
    lift.move(127); // raise pinstack
    driveFor(14.5, 90, 1000); // drive to goal
    lift.brake();
    lift.move(-127); // lower lift
    pros::delay(500);
    lift.brake();
    claw.move(-127); // open claw

    // Move to midfield
    driveFor(-10, 90, 500); // back away from goal
    claw.brake(); // stop claw movement
    updateHeading(88, 1000); // turn to middle goal
    driveFor(35, 127, 1500); // drive over to block goal
}

void runSkillsAuto(){
    // Flip toggle
    roller.move(127);
    lift.move(127);
    pros::delay(300);
    lift.brake();
    pros::delay(350);
    roller.brake();

    // Score preload
    driveFor(13, 80, 900);
    lift.move(-80);
    pros::delay(350);
    lift.brake();
    claw.move(-127);
    pros::delay(150);

    // Collect pinstack 1
    driveFor(-8, 90, 500); // back away from goal
    claw.brake(); // stop claw
    updateHeading(-45, 500); // turn to loader
    driveFor(24.5, 127, 1500); // drive towards loader
    updateHeading(7.5, 700); // face stack
    lowerLift(); // lower lift all the way
    claw.move(-127); // open claw
    driveFor(7.3, 90, 1000); // drive into stack
    claw.move(127); // close claw
    driveFor(3, 127, 300); // finish collection
    pros::delay(100);
    lift.move(127); // pick up pinstack
    pros::delay(100);
    lift.brake();

    // Score pinstack 1
    updateHeading(124, 800); // turn to goal
    claw.brake(); // stop claw movement
    lift.move(90); // lift pinstack
    driveFor(15.2, 90, 1000); // drive to goal
    lift.brake();
    lift.move(-90); // lower lift
    pros::delay(450);
    lift.brake();
    claw.move(-127); // release pinstack

    // Collect pinstack 2
    driveFor(-10, 75, 900); // back away from goal
    claw.brake(); // stop claw movement
    updateHeading(80, 500); // turn towards pinstack 2
    lowerLift();
    driveFor(20, 90, 1300); // move towards pinstack
    claw.move(-127); // open claw
    driveFor(6, 60, 500); // drive into stack
    claw.move(127); // close claw
    pros::delay(150);
    lift.move(127); // pick up pinstack
    pros::delay(300);
    lift.brake();

    // Score pinstack 2
    updateHeading(216, 800); // face goal
    lift.move(127); // raise pinstack
    driveFor(14.5, 90, 900); // drive to goal
    lift.brake();
    lift.move(-127); // lower lift
    pros::delay(500);
    lift.brake();
    claw.move(-127); // open claw

    // Move to loader
    driveFor(-10, 90, 600); // back away from goal
    claw.brake(); // stop claw movement
}

void natesAuto(){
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