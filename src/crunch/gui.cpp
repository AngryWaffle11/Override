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
#include "liblvgl/llemu.hpp"
#include "liblvgl/misc/lv_area.h"
#include "main.h" // IWYU pragma: keep
#include <cstddef>
#include "munch/data_recorder.hpp"

#include "munch/vars.hpp"

using namespace pros;

// Global variables
int state = 0; // starts at 0, competition mode

// gui
lv_obj_t * mainScreen;
lv_obj_t * label;
lv_obj_t * button;

lv_style_t basic;

bool buttonflag = false; // This is a flag that is set when the button is clicked

void buttonClicked(lv_event_t * e){
//    lv_obj_t * btn = lv_event_get_target(e); // Access the button using pointer syntax
    buttonflag = true;
}

void printgui(){
    // Create a new screen
    mainScreen = lv_obj_create(NULL);
    // Create a new button and label on the screen
    button = lv_button_create(mainScreen);
    label = lv_label_create(mainScreen);

    // Configure button
    lv_obj_set_size(button, 100, 50); //set the button size
    lv_obj_align(button, LV_ALIGN_CENTER, 0, 0); // align the button on the screen
    lv_obj_add_event_cb(button, buttonClicked, LV_EVENT_CLICKED, NULL);
    // Configure button text
    lv_label_set_text(label, "Hello World");
    if (buttonflag){
        lv_label_set_text(label, "Button Clicked");
    }
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0); // align the label on the screen
    // Load the screen
    lv_screen_load(mainScreen);
}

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
    
    pros::lcd::print(2, "H Enc Dist: %f", double(horizontalPod.get_position())/36000 * 6.2832);
    pros::lcd::print(3, "Avg Motor Temp: %f", (leftMotors.get_temperature()+rightMotors.get_temperature())/2);
    pros::lcd::print(4, "Lift Motor Temp: %f", lift.get_temperature());
    pros::lcd::print(5, "Claw Motor Temp: %f", claw.get_temperature());
}

void printController(){
    master.print(0, 0, "Imu: %f", imu.get_rotation());
    pros::delay(50);
    master.print(1, 0, "X: %f", global.x);
    pros::delay(50);
    master.print(2, 0, "Y: %f", global.y);
}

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
}

// ! For documentation: This is a test for the gui
void guiTest(){
    // Executes the gui test
    state = 3;
    // Ends the llemu which cannot run wile lvgl is running
    pros::lcd::shutdown();
}

// This handles the gui state
int count = 0;
void updateScreen(){

    // TODO - create state manager to contain custom gui

    // TODO - create state to display data recorder information
    // TODO - create state to display odometry data
    // TODO - create state to display homescreen

    if (state == 0){
        // Switch to competiton screen
        printCompetitionMode();
        printController();
        // Disables left lcd button
        pros::lcd::register_btn0_cb(NULL);
        // ! for gui documentation: disables right lcd button
        pros::lcd::register_btn2_cb(NULL);
    } else if (state == 1){
        // Switch to testing screen
        printTestingMode();
        pros::lcd::register_btn0_cb(collectTestDataTask);
        // ! for gui documentation: enables gui testing button
        pros::lcd::register_btn2_cb(guiTest);
    } else if (state == 3){ // ! for gui documentation: This is a test for the gui
        // Switch to gui test screen
        pros::lcd::print(0, "Gui test screen"); // this should not show if llemu shuts down correctly
        printgui();
    }

    // Look in the terminal to see when brain crashes occour
    printf("Brain running \n");
    // Animation indicates whether the brain has crashed or not without terminal
    count++;
    if (count >10){
        count = 0;
    } else if (count >5){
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
        master.clear();
        pros::delay(50); // delay so controller prints properly
    }
    return 1;
}