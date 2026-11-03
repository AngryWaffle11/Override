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
    driveFor(13, 80, 1000);
    lift.move(-80);
    pros::delay(350);
    lift.brake();
    claw.move(-127);
    pros::delay(150);

    // Collect pinstack 1
    driveFor(-8, 90, 500); // back away from goal
    claw.brake(); // stop claw
    updateHeading(-45, 500); // turn to loader
    driveFor(22, 127, 1500); // drive towards loader
    updateHeading(7.5, 700); // face stack

pros::delay(9999999);

    lowerLift(); // lower lift all the way
    claw.move(-127); // open claw
    driveFor(7.3, 30, 1500); // drive into stack
    claw.move(127); // close claw
    driveFor(2.5, 30, 500); // finish collection
    pros::delay(100);
    lift.move(127); // pick up pinstack
    pros::delay(100);
    lift.brake();

    // Score pinstack 1
    updateHeading(112, 800); // turn to goal
    claw.brake(); // stop claw movement
    lift.move(90); // lift pinstack
    driveFor(15, 90, 1200); // drive to goal
    lift.brake();
    lift.move(-127); // lower lift
    pros::delay(300);
    lift.brake();
    claw.move(-127); // release pinstack

    // 

    // Collect pinstack 2
    driveFor(-8, 80, 900); // back away from goal
    claw.brake(); // stop claw movement
    updateHeading(68.5, 500); // turn towards pinstack 2
    lowerLift();
    driveFor(20, 90, 1300); // move towards pinstack
    claw.move(-127); // open claw
    driveFor(4.3, 30, 500); // drive into stack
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
    driveFor(-10, 90, 500);
    claw.brake(); // stop claw movement
    updateHeading(88, 1000); // turn to middle goal
    driveFor(35, 127, 1500); // drive over to block goal
}