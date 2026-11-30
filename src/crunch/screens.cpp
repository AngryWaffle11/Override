#include "liblvgl/core/lv_obj.h"
#include "liblvgl/core/lv_obj_style_gen.h"
#include "main.h" // IWYU pragma: keep
#include "munch/screens.hpp"
#include "munch/vars.hpp"

void enterTerminal(lv_event_t * e){
    state = TERMINAL;
}
void enterAutonSelector(lv_event_t * e){
    state = AUTON_SELECTOR;
}
void formatMainScreen(){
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
    autonomousButton.addAction(enterAutonSelector);
}
void printMainScreen(){
    // Get global objects
    lv_obj_set_parent(buttonBackdrop, mainScreen);
    lv_obj_move_to_index(buttonBackdrop, 0); // move backdrop behind buttons
    crashIndicator.setParent(mainScreen);
    menuButton.setParent(mainScreen);
    // Load main screen
    lv_screen_load(mainScreen);

    // Add all text to the queue
    performanceData.bufferLine("Odometry Data:");
    // performanceData.bufferLine("X: {}", global.x);
    // performanceData.bufferLine("Y: %f", global.y);
    // performanceData.bufferLine("Heading: %f", global.theta);
    // if (autonIndex >= 0 && autonIndex < sizeof(autonNames)){
    //     performanceData.bufferLine("Current Autonomous: %s", autonNames[autonIndex]);
    // } else {
    //     performanceData.bufferLine("|| ! Testing Auto Selected ! ||");
    // }
    // performanceData.bufferLine("Vision obj count: %d", clawCam.get_object_count());
    // performanceData.bufferLine("Vision obj X: %d", clawCam.get_object(0).object.color.xoffset);
    // performanceData.bufferLine("VisionCorrection: %d", visionCorrection);
    // performanceData.bufferLine(" ");
    // performanceData.bufferLine("Drive Temp: %f", (leftMotors.get_temperature()+rightMotors.get_temperature())/2);
    // performanceData.bufferLine("Lift Temp: %f", lift.get_temperature());
    // performanceData.bufferLine("Claw Temp: %f", claw.get_temperature());

    // display all queued text
    performanceData.refresh_text();
    // Update animation
    crashIndicator.countTick();
}

void formatTerminal(){
    // Set background color to cherry pink
    lv_obj_set_style_bg_color(terminal, CHERRY_PINK, LV_PART_MAIN);
}
void printTerminal(){
    // Get global objects
    lv_obj_set_parent(buttonBackdrop, terminal);
    lv_obj_move_to_index(buttonBackdrop, 0); // move backdrop behind buttons
    crashIndicator.setParent(terminal);
    // Load terminal
    lv_screen_load(terminal);

    const std::string labels[] = {"sigma, specifically of the most skibidi type, are the backbone of white collar societies.",
         "skibidi", "alpha mogger"};
    for (std::string label : labels){
        printWindow.bufferLine("{}", label);
    }
    printWindow.bufferLine("Done!");

    printWindow.refresh_text();

    crashIndicator.countTick();
}

void selectNextAuton(lv_event_t * e){
    autonIndex++;
    // There are only 2 auton routes atm
    if (autonIndex > 1){
        autonIndex = 0;
    }
}
void selectAuton(lv_event_t * e){
    // Go back to main screen after selecting autonomous
    state = MAIN_SCREEN;
}
void formatAutonSelector(){
    // Set background color to cherry pink
    lv_obj_set_style_bg_color(autonSelector, CHERRY_PINK, LV_PART_MAIN);

    // Set button actions
    nextButton.addAction(selectNextAuton);
    selectAutonButton.addAction(selectAuton);
}
void printAutonSelector(){
    // Get global objects
    lv_obj_set_parent(buttonBackdrop, autonSelector);
    lv_obj_move_to_index(buttonBackdrop, 0); // move backdrop behind buttons
    crashIndicator.setParent(autonSelector);
    menuButton.setParent(autonSelector);

    // display the auton selector screen
    lv_screen_load(autonSelector);

    // Print autonomous names and descriptions
    // Check to see if the autonIndex is valid
    if (autonIndex < 0 || autonIndex >= sizeof(autonNames)){
        autonIndex = 0; // reset to first autonomous if invalid
    } else {
        // This line prints every part of the description without multiple buffer calls
        autonList.bufferLine("{}", autonDescription[autonIndex]);
    }

    autonList.refresh_text();

    // Tick crash indicator
    crashIndicator.countTick();
}