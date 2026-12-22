/**
 * @file gui.cpp
 * @author Logan Glover
 * @brief All logic that displays information to the brain screen is here. This file also handles the state of the gui,
 * @version 0.1
 * @date 2026-08-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "liblvgl/llemu.h" // IWYU pragma: keep
#include "main.h" // IWYU pragma: keep
#include "munch/screens.hpp"

#include "munch/vars.hpp"

using namespace pros;


// This formats all of the screens once at the start of the code
void load_ui(){
    lv_obj_set_style_bg_color(pinkScreen, CHERRY_PINK, LV_PART_MAIN);
    formatMainScreen();
    formatTerminal();
    formatAutonSelector();
}

/*
void printTestingMode(){
    pros::lcd::set_text(0, "Robot set to testing mode");

    pros::lcd::set_text(1, "Press left lcd button to collect data.");
    pros::lcd::set_text(2, "WARNING: The robot will move");
    
    if (recording){
        pros::lcd::print(3, "Recording data... Please wait.");
        // Set all lines to whitespace to clear the screen
        for (int line = 4; line <8; line++){
            pros::lcd::print(line, " ");
        }
    } else{
        // Print all sensor values
        pros::lcd::print(3, "Left 1: %f, Right 1: %f", sensorData[0], sensorData[3]);
        pros::lcd::print(4, "Left 2: %f, Right 2: %f", sensorData[1], sensorData[4]);
        pros::lcd::print(5, "Left 3: %f, Right 3: %f", sensorData[2], sensorData[5]);
        pros::lcd::print(6, "Average used drivetrain torque: %f", averageSensorData);
    }
}

void collectTestDataTask(){
    // This is a task that runs the collectTestData function
    Task COLLECTTESTDATA(collectTestData);
} */

// This handles the gui state
int count = 0;
void updateScreen(){ 
    // TODO - create a screen to display data recorder information
    // TODO - create a screen and logic for the terminal
    // TODO - create a screen for auton selector

    // state is changed by buttons on the screen
    if (state == MAIN_SCREEN){
        // Display homescreen information
        // lv_screen_load(pinkScreen); // this makes the whole screen pink
        printMainScreen();
        /*
        - Odometry data
        - Motor temperatures
        */
    } else if (state == TERMINAL){
        printTerminal();
        /*
        - send and forget message system
        - scroll features
        */
    } else if (state == AUTON_SELECTOR){
        printAutonSelector();
        /*
        - display autonomous names and descriptions
        - allow user to select autonomous
        */
       
    }

    // Look in the pros terminal to see when brain crashes occour
//    printf("Brain running \n"); //commented out because it is not needed
}

// Print odometry data to the controller for ease of access
void printController(){
    master.print(0, 0, "Imu: %f", global.theta.degrees);
    pros::delay(50);
    master.print(1, 0, "X: %f", xDistance);
    pros::delay(50);
    master.print(2, 0, "Lift: %f", lift.get_position());
}

// Continueously runs update screen as a task
int taskUpdateBrain(){
    // Format all screens
    load_ui();

    while (true){
        updateScreen();
        pros::delay(updateDelay);
    }
    return 1;
}

// Continuously update the controller as a task
int taskUpdateController(){
    while (true){
        printController();
        // Delay helps controller print properly
        pros:delay(50);
    }
    return 1;
}