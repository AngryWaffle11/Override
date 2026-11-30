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
// Create a button to go back to main screen
inline uibutton mainMenuButton(terminal, "Main Menu", LV_ALIGN_TOP_RIGHT, -15, -75);
// Create scrolling buttons
inline uibutton upScrollButton(terminal, "Scroll Up", LV_ALIGN_TOP_RIGHT, -15, -15);
inline uibutton downScrollButton(terminal, "Scroll Down", LV_ALIGN_TOP_RIGHT, -15, -135);
// Create a text container to go on screen
inline uitext printWindow(terminal, 5, -5, 340, 230);

// Autonomous selector
inline lv_obj_t * autonSelector = lv_obj_create(NULL);
inline const int AUTON_SELECTOR = 2;
void formatAutonSelector();
void printAutonSelector();
inline const char * autonNames[3] = {"Close Side", "Skills", "New Skills"}; // this is the name of the currently selected autonomous
// This is an index that stores the currently selected autonomous descriptions
inline std::string autonDescription[3] = {
    "Score preload and the 2 closest stacks and end in midfield",
    "Score preload, 2 closest stacks, and score from matchloader",
    "Score preload, get stack on wall, score 2 closest stacks, and score from matchloader"
};
// Create a text container to show autonomous names and descriptions
inline uitext autonList(autonSelector, 5, -5, 340, 100);
// Create a button to select the currently highlighted autonomous
inline uibutton selectAutonButton(autonSelector, "Select", LV_ALIGN_TOP_RIGHT, -15, -75);
// Create a button to go to the next autonomous in the list
inline uibutton nextButton(autonSelector, "Next", LV_ALIGN_TOP_RIGHT, -15, -135);

inline lv_obj_t * pinkScreen = lv_obj_create(NULL);