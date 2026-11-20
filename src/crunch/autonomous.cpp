#include "munch/vars.hpp"
#include "munch/computer.hpp"

void runFarsideAuto(){
    // Flip toggle
    roller.move(127); // flip toggle to color
    setLiftPos(2); // raise lift
    pros::delay(300);
    pros::delay(350);
    roller.brake();

    // Score preload
    driveFor(13, 80, 900);
    setLiftPos(1);
    pros::delay(350);
    claw.move(-127); // release pin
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
    setLiftPos(2);
    pros::delay(300);
    lift.brake();
    pros::delay(350);
    roller.brake();

    // Score preload
    driveFor(13, 80, 900);
    setLiftPos(1);
    pros::delay(350);
    lift.brake();
    claw.move(-127); // open claw
    pros::delay(150);

    // Collect pinstack 1
    driveFor(-8, 90, 500); // back away from goal
    claw.brake();
    updateHeading(-45, 500); // turn to loader
    driveFor(24.5, 127, 1500); // drive towards loader
    updateHeading(7.5, 700); // face stack
    lowerLift();
    openClaw = true;
    driveFor(10, 90, 1200); // drive into stack
    pros::delay(100);
    setLiftPos(2); // get pinstack off the ground
    pros::delay(100);

    // Score pinstack 1
    updateHeading(124, 800); // turn to goal
    setLiftPos(3); // raise to score height
    driveFor(15.2, 90, 1000); // drive to goal
    setLiftPos(2); // lower lift
    pros::delay(450);
    claw.move(-127); // release pinstack

    // Collect pinstack 2
    driveFor(-10, 75, 1000); // back away from goal
    claw.brake(); // stop claw movement
    updateHeading(77, 500); // turn towards pinstack 2
    setLiftPos(0);
    driveFor(20, 110, 1300); // move towards pinstack
    openClaw = true;
    driveFor(6.5, 80, 500); // drive into stack
    pros::delay(150);
    setLiftPos(2); // pick up pinstack
    pros::delay(100);

    // Score pinstack 2
    updateHeading(216, 800); // face goal
    setLiftPos(4); // raise to scoring height
    driveFor(14.5, 90, 900); // drive to goal
    setLiftPos(3); // lower lift
    pros::delay(400);
    claw.move(-127); // release pinstack

    // Move to loader
    driveFor(-10, 90, 600); // back away from goal
    claw.brake();
    updateHeading(280, 500); // turn to loader
    driveFor(35, 127, 1000); // drive to loader
    updateHeading(-43, 500); // face loader
}

void newSkills(){
    // Flip Toggle
    roller.move(127);
    lowerLift(); // reset lift
    setLiftPos(2);

    // Score matchload
    updateHeading(-62, 1000); // face goal
    driveFor(17.5, 127, 1000, -0.25, true); // drive to goal
    roller.brake(); // stop roller
    setLiftPos(1); // lower pin
    pros::delay(250); // wait for lift
    claw.move(-127); // open claw
    pros::delay(150);

    // Collect wallstack
    setLiftPos(2); // raise above pin
    driveFor(-3, 127, 700, 0.0, true); // back away from goal
    updateHeading(-130, 900, true); // face stack against wall
    claw.brake(); // stop claw movement
    setLiftPos(1); // lower lift
    driveFor(10, 127, 900, -0.25);
    updateHeading(-148, 600); // face stack more
    claw.move(127); // make claw suck in stack
    driveFor(6.25, 20, 1000, 0.0, true); // drive into stack
    liftPosition = 200;
    pros::delay(200);
    setLiftPos(3);

    // Score wallstack on goal
    updateHeading(-15, 800); // face goal
    driveFor(6.5, 127, 600, 0.0, true); // drive into goal
    claw.brake(); // stop claw to preserve temp
    maxLiftSpeed = 80; // lower lift speed
    setLiftPos(2); // score stack on goal
    pros::delay(300); // wait for lift
    claw.move(-127); // open claw

    // Collect pinstack 1
    pros::delay(200); // wait for claw to drop stack
    maxLiftSpeed = 127; // increase lift speed to max
    setLiftPos(3); // lift over pins
    pros::delay(250); // wait for lift to clear
    updateHeading(-95, 500, true); // twist out of goal
    claw.brake(); // close claw to preserve motor temp
    setLiftPos(1); // lower lift
    driveFor(-8, 127, 900, -0.2); // back away from goal
    updateHeading(-27, 800); // face pinstack
    driveFor(24, 127, 1000, 0.0, true); // drive up to stack
    openClaw = true; // open claw with autoclose
    driveFor(6, 40, 600, 0.0, true); // collect stack
    openClaw = false;
    claw.move(127); // in case pin is not perfect

    // Score pinstack 1
    setLiftPos(4); // raise lift
    updateHeading(-167, 600); // face goal
    claw.brake();
    driveFor(13.5, 127, 900, 0.0, true); // drive up to goal
    maxLiftSpeed = 80;
    setLiftPos(3); // lower stack
    pros::delay(250); // wait for lift
    claw.move(-127); // open claw
    pros::delay(100); // wait for claw
    driveFor(-11, 127, 900); // back away from goal
    claw.brake(); // close claw to preserve temp
    maxLiftSpeed = 127;
    setLiftPos(1);

    // Collect pinstack 2
    updateHeading(-120, 500); // face pinstack 2
    driveFor(18, 127, 900, 0.0, true); // drive up to stack
    openClaw = true;
    driveFor(6, 40, 800, 0.0, true); // collect stack
    openClaw = false;
    claw.move(127);

    // Score pinstack 2
    setLiftPos(5); // raise lift
    updateHeading(-254, 700); // face goal
    claw.brake(); // :p
    driveFor(12, 50, 1000, 0.0, true); // drive to goal
    maxLiftSpeed = 80;
    setLiftPos(4); // score stack
    pros::delay(200); // wait for lift
    claw.move(-127); // open claw
    pros::delay(100); // wait for claw to open
    
    // Collect from the loader
    updateHeading(-270, 300); // face 90 to goal
    driveFor(-29, 127, 1000); // back out to loader
    updateHeading(-179, 500); // face loader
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