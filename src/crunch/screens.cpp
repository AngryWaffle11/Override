#include "liblvgl/core/lv_obj.h"
#include "liblvgl/core/lv_obj_style_gen.h"
#include "main.h" // IWYU pragma: keep
#include "munch/screens.hpp"
#include "munch/vars.hpp"

/*
void enterTerminal(lv_event_t * e){
    state = TERMINAL;
}
void formatMainScreen(){
    // Make screen
    // Create a backdrop to go behind the buttons
    lv_obj_t * buttonBackdrop = lv_obj_create(mainScreen);
    // This button will be used to open a menu screen
    // It is alligned to the same position as it's backdrop
    uibutton menuButton(mainScreen, "Menu", LV_ALIGN_TOP_RIGHT, -15, -15);
    // This button will be used to switch to the terminal screen
    uibutton terminalButton(mainScreen, "Terminal", LV_ALIGN_TOP_RIGHT, -15, -75);
    // This button will be used to select autonomous routes
    uibutton autonomousButton(mainScreen, "Autonomous", LV_ALIGN_TOP_RIGHT, -15, -135);

    // Set main screen background color to cherry blossom pink: ffb7c5
    lv_obj_set_style_bg_color(mainScreen, CHERRY_PINK, LV_PART_MAIN);
    // Set button backdrop background color to iron: 48494B
    lv_obj_set_style_bg_color(buttonBackdrop, IRON, LV_PART_MAIN);
    // Set backdrop size to 100x200
    lv_obj_set_size(buttonBackdrop, 120, 230);
    // Align the backdrop to the top right of the screen
    lv_obj_align(buttonBackdrop, LV_ALIGN_TOP_RIGHT, -5, 5);
    lv_obj_set_style_radius(buttonBackdrop, 10, LV_PART_MAIN); // round corners
    // Set border color to iron: 48494B
    lv_obj_set_style_border_color(buttonBackdrop, IRON, LV_PART_MAIN);

    // Set button actions
    terminalButton.addAction(enterTerminal);
}
void printMainScreen(){
    // Get global objects
    crashIndicator.setParent(mainScreen);
    menuButton.setParent(mainScreen);
    // Load main screen
    lv_screen_load(mainScreen);

    // Add all text to the queue
    performanceData.bufferLine("Odometry Data: ");
    performanceData.bufferLine("X: %d", global.x);
    performanceData.bufferLine("Y: %d", global.y);
    performanceData.bufferLine(" ");
    performanceData.bufferLine("Heading: %d", -imu.get_rotation());
    performanceData.bufferLine("Drive Temp: %f", (leftMotors.get_temperature()+rightMotors.get_temperature())/2);
    performanceData.bufferLine("Lift Temp: %f", lift.get_temperature());
    performanceData.bufferLine("Claw Temp: %f", claw.get_temperature());

    // display all queued text
    performanceData.refresh_text();
    crashIndicator.countTick();
}

void formatTerminal(){
    // Set background color to cherry pink
    lv_obj_set_style_bg_color(terminal, CHERRY_PINK, LV_PART_MAIN);
}
void printTerminal(){
    // Load terminal
    lv_screen_load(terminal);


} */