#pragma once

#include "liblvgl/misc/lv_area.h"
#include "main.h" // IWYU pragma: keep
#include "munch/ui.hpp"

// Main screen:
inline lv_obj_t * mainScreen = lv_obj_create(NULL);
void formatMainScreen();
void printMainScreen();
// Create a text container to display odometry data
inline uitext performanceData(mainScreen, 5, -5, 340, 230);
// Create a backdrop to go behind the buttons
inline lv_obj_t * buttonBackdrop = lv_obj_create(mainScreen);
// This button will be used to select a different screen
// It is alligned to the same position as it's backdrop
inline uibutton menuButton(mainScreen, "Menu", LV_ALIGN_TOP_RIGHT, -15, -15);
// This button will be used to switch to the terminal screen
inline uibutton terminalButton(mainScreen, "Terminal", LV_ALIGN_TOP_RIGHT, -15, -75);
// This button will be used to select autonomous routes
inline uibutton autonomousButton(mainScreen, "Autonomous", LV_ALIGN_TOP_RIGHT, -15, -135);
// Set the animation
inline uianimation crashIndicator(mainScreen, LV_ALIGN_BOTTOM_RIGHT, -25, 15);