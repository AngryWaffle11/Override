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
    armSide = 1; // set arm side to rear
    armHeight = 0; // set arm side to bottom
    changeTrackingCenter({0, 0, 0});
    setPosition(-24, -50, (M_PI*3/2));
    changeTrackingCenter(rearClaw);
    setLiftPos(1); // move lift to starting position

    // Score preload
        commentTerminal("Score preload");
    pros::delay(100); // allow lift to raise some
    driveFor(-6, 60, 500);
    pros::delay(100);
    liftPosition = 0;
    pros::delay(300);
    claw.extend(); // open claw
    pros::delay(150);

    // Grab wallstack
    setLiftPos(1); // move to floor stack height
    pros::delay(100);
    armSide = 0; // swap to front of robot
    pros::delay(900); // wait for arm to swap sides
    lowerLift();
    driveFor(12, 60, 400);
    claw.extend();
    leftMotors.move(60);
    rightMotors.move(60);
    pros::delay(100);
    leftMotors.brake();
    rightMotors.brake();
    pros::delay(100);
    claw.retract();
    pros::delay(100);
    liftPosition = 350;

    // Flip toggle
    driveFor(-15, 127, 500);
    setLiftPos(2);
    updateHeading(90, 80, 700, "Turn towards loader");
    driveFor(-20, 127, 600, "Back into toggle");
    roller.move(127);
    pros::delay(500);
    roller.brake();

    // Move to goal
    updateHeading(66, 127, 500);
    driveFor(13, 127, 1000);
    leftMotors.move(80);
    pros::delay(200);
    leftMotors.brake();
    maxLiftSpeed = 60;
    setLiftPos(1);
    pros::delay(200);
    claw.extend();
    changeTrackingCenter(frontClaw);
    setPosition(-24, -48, global.theta.average);

    driveFor(-13, 127, 500);
    turnToPoint(-24, -24, 500);
    openClaw = true;
    moveToPoint(-24, -24, 127, 700);
}

void farAuto(){
    
}