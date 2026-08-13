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

#include "main.h" // IWYU pragma: keep

// This handles the gui state
void updateScreen(){

    // TODO - create state manager to contain custom gui

    // TODO - create state to display data recorder information
    // TODO - create state to display odometry data
    // TODO - create state to display homescreen

    // We will temporarily use the integrated gui
    pros::lcd::initialize(); // starts the pros gui

    // Test data to see if the brain crashes
    pros::lcd::print(1, "Hello world!");
    pros::delay(500);
    pros::lcd::print(1, "gui is working correctly!");
    printf("brain crash indicator is the scroll bar");
    pros::delay(500);
}

// Continueously runs update screen for a task
int taskUpdateScreen(){
    while (true){
        updateScreen();
        pros::delay(50);
    }
    return 1;
}