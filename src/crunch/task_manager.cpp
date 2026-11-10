
#include "munch/computer.hpp"
#include "munch/vars.hpp"

// This controls the lift separately from the rest of the code
int lift_controller(){
    while (!driverControl){
        while (!usingLift){
            // Get pid output
            float output = controlLift(liftPosition);
            // Set motor power
            lift.move(output);

            // Delay lets robot use resources somewhere else
            pros::delay(50);
        }
    }

    return 0;
}

// Listens for commands and performs actions with the claw autonomously
int claw_controller(){
    // Only active during autonomous
    while (!driverControl){
        // When openClaw is set to true, this sets and forgets the voltage
        if (openClaw){
        //    claw.move(-127);
            while (openClaw){
                pros::delay(50);
            }
        }

        pros::delay(50);
    }

    return 1;
}

// This helps the robot pick up pins easily
// It includes vision tracking to turn the robot to the target
int claw_assist(){
    while (!driverControl){
        // Check to see if the claw is open first
        if (openClaw && !clawInUse){
            // Check to see if a pin is inside the claw
            if (clawProx.get_distance() < 80){
                claw.move(127); // intake with the claw for a short time
                pros::delay(1000);
                openClaw = false; // yeild control back to the driver
                claw.brake(); // stop claw if not in driver control
            }

            // Use pid and aivision sensor to guide robot to pin
            float output = updateVisionGuidance(camCenterX);
            // This will subtract from translational pid motor voltage
            visionCorrection = output;
        }

        pros::delay(50);
    }
    return 1;
}



// This starts every task according to need
void start_task_manager(){
    pros::Task LIFT_CONTROLLER(lift_controller);
    pros::Task CLAW_ASSIST(claw_assist);
    pros::Task CLAW_CONTROLLER(claw_controller);
}