
#include "munch/computer.hpp"
#include "munch/vars.hpp"

// This controls the lift separately from the rest of the code
int lift_controller(){
    while (!driverControl && !usingLift){
        // Get pid output
        float output = controlLift(liftPosition);
        // Set motor power
        lift.move(output);

        if (liftLimit.get_value() == 1){
            lift.set_zero_position_all(0);
        }

        // Delay lets robot use resources somewhere else
        pros::delay(50);
    }

    return 0;
}

// This starts every task according to need
void start_task_manager(){
    pros::Task LIFT_CONTROLLER(lift_controller);
}