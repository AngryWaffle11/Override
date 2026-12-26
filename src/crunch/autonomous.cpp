#include "munch/vars.hpp"
#include "munch/computer.hpp"
#include "munch/odometry.hpp"


void commentTerminal(const char * text){
    printf("// COMMENT\n");
    printf("// %s\n", text);
    printf("\n");
}

/**
timeout is always in milliseconds
comment helps explain what the line does when troubleshooting
it is a string like this: "Move to pin"

// ! Fist set robot position:
// Theta is in radians: M_PI/2, M_PI that evil stuff
// If you do a reset on a wall or goal use global.theta.average for theta
setPose(x, y, theta);

// ! Turn to face points:
// do this before every move to point
turnToPoint(x, y, timeout, comment);

// ! Drive to points;
moveToPoint(x, y, maxSpeed, timeout, comment);

// ! open the claw:
openCLaw = true; // This opens the claw and allows the distance sensor to autoclose
openClaw = truel // turns off autoclose but does not close the claw
claw.extend; // opens the claw without distance autoclose
claw.retract; // closes the claw

// ! manipulate the arm:
// booleans can also be replaced with a 1 for true and a 0 for false
// The robot automatically handles wrist movement based on arm position
armHeight = true; // raises arm to raised height
armHeight = false; // lowers arm
armSide = true; // move arm to back
armSide = false; // move arm to front

// ! Standard pid:
driveFor(setpoint, maxSpeed, timeout, comment);

// ! manipulate the lift:
liftPosition = 220; // 220 is pinstack height
setLiftPosition(1); // sets the lift to a height based off of all possible heights of the lift
lowerLift(); // lowers lift and resets position
*/

void closeAuto(){
    commentTerminal("Starting close side autonomous!");
    commentTerminal("Setting robot position");

     // Set starting values
    armSide = 0; // set arm side to rear
    armHeight = 0; // set arm side to bottom
    changeTrackingCenter({0, 0, 0});
    setPosition(24, -58.5, (M_PI*3/2));
    changeTrackingCenter(frontClaw);
    setLiftPos(1); // move lift to starting position
    leftMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    // Score preload
        commentTerminal("Scoring preload");
    leftMotors.move(-80);
    rightMotors.move(-80);
    pros::delay(200);
    rightMotors.brake();
    leftMotors.brake();
    wrist.retract();
    setPosition(-24, 54.25, global.theta.average); // reset position
    pros::delay(100);

    // Grab wallstack
       commentTerminal("Grab wallstack");
    pros::delay(50);
    liftPosition = 195;
    homeLift();
    wristControllerActive = true;
    changeTrackingCenter(frontClaw); // track from claw front
    pros::delay(150);
    moveToPoint(23.8, -68, 127, 500, "grab stack", 1);
    pros::delay(200);
    setLiftPos(2);

    // Score Stack
        commentTerminal("Score stack");
    updateHeading(360, 60, 500, "Turn out of alley");
    setPosition(22, -59, global.theta.average);
    driveFor(-16, 80, 500, "Back away from alley");
    updateHeading(394, 127, 500);
    moveToPoint(24, -48, 100, 500, "score wallstack on goal");
    pros::delay(250);
    maxLiftSpeed = 60;
    setLiftPos(1);
    pros::delay(200);
    setPosition(24, -48, global.theta.average);
    claw.extend();

    // Flip toggle
        commentTerminal("Flip toggle");
    driveFor(-13, 127, 600, "back away from goal");
    armControllerActive = false;
    wristControllerActive = false;
    armPosition = 2000;
    updateHeading(450, 80, 500, "face toggle");
    driveFor(-15, 120, 750);
    armPosition = 3150;
    wrist.extend();
    pros::delay(500);
    setPosition((70.5 - (rightProx.get_distance() / 25.4)-5), -58.5, M_PI/2);
    driveFor(12, 127, 250);
    

    // Collect stack 2
        commentTerminal("collect stack 2");
    wristControllerActive = true;
    armControllerActive = true;
    setLiftPos(1);
    homeLift();
    openClaw = true;
    turnToPoint(24, -24, 300, "face stack");
    moveToPoint(24, -24, 70, 900, "drive to stack");
    claw.retract();
    maxLiftSpeed = 115;
    openClaw = false;
    pros::delay(100);
    setLiftPos(3);

    // Score stack 2
        commentTerminal("Score stack 2");
    turnToPoint(23, -51, 500, "face goal");
    moveToPoint(24, -51, 127, 750, "drive to goal");
    pros::delay(200);
    setLiftPos(2);
    pros::delay(200);
    setPosition(24, -48, global.theta.average);
    claw.extend();

    // Collect stack 3
        commentTerminal("Collect stack 3");
    driveFor(-15, 100, 750);
    setLiftPos(1);
    turnToPoint(48, -48, 500, "face stack");
    openClaw = true;
    moveToPoint(48, -48, 60, 950, "drive to stack");
    claw.retract();
    openClaw = false;
    liftPosition += 30;

    // Score stack 3 on goal
        commentTerminal("Score stack 3");
    turnToPoint(24, -46, 500, "face goal");
    armHeight = 1;
    setLiftPos(1);
    pros::delay(200);
    moveToPoint(24, -46, 110, 1000, "move to goal");
    pros::delay(100);
    maxLiftSpeed = 60;
    liftPosition = 0;
    pros::delay(50);
    setPosition(24, -48, global.theta.average);
}

void farAuto(){
    commentTerminal("Starting far side autonomous!");
    commentTerminal("Setting robot position");

    // Set starting values
    armSide = 0; // set arm side to rear
    armHeight = 0; // set arm side to bottom
    changeTrackingCenter({0, 0, 0});
    changeTrackingCenter(frontClaw);
    setPosition(-24, -58.5, (M_PI*3/2));
    setLiftPos(1); // move lift to starting position
    leftMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    // Score preload
        commentTerminal("Scoring preload");
    leftMotors.move(-80);
    rightMotors.move(-80);
    pros::delay(200);
    rightMotors.brake();
    leftMotors.brake();
    wrist.retract();
    setPosition(-24, -54.25, global.theta.average); // reset position
    pros::delay(200);

    // Grab wallstack
        commentTerminal("Grab wallstack");
    pros::delay(50);
    liftPosition = 195;
    homeLift();
    wristControllerActive = true;
    changeTrackingCenter(frontClaw); // track from claw front
    pros::delay(150);
    moveToPoint(-23.8, -68, 127, 600, "grab stack", 1);
    pros::delay(200);
    setLiftPos(2);

    // Score Stack
        commentTerminal("Score stack");
    driveFor(-2, 120, 150);
    updateHeading(180, 95, 500, "Turn out of alley");
    setPosition(-31, -59, global.theta.average);
    driveFor(-16, 100, 350, "Back away from alley");
    updateHeading(138, 127, 400); // turn to stack
    moveToPoint(-24, -48, 70, 450, "score wallstack on goal");
    pros::delay(150);
    maxLiftSpeed = 60;
    setLiftPos(1);
    pros::delay(100);
    setPosition(-24, -48, global.theta.average);
    claw.extend();

    // Flip toggle
        commentTerminal("Flip toggle");
    driveFor(-15, 127, 600, "back away from goal");
    armControllerActive = false;
    wristControllerActive = false;
    armPosition = 2000;
    updateHeading(90, 80, 300, "face toggle");
    driveFor(-19, 120, 400);
    changeTrackingCenter(center);
    armPosition = 3100;
    wrist.extend();
    pros::delay(350);
    driveFor(24, 100, 1000);
    setPosition(cos(global.theta.average - (M_PI/2))*(70.5 - (rightProx.get_distance() / 25.4)- 4), -56.5, global.theta.average);


    pros::delay(999999999);
    // Collect other wallstack


    wristControllerActive = true;
    armControllerActive = true;
    armSide = 0;
    armHeight = 0;
    turnToPoint(26, -67, 600, "face stack");
    claw.extend();
    moveToPoint(26, -69, 60, 1200, "drive to stack");
    claw.retract();
    turnToPoint(12, -48, 600, "face middle");
    moveToPoint(12, -48, 60, 1200, "drive to middle");
    turnToPoint(24, -48, 600, "face goal");
    setLiftPos(3);
    pros::delay(200);
    moveToPoint(24, -48, 60, 1200, "drive to goal");
    setLiftPos(1);
    pros::delay(200);



    // driveFor(-15, 127, 500, "back away from goal");
    // turnToPoint(0, -48, 600, "look towards middle of field");
    // moveToPoint(0, -48, 60, 1200, "move to middle of feild");
    // turnToPoint(24, -63, 600, "look at stack");
    // setLiftPos(1);
    // openClaw = true;
    // moveToPoint(24, -63, 60, 1200, "drive to stack");
    // claw.retract();
    // openClaw = false;
    

    // ! break here and test to make sure it can pick up correctly

    // ! Getting out of this spot may be fairly difficult. You may need to do several position resets, but the rest should be good
    
    // ! from here, the robot is needed to test
}

void skillsAuto(){
    // Starts in same location as close match auto
    closeAuto(); // Use close auto and continue after

    // / / / / Start of the rest of skills

    // Collect matchload 1
        commentTerminal("Collect matchload 1");
    claw.extend();
    maxLiftSpeed = 127;
    changeTrackingCenter(center);
    leftMotors.move(-60);
    rightMotors.move(-60);
    pros::delay(200);
    armHeight = 0;
    setLiftPos(1);
    turnToPoint(60, -48, 600, "turn towards wall", -1);
    moveToPoint(60, -48, 60, 800, "back towards wall", -1);
    homeLift();
    changeTrackingCenter(frontClaw);
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1200, "move to loader");
    claw.retract();
    openClaw = false;
    pros::delay(100);
    liftPosition += 30;

    // // Score matchload 1 on goal
    // driveFor(-23, 127, 700, "back away from loader");
    // turnToPoint(24, -48, 600, "face goal");
    // setLiftPos(3);
    // armHeight = 1; // lift arm
    // moveToPoint(24, -48, 60, 1000, "move to goal");
    // setLiftPos(2);
    // pros::delay(200);
    // setPosition(24, -48, global.theta.average);
    // claw.extend();

    // // Collect matchload 2
    //     commentTerminal("Collect matchload 2");
    // changeTrackingCenter(center);
    // turnToPoint(60, -48, 600, "turn towards wall", -1);
    // armHeight = 0;
    // setLiftPos(1);
    // moveToPoint(60, -48, 60, 800, "back towards wall", -1);
    // changeTrackingCenter(frontClaw);
    // turnToPoint(60, -68, 600, "face loader");
    // openClaw = true;
    // moveToPoint(60, -68, 60, 1200, "move to loader");
    // claw.retract();
    // openClaw = false;
    // pros::delay(100);
    // setLiftPos(1);

    // Score matchload on goal 2
        commentTerminal("Score matchload on goal 2");
    changeTrackingCenter(rearClaw);
    driveFor(-10, 127, 400, "Back away from loader", 1.0, true);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    wristControllerActive = true;
    armControllerActive = true;
    armSide = 1; // swap arm sides
    setLiftPos(1);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    liftPosition = 0; // lower lift completely
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Collect matchload 2 from loader
        commentTerminal("Collect matchload 2");
    changeTrackingCenter(frontClaw);
    setLiftPos(1);
    homeLift();
    pros::delay(100);
    armSide = 0; // swap arm to front
    press(60, 100);
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(30, 100);
    liftPosition += 30;

    // Score matchload 2 on goal 2
        commentTerminal("Score matchload 2 on goal 2");
    changeTrackingCenter(rearClaw);
    press(-60, 100);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    armSide = 1; // swap arm sides to back
    setLiftPos(2);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    setLiftPos(1);
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();

    // Collect matchload 3 from loader
        commentTerminal("Collect matchload 3");
    changeTrackingCenter(frontClaw);
    armSide = 0;
    press(30, 100);
    setLiftPos(1);
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(-30, 60);
    liftPosition += 30;

    // Score matchload 3 on goal 2
        commentTerminal("Score matchload 3");
    changeTrackingCenter(rearClaw);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    driveFor(-15, 127, 400, "Back away from loader", 0.25, true);
    armSide = 1; // swap arm sides
    setLiftPos(3);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    setLiftPos(2);
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Collect matchload 4 from loader
        commentTerminal("Collect matchload 4");
    changeTrackingCenter(frontClaw);
    press(30, 100);
    armSide = 0;
    setLiftPos(1);
    homeLift();
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(-30, 60); // back out of goal slightly
    liftPosition += 40;

    // Score matchload 4 on goal 2
        commentTerminal("Score matchload 4");
    changeTrackingCenter(rearClaw);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    driveFor(-15, 127, 400, "Back away from loader", 0.25, true);
    armSide = 1; // swap arm sides
    armHeight = 1; // lift arm
    setLiftPos(2);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    setLiftPos(1);
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Collect matchload 5
        commentTerminal("Collect matchload 5");
    changeTrackingCenter(frontClaw);
    armSide = 0;
    armHeight = 0;
    setLiftPos(1);
    homeLift();
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(-30, 60);
    liftPosition += 40;

    // Score matchload 5 on goal 2
        commentTerminal("Score matchload 5");
    changeTrackingCenter(rearClaw);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    driveFor(-15, 127, 400, "Back away from loader", 0.25, true);
    armSide = 1; // swap arm sides
    armHeight = 1; // lift arm
    setLiftPos(3);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    setLiftPos(2);
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Collect mathcload 6 from loader
        commentTerminal("Collect matchload 6");
    changeTrackingCenter(frontClaw);
    armSide = 0;
    armHeight = 0;
    setLiftPos(1);
    homeLift();
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(-30, 60);
    liftPosition += 40;

    // Score matchload 6 on goal 2
        commentTerminal("Score matchload 6");
    changeTrackingCenter(rearClaw);
    turnToPoint(45, -24, 600, "Face goal with rear", -1);
    driveFor(-15, 127, 400, "Back away from loader", 0.25, true);
    armSide = 1; // swap arm sides
    armHeight = 1; // lift arm
    setLiftPos(4);
    moveToPoint(45, -24, 60, 1200, "Back into goal", -1);
    pros::delay(1000);
    setLiftPos(3);
    pros::delay(100);
    setPosition(48, -24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Collect matchload 7 from loader
        commentTerminal("Collect matchload 7");
    changeTrackingCenter(frontClaw);
    armSide = 0;
    armHeight = 0;
    setLiftPos(1);
    homeLift();
    turnToPoint(60, -68, 600, "face loader");
    openClaw = true;
    moveToPoint(60, -68, 60, 1000, "drive to loader");
    pros::delay(100);
    claw.retract();
    openClaw = false;
    press(-30, 60);
    liftPosition += 40;

    // Score matchload 7 on goal 3
        commentTerminal("Score matchload 7");
    changeTrackingCenter(rearClaw);
    turnToPoint(36, -24, 600, "turn rear to alley", -1);
    moveToPoint(36, -24, 60, 1000, "move to alley", -1);
    wristControllerActive = true;
    armSide = 1;
    setLiftPos(1);
    turnToPoint(48, 24, 600, "Face rear to goal 3", -1);
    moveToPoint(48, 24, 60, 1200);
    pros::delay(100);
    liftPosition = 0; // Score on goal 3
    pros::delay(200);
    setPosition(48, 24, global.theta.average);
    claw.extend();
    pros::delay(100);

    // Flip toggle 2
        commentTerminal("Flip toggle 2");
    armSide = 0;
    armHeight = 1;
    setLiftPos(1);
    press(-60, 150);
    changeTrackingCenter(frontClaw);
    turnToPoint(60, 0, 600, "turn to center of toggle");
    moveToPoint(60, 0, 60, 1000, "move to center of toggle");
    updateHeading(180, 60, 500, "turn towards center field");
    armControllerActive = false;
    wristControllerActive = false;
    driveFor(-15, 120, 500);
    armPosition = 3100;
    wrist.extend();
    pros::delay(500);
    // ! this position reset will be wrong if it is detecting the blue loader
    // ! fun position reset time!
    setPosition((70.5 - (rightProx.get_distance() / 25.4) - 5), -55, global.theta.average);

    pros::delay(99999999);

    wristControllerActive = true;
    armControllerActive = true;
}