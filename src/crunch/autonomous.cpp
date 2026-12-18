#include "munch/vars.hpp"
#include "munch/computer.hpp"
#include "pros/motors.h"

void commentTerminal(const char * text){
    printf("// COMMENT\n");
    printf("// %s\n", text);
    printf("\n");
}

void runFarsideAuto(){
    SKILLS = false;
    // Score preload and flip toggle
        commentTerminal("Flipping Toggle");
    roller.move(127);
    roller.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    lowerLift(); // zero lift
    liftPosition = 50; // raise lift
    roller.set_zero_position(0);
    while(roller.get_position()<(375*2.5)){
        pros::delay(10);
    }
    roller.move(-127);
    driveFor(12, 100, 960, "pull toggle", -0.1); // pull toggle
    roller.brake();
    updateHeading(-84, 500, "face goal"); // face goal
    setLiftPos(2);
    driveFor(12.5, 127, 700, "drive into goal", -0.1); // drive into goal
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(1);
    pros::delay(200);
    claw.move(-127); // open claw
    
    // Collect stack 1
        commentTerminal("Collecting stack 1");
    driveFor(-10, 127, 700, "back away from goal");
    claw.brake(); // presrve claw temp
    updateHeading(-32, 700, "face stack"); // face stack
    lowerLift(); // zero lift
    claw.move(-127);
    driveFor(19, 127, 700, "drive up to stack"); // drive into stack
    driveFor(6, 70, 500, "drive into stack", 0.1);
    claw.move(127);
    openClaw = false;
    pros::delay(200); // allow claw to close
    liftPosition = 50; // raise lift

    // Score stack 1
        commentTerminal("Scoring stack 1");
    updateHeading(-165.5, 600, "face goal"); // face goal
    setLiftPos(3); // raise lift
    driveFor(13.25, 100, 800, "drive to goal"); // drive to goal
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(2);
    maxLiftSpeed = 70;
    pros::delay(250);
    claw.move(-127); // open claw
    pros::delay(100);
    
    // Collect stack 2
        commentTerminal("Collecting stack 2");
    driveFor(-11, 127, 600, "back away from goal", -0.1); // back away from goal
    claw.brake();
    lowerLift(); // lower lift
    updateHeading(-119.2, 500, "face pinstack"); // face pinstack
    claw.move(-127);
    driveFor(19, 110, 700, "drive up to stack"); // drive to stack
    driveFor(7.7, 80, 640, "drive into stack");
    claw.move(127); // collect stack
    openClaw = false;
    pros::delay(150); // wait for claw to close
    liftPosition = 50; // raise stack off of the ground

    // Score stack 2
        commentTerminal("scoring stack 2");
    updateHeading(-254.5, 700, "face goal"); // face goal
    setLiftPos(3);
    pros::delay(300);
    driveFor(16.25, 60, 700, "drive into goal");
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(2);
    claw.move(-127);
    pros::delay(230);
    claw.move(-127);
    setLiftPos(2);

    // Collect matchload 1
        commentTerminal("Collecting matchload 1");
    driveFor(-10, 127, 1000, "back away from goal");
    claw.brake();
    lowerLift(); // reset lift


    pros::delay(99999);
    // Flip toggle
    commentTerminal("Flip toggle");
    roller.move(127); // flip toggle to color
    setLiftPos(2); // raise lift
    pros::delay(300);
    pros::delay(350);
    roller.brake();

    // Score preload
    commentTerminal("Score preload");
    driveFor(13, 80, 900);
    setLiftPos(1);
    pros::delay(350);
    claw.move(-127); // release pin
    pros::delay(150);

    // Collect pinstack 1
    commentTerminal("Collect pinstack 1");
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
    commentTerminal("Score pinstack 1");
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
    SKILLS = true;

        commentTerminal("Flip toggle");
    // Flip toggle
    roller.move(127);
    setLiftPos(2);
    pros::delay(300);
    lift.brake();
    pros::delay(350);
    roller.brake();

        commentTerminal("Score preload");
    // Score preload
    driveFor(13, 80, 900);
    setLiftPos(1);
    pros::delay(350);
    lift.brake();
    claw.move(-127); // open claw
    pros::delay(200);

        commentTerminal("Collect pinstack 1");
    // Collect pinstack 1
    driveFor(-9, 127, 600, " back away from goal", -0.25); // back away from goal
    claw.brake();
    updateHeading(-45, 500); // turn to loader
    driveFor(24.5, 127, 1500, "drive towards loader", -0.25); // drive towards loader
    updateHeading(11.0, 700); // face stack
    lowerLift();
    openClaw = true;
    driveFor(10, 90, 1200); // drive into stack
    claw.move(127);
    pros::delay(100);
    setLiftPos(2); // get pinstack off the ground
    pros::delay(200);

        commentTerminal("Score pinstack 1");
    // Score pinstack 1
    updateHeading(125, 800); // turn to goal
    claw.brake();
    setLiftPos(3); // raise to score height
    driveFor(15.5, 90, 1000); // drive to goal
    maxLiftSpeed = 70;
    setLiftPos(2); // lower lift
    pros::delay(450);
    claw.move(-127); // release pinstack

        commentTerminal("Collect pinstack 2");
    // Collect pinstack 2
    driveFor(-10.5, 127, 1200, "back away from goal", -0.3); // back away from goal
    pros::delay(100);
    claw.brake(); // stop claw movement
    updateHeading(79, 1000); // turn towards pinstack 2
    maxLiftSpeed = 127;
    setLiftPos(0);
    driveFor(17, 110, 1300); // move towards pinstack
    openClaw = true;
    pros::delay(200);
    driveFor(9.5, 80, 600); // drive into stack
    claw.move(127);
    pros::delay(150);
    setLiftPos(2); // pick up pinstack
    pros::delay(100);

        commentTerminal("Score pinstack 2");
    // Score pinstack 2
    setLiftPos(4);
    updateHeading(222, 800); // face goal
    claw.brake(); 
    pros::delay(200); // raise to scoring height
    driveFor(14.5, 85, 900); // drive to goal
    maxLiftSpeed = 127;
    setLiftPos(3); // lower lift
    pros::delay(400);
    claw.move(-127); // release pinstack

        commentTerminal("Move to loader");
    // Move to loader
    driveFor(-10, 90, 600); // back away from goal
    maxLiftSpeed = 127;
    setLiftPos(1);
    claw.brake();
    updateHeading(280, 500); // turn to loader
    driveFor(37, 127, 1000); // drive to loader
    updateHeading(225, 500); // face loader

        commentTerminal("Collect 1st matchload");
    // Collect 1st matchload
    pros::delay(250); // wait for lift to lower
    openClaw = true; // open claw
    driveFor(11.0, 95, 800); //drive to loader
    claw.move(127);
    pros::delay(100); //wait for claw to grab cup
    liftPosition = 200;
    driveFor(-13.50, 95, 800); //back away from loader

        commentTerminal("Score 1st matchload");
    // Sore 1st matchload
    updateHeading(133.7, 500); //turn to goal
    claw.brake();
    setLiftPos(5); //raise lift to score height
    pros::delay(350); //wait for lift to raise
    driveFor(28.75, 60, 2250); //drive to goal
    maxLiftSpeed = 70;
    setLiftPos(4); // lower lift
    pros::delay(400);
    claw.move(-127); // release pinstack

        commentTerminal("Collect 2nd matchload");
    // Collect 2nd matchload
    updateHeading(135, 300); // center robot on goal
    leftMotors.move(127);
    rightMotors.move(127);
    pros::delay(100);
    leftMotors.brake();
    rightMotors.brake();
    pros::delay(250);
    maxLiftSpeed = 127;
    setLiftPos(1); // lower lift
    driveFor(-30.5, 127, 1200, "back away from goal", -0.25); // back away from goal
    claw.brake();
    updateHeading(228, 1000); // face loader
    openClaw = true;
    driveFor(15, 127, 1000); // push into loader
    claw.move(127);
    liftPosition = 200;
    pros::delay(100);

        commentTerminal("Score 2nd matchload");
    // Score 2nd matchload
    driveFor(-14.5, 127, 1000); // back away from loader
    claw.brake();
    updateHeading(134.7, 500); //turn to goal
    setLiftPos(6); //raise lift to score height
    pros::delay(600); //wait for lift to raise
    driveFor(28.75, 50, 2250); //drive to goal
    maxLiftSpeed = 70;
    setLiftPos(5); // lower lift
    pros::delay(400);
    claw.move(-125); // release pinstack

        commentTerminal("Collect 3rd matchload");
    // Collect 3rd matchload
    updateHeading(135, 300); // center robot on goal
    maxLiftSpeed = 127;
    liftPosition = 175; // this is for getting pins
    leftMotors.move(127);
    rightMotors.move(127);
    pros::delay(100);
    leftMotors.brake();
    rightMotors.brake();
    pros::delay(250);
    driveFor(-30.5, 127, 1200, "back away from goal", -0.25); // back away from goal
    claw.brake();
    pros::delay(200);
    updateHeading(228, 1000); // face loader
    openClaw = true;
    driveFor(16, 127, 1000); // push into loader
    claw.move(127);
    liftPosition = 200;
    pros::delay(100);

        commentTerminal("Score 3rd matchload on center goal");
    // Score 3rd matchload on center goal
    driveFor(-14.5, 80, 1000); // back away from loader
    claw.brake();
    // break here
    updateHeading(98, 1000); // face center goal
    setLiftPos(3);
    driveFor(70, 127, 2000); // drive to goal
    leftMotors.move(127);
    rightMotors.move(127);
    pros::delay(100);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(2);
    pros::delay(200); // wait for lift
    claw.move(-127); // open claw
    setLiftPos(3);

    pros::delay(9999999);
    updateHeading(133.7, 500); //turn to goal
    setLiftPos(7); //raise lift to score height
    pros::delay(1000); //wait for lift to raise
    driveFor(28.75, 40, 2250); //drive to goal
    maxLiftSpeed = 70;
    setLiftPos(6); // lower lift
    pros::delay(400);
    claw.move(-127); // release pinstack
}

void newSkills(){
    SKILLS = true;
    lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    // Score preload and flip toggle
        commentTerminal("Flipping Toggle");
    togglePosition = -650;
    lowerLift(); // zero lift
    liftPosition = 50; // raise lift
    pros::delay(200);
    driveFor(12, 100, 960, "pull toggle", -0.1); // pull toggle
    updateHeading(-84, 600, "face goal"); // face goal
    setLiftPos(2);
    driveFor(12.5, 127, 900, "drive into goal", -0.1); // drive into goal
    setLiftPos(1);
    pros::delay(200);
    claw.move(-127); // open claw
    
    // Collect stack 1
        commentTerminal("Collecting stack 1");
    driveFor(-10, 127, 1000, "back away from goal");
    claw.brake(); // presrve claw temp
    updateHeading(-32, 1000, "face stack"); // face stack
    lowerLift(); // zero lift
    claw.move(-127);
    driveFor(19, 127, 900, "drive up to stack"); // drive into stack
    driveFor(6, 70, 500, "drive into stack", 0.1);
    claw.move(127);
    openClaw = false;
    pros::delay(200); // allow claw to close
    liftPosition = 50; // raise lift

    // Score stack 1
        commentTerminal("Scoring stack 1");
    updateHeading(-165.5, 1000, "face goal"); // face goal
    setLiftPos(3); // raise lift
    driveFor(13.25, 100, 1000, "drive to goal"); // drive to goal
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(2);
    maxLiftSpeed = 70;
    pros::delay(300);
    claw.move(-127); // open claw
    
    // Collect stack 2
        commentTerminal("Collecting stack 2");
    driveFor(-11, 127, 1000, "back away from goal", -0.1); // back away from goal
    claw.brake();
    lowerLift(); // lower lift
    updateHeading(-119.2, 500, "face pinstack"); // face pinstack
    claw.move(-127);
    driveFor(19, 80, 1000, "drive up to stack"); // drive to stack
    driveFor(7.7, 80, 640, "drive into stack");
    claw.move(127); // collect stack
    openClaw = false;
    pros::delay(200); // wait for claw to close
    liftPosition = 50; // raise stack off of the ground

    // Score stack 2
        commentTerminal("scoring stack 2");
    updateHeading(-254.5, 1000, "face goal"); // face goal
    setLiftPos(3);
    pros::delay(300);
    driveFor(16.25, 60, 1000, "drive into goal");
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    setLiftPos(2);
    pros::delay(230);
    claw.move(-127);
    setLiftPos(2);

    // Collect matchload 1
        commentTerminal("Collecting matchload 1");
    driveFor(-10, 127, 1000, "back away from goal");
    claw.brake();
    lowerLift(); // reset lift
    updateHeading(-113.6, 1000, "face loader");
    driveFor(21.4, 127, 1000, "drive to loader");
    updateHeading(-178, 1000, "face loader");
    claw.move(-127);
    driveFor(10.5, 127, 1000, "push into loader");
    if (clawProx.get_distance()>100){
        driveFor(5, 127, 500);
    }
    claw.move(127);
    openClaw = false;
    pros::delay(200);
    liftPosition = 50;
    driveFor(-13.5, 127, 1000, "pull back from loader");

    // Score matchload 1
        commentTerminal("Scoring matchload 1");
    updateHeading(-266, 1000, "face goal");
    maxLiftSpeed = 127;
    setLiftPos(4);
    pros::delay(250);
    driveFor(29, 60, 1000, "Drive to goal");
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    pros::delay(200);
    maxLiftSpeed = 60;
    setLiftPos(3);
    pros::delay(200);
    claw.move(-127);

    // Collect matchload 2
        commentTerminal("collecting second matchload");
    setLiftPos(1);
    driveFor(-28.5, 127, 1000, "back away to loader");
    claw.brake();
    updateHeading(-175, 800, "face loader");
    claw.move(-127);
    driveFor(16, 90, 800, "push into loader");
    claw.move(127);
    openClaw = false;
    pros::delay(200);
    liftPosition = 50;
    driveFor(-13.5, 127, 1000, "pull back from loader");

    // Score matchload 2
        commentTerminal("Scoring matchload 2");
    updateHeading(-270, 700, "face goal");
    maxLiftSpeed = 127;
    setLiftPos(5);
    pros::delay(400);
    driveFor(29, 60, 1000, "Drive to goal");
    leftMotors.move(70);
    rightMotors.move(70);
    pros::delay(150);
    leftMotors.brake();
    rightMotors.brake();
    maxLiftSpeed = 60;
    setLiftPos(4);
    pros::delay(200);
    claw.move(-127);
    pros::delay(200);

    // Collect matchload pin 1
        commentTerminal("collecting first matchload pin");
    setLiftPos(1);
    driveFor(-28.5, 127, 1000, "back away to loader");
    claw.brake();
    updateHeading(-177, 800, "face loader");
    claw.move(-127);
    driveFor(16, 90, 800, "push into loader");
    claw.move(127);
    openClaw = false;
    pros::delay(200);
    liftPosition = 50;
    driveFor(-13.5, 127, 1000, "pull back from loader");

    // Score pin in goal 2
        commentTerminal("Scoring pin in goal 2");
    updateHeading(-326, 1000, "face goal");
    setLiftPos(2);
    driveFor(21, 80, 1000, "drive to goal");
    setLiftPos(1);
    pros::delay(200);
    claw.move(-127);
    driveFor(-10, 127, 1000, "back away from goal");

    // Collect matchload pin 2
        commentTerminal("Collecting matchload pin 2");
    updateHeading(-169.7, 600, "facing goal");
    claw.move(-127);
    driveFor(28, 80, 1000, "driving to loader");
    claw.move(127);
    pros::delay(100);
    liftPosition = 50;
    pros::delay(100);
    driveFor(-10, 127, 700, "back out of goal");

    // Score pin in center goal
        commentTerminal("Scoring in center goal");
    updateHeading(-314, 2000, "face goal");
    setLiftPos(3);
    driveFor(87, 60, 2500, "drive to goal");
    setLiftPos(1);





    // // Flip Toggle
    // roller.move(127);
    // lowerLift(); // reset lift
    // setLiftPos(2);

    // // Score matchload
    // updateHeading(-62, 1000); // face goal
    // driveFor(17.5, 127, 1000, -0.25); // drive to goal
    // roller.brake(); // stop roller
    // setLiftPos(1); // lower pin
    // pros::delay(250); // wait for lift
    // claw.move(-127); // open claw
    // pros::delay(150);

    // // Collect wallstack
    // setLiftPos(2); // raise above pin
    // driveFor(-3.1, 127, 900); // back away from goal
    // updateHeading(-130, 900); // face stack against wall
    // claw.brake(); // stop claw movement
    // setLiftPos(1); // lower lift
    // driveFor(11, 127, 1000, -0.25);
    // updateHeading(-149, 800); // face stack more
    // claw.move(127); // make claw suck in stack
    // driveFor(7, 20, 1000); // drive into stack
    // liftPosition = 300;
    // updateHeading(-160, 300); // ensure stack is collected
    // setLiftPos(3);

    // // Score wallstack on goal
    // updateHeading(-37, 900); // face goal
    // driveFor(6.75, 127, 600, 0.0, true); // drive into goal
    // claw.brake(); // stop claw to preserve temp
    // maxLiftSpeed = 80; // lower lift speed
    // setLiftPos(2); // score stack on goal
    // pros::delay(300); // wait for lift
    // claw.move(-127); // open claw

    // // Collect pinstack 1
    // pros::delay(200); // wait for claw to drop stack
    // maxLiftSpeed = 127; // increase lift speed to max
    // setLiftPos(3); // lift over pins
    // pros::delay(250); // wait for lift to clear
    // updateHeading(-95, 1000, true); // twist out of goal
    // claw.brake(); // close claw to preserve motor temp
    // setLiftPos(1); // lower lift
    // driveFor(-8, 127, 1000, -0.2); // back away from goal
    // updateHeading(-28, 900); // face pinstack
    // driveFor(23, 127, 1000); // drive up to stack
    // openClaw = true; // open claw with autoclose
    // driveFor(7, 40, 600, 0.0, true); // collect stack
    // openClaw = false;
    // claw.move(127); // in case pin is not perfect

    // // Score pinstack 1
    // setLiftPos(4); // raise lift
    // updateHeading(-167, 800); // face goal
    // claw.brake();
    // driveFor(13.5, 127, 1000, 0.0, true); // drive up to goal
    // maxLiftSpeed = 80;
    // setLiftPos(3); // lower stack
    // pros::delay(250); // wait for lift
    // claw.move(-127); // open claw
    // pros::delay(100); // wait for claw
    // driveFor(-12, 127, 1000); // back away from goal
    // claw.brake(); // close claw to preserve temp
    // maxLiftSpeed = 127;
    // setLiftPos(1);

    // // Collect pinstack 2
    // updateHeading(-125, 900); // face pinstack 2
    // driveFor(18, 127, 900, 0.0, true); // drive up to stack
    // openClaw = true;
    // driveFor(8, 40, 800, 0.0, true); // collect stack
    // openClaw = false;
    // claw.move(127);

    // // Score pinstack 2
    // setLiftPos(5); // raise lift
    // updateHeading(-254, 700); // face goal
    // claw.brake(); // :p
    // driveFor(12, 50, 1000, 0.0, true); // drive to goal
    // maxLiftSpeed = 80;
    // setLiftPos(4); // score stack
    // pros::delay(200); // wait for lift
    // claw.move(-127); // open claw
    // pros::delay(100); // wait for claw to open
    
    // // Collect from the loader
    // updateHeading(-270, 300); // face 90 to goal
    // setLiftPos(1); // lower lift
    // driveFor(-29, 127, 1000); // back out to loader
    // claw.brake(); // stop claw movement
    // updateHeading(-179, 500); // face loader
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