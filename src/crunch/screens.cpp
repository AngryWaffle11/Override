#include "main.h" // IWYU pragma: keep
#include "munch/screens.hpp"
#include "munch/vars.hpp"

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
}