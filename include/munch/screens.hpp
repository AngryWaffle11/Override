#pragma once

#include "liblvgl/misc/lv_area.h"
#include "main.h" // IWYU pragma: keep
#include "munch/ui.hpp"

// Globals
inline int state = 0;
// This is a waiting screen for global screen objects to be placed on other screens
inline lv_obj_t * buffer = lv_obj_create(NULL);
// Set the animation
inline uianimation crashIndicator(buffer, LV_ALIGN_BOTTOM_RIGHT, -25, 15);
// Create a backdrop to go behind the buttons
inline lv_obj_t * buttonBackdrop = lv_obj_create(buffer);

// Main screen:
inline lv_obj_t * mainScreen = lv_obj_create(NULL);
inline const int MAIN_SCREEN = 0;
void formatMainScreen();
void printMainScreen();
// Create a text container to display odometry data
inline uitext performanceData(mainScreen, 5, -5, 340, 230);
// This button will be used to select a different screen
// It is alligned to the same position as it's backdrop
inline uibutton menuButton(mainScreen, "Menu", LV_ALIGN_TOP_RIGHT, -15, -15);
// This button will be used to switch to the terminal screen
inline uibutton terminalButton(mainScreen, "Terminal", LV_ALIGN_TOP_RIGHT, -15, -75);
// This button will be used to select autonomous routes
inline uibutton autonomousButton(mainScreen, "Autonomous", LV_ALIGN_TOP_RIGHT, -15, -135);

// Terminal
inline lv_obj_t * terminal = lv_obj_create(NULL);
inline const int TERMINAL = 1;
void formatTerminal();
void printTerminal();
// Create a text container to go behind the buttons
inline uitext printWindow(terminal, 5, -5, 340, 230);