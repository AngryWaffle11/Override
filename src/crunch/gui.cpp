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
#include <cstddef>
#include "munch/data_recorder.hpp"

using namespace pros;

// Global variables
int state = 0; // starts at 0, competition mode

// Itterates over every row and fills it with whitespace
// ! Do not use lcd::clear(). Use this instead
void clearScreen(){
    for (int row = 0; row < 8; row++){
        pros::lcd::print(row, " ");
    }
}

// This switches the state of the robot into testing mode
void onCenterButton(){
    // Swaps the state to and from competition mode and testing
    if (state == 0){
        state = 1; // testing mode
        printf("Switching to testing mode \n");
    } else{
        state = 0; // competition mode
        printf("Switching to competition mode \n");
    }
    clearScreen();
}

void printCompetitionMode(){
    pros::lcd::print(0, "Robot set to competiton mode");
}

int count = 0;
void printTestingMode(){
    pros::lcd::set_text(0, "Robot set to testing mode");

    pros::lcd::set_text(1, "Press left lcd button to collect data.");
    pros::lcd::set_text(2, "WARNING: The robot will move");
    
/*
    if (recording){
        clearScreen();
        pros::lcd::print(3, "Recording data... Please wait.");
    } else{
        // Print all sensor values
        pros::lcd::print(3, "Left 1: %f, Right 1: %f", sensorData[0], sensorData[3]);
        pros::lcd::print(4, "Left 2: %f, Right 2: %f", sensorData[1], sensorData[4]);
        pros::lcd::print(5, "Left 3: %f, Right 3: %f", sensorData[2], sensorData[5]);
        pros::lcd::print(6, "Average used drivetrain torque: %f", averageSensorData);
    }
*/
}

// This handles the gui state
void updateScreen(){

    // TODO - create state manager to contain custom gui

    // TODO - create state to display data recorder information
    // TODO - create state to display odometry data
    // TODO - create state to display homescreen

    if (state == 0){
        // Switch to competiton screen
        printCompetitionMode();
        // Disables left lcd button
        pros::lcd::register_btn0_cb(NULL);
    } else if (state == 1){
        // Switch to testing screen
        printTestingMode();
        pros::lcd::register_btn0_cb(collectTestData);
    }

    // Test data to see when the brain crashes

    printf("Brain running \n");
    // Indicates whether the brain has crashed or not without terminal
    count++;
    if (count >40){
        count = 0;
    } else if (count >20){
        lcd::print(7, "/");
    } else{
        lcd::print(7, "\\");
    }
}

// Continueously runs update screen for a task
int taskUpdateScreen(){
    while (true){
        updateScreen();
        pros::delay(50);
    }
    return 1;
}