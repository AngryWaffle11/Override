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
    setLiftPos(1); // move lift to starting position

    // Score preload
        commentTerminal("Scoring preload");
    leftMotors.move(-80);
    rightMotors.move(-80);
    pros::delay(200);
    rightMotors.brake();
    leftMotors.brake();
    setPosition(-24, 54.25, global.theta.average); // reset position
    pros::delay(100);

    // Grab wallstack
        commentTerminal("Grab wallstack");
    wrist.retract();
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
    updateHeading(360, 60, 800, "Turn out of alley");
    setPosition(22, -59, global.theta.average);
    driveFor(-16, 80, 500, "Back away from alley");
    updateHeading(394, 127, 700);
    moveToPoint(24, -48, 100, 700, "score wallstack on goal");
    pros::delay(150);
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
    driveFor(-15, 120, 500);
    armPosition = 3100;
    wrist.extend();
    pros::delay(500);
    setPosition((70.5 - (rightProx.get_distance() / 25.4) - 5), -55, global.theta.average);
    driveFor(24, 100, 700);

    // Collect stack 2
        commentTerminal("collect stack 2");
    wristControllerActive = true;
    armControllerActive = true;
    setLiftPos(1);
    openClaw = true;
    turnToPoint(24, -24, 500, "face stack");
    moveToPoint(24, -24, 127, 700, "drive to stack");
    claw.retract();
    openClaw = false;
    pros::delay(100);
    setLiftPos(3);

    // Score stack 2
        commentTerminal("Score stack 2");
    turnToPoint(24, -48, 500, "face goal");
    moveToPoint(24, -48, 127, 700, "drive to goal");
    setLiftPos(2);
    pros::delay(200);
    setPosition(24, -48, global.theta.average);
    claw.extend();


    // Collect stack 3
        commentTerminal("Collect stack 3");
    driveFor(-15, 100, 700);
    setLiftPos(1);
    turnToPoint(48, -48, 600, "face stack");
    openClaw = true;
    moveToPoint(48, -48, 127, 700, "drive to stack");
    claw.retract();
    openClaw = false;
    setLiftPos(2);

    // Score stack 3 on goal
        commentTerminal("Score stack 3");
    turnToPoint(24, -48, 600, "face goal");
    armHeight = 1;
    moveToPoint(24, -48, 127, 800, "move to goal");
    setLiftPos(1);
    pros::delay(200);
    setPosition(24, -48, global.theta.average);
    claw.extend();

}

void farAuto(){
    
}