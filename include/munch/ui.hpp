#pragma once

#include "liblvgl/core/lv_obj.h"
#include "liblvgl/core/lv_obj_pos.h"
#include "liblvgl/core/lv_obj_tree.h"
#include "liblvgl/misc/lv_area.h"
#include "main.h" // IWYU pragma: keep
#include <cstring> // For strcat
#include "munch/vars.hpp"

class uibutton {
private:
    // This will store a C++ function
    std::function<void(lv_event_t * e)> action;

    static void lvgl_event_bridge(lv_event_t * e){
        // Retrieve 'this' pointer passed via user_data
        uibutton * btn_instance = static_cast<uibutton*>(lv_event_get_user_data(e));

        // Safely call the action stored inside of that uibutton instance
        if (btn_instance && btn_instance->action){
            btn_instance->action(e); // call the stored function
        }
    }
public:
    lv_obj_t * button;
    lv_obj_t * label;

    // Constructor for a button
    uibutton(lv_obj_t * parent, const char * text, lv_align_t alignment, int x, int y){
        // Create a new button object and label object
        button = lv_button_create(parent);
        lv_obj_set_size(button, 100, 50); //set the button size
        // Set the default color of the button to cherry blossom pink: FFB7C5
        lv_obj_set_style_bg_color(button, lv_color_hex(0xFFB7C5), LV_PART_MAIN);
        lv_obj_align(button, alignment, x, -y); // align the button on the screen
        label = lv_label_create(button); // Put a label on the button
        lv_label_set_text(label, text); // Set the text of the label
        // Align the label to the center of the button
        lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
        // Set text color to iron: 48494B
        lv_obj_set_style_text_color(label, lv_color_hex(0x48494B), LV_PART_MAIN);
    };

    // Constructor for a button
    uibutton(const char * text, lv_align_t alignment, int x, int y){
        // Create a new label object
        lv_obj_set_size(button, 100, 50); //set the button size
        // Set the default color of the button to cherry blossom pink: FFB7C5
        lv_obj_set_style_bg_color(button, lv_color_hex(0xFFB7C5), LV_PART_MAIN);
        lv_obj_align(button, alignment, x, -y); // align the button on the screen
        label = lv_label_create(button); // Put a label on the button
        lv_label_set_text(label, text); // Set the text of the label
        // Align the label to the center of the button
        lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
        // Set text color to iron: 48494B
        lv_obj_set_style_text_color(label, lv_color_hex(0x48494B), LV_PART_MAIN);
    };

    void setParent(lv_obj_t * parent){
        lv_obj_set_parent(button, parent);
    }

    // This adds a listener to the button. The function needs to have lv_event_t * e as the only parameter.
    void addAction(std::function<void(lv_event_t * e)> cb){
        this->action = cb;

        lv_obj_add_event_cb(button, lvgl_event_bridge, LV_EVENT_CLICKED, this);
    }
};

class uitext {
    private:
    lv_obj_t * textContainer;
    lv_obj_t * backdrop; // this is a rectangle that will be behind the text
    char textBuffer[1000]; // buffer holds all of the text to be displayed

    public:
    // Constructor for a text container
    uitext(lv_obj_t * parent, int x, int y, int width, int height){
        // Initialize the label and backdrop that holds the text.
        backdrop = lv_obj_create(parent);
        textContainer = lv_label_create(parent);
        lv_obj_set_size(backdrop, width, height); // set the size of the backdrop
        // Set the background color to iron: 48494B
        lv_obj_set_style_bg_color(backdrop, lv_color_hex(0x48494B), LV_PART_MAIN);
        // Set text color to cherry blossom pink: FFB7C5
        lv_obj_set_style_text_color(textContainer, lv_color_hex(0xFFB7C5), LV_PART_MAIN);
        // Give backdrop rounded corners
        lv_obj_set_style_radius(backdrop, 10, LV_PART_MAIN);
        // Aligns the label and backdrop to the desired offset.
        lv_obj_align(textContainer, LV_ALIGN_TOP_LEFT, x+10, -y+10);
        lv_obj_align(backdrop, LV_ALIGN_TOP_LEFT, x, -y);
        // Set backdrop border to be iron: 48494B
        lv_obj_set_style_border_color(backdrop, lv_color_hex(0x48494B), LV_PART_MAIN);

        textBuffer[0] = '\0'; // Initialize the buffer to be empty
    }

    // This adds a line of text to be stacked inside textContainer
    void bufferLine(const char * format, auto value){
        // buffer holds 50 characters in each line.
        char preBuffer[150] = "\0";
        char buffer[150] = "\0";
        lv_point_t textSize;

        // This formats the text and value together as a string and stores it in preBuffer.
        snprintf(preBuffer, sizeof(preBuffer), format, value);
        // This adds every character and adds newlines to keep the text contained.
        for(int character = 0; character < sizeof(preBuffer); character++){
            short newLineCount = 0;
            // End the loop if the end of the string is reached
            if (preBuffer[character] == '\0') break;

            // Add the current character to the buffer
            buffer[character + newLineCount] = preBuffer[character];
            // Check to see if the line is longer than needed
            lv_text_get_size(&textSize, buffer, lv_obj_get_style_text_font(textContainer, LV_PART_MAIN), 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
            if (textSize.x > lv_obj_get_width(backdrop) - 15){
                // If the line is too long, add a newline character and reset the buffer
                buffer[character + newLineCount] = '\n'; // adds a newline character to the end of the buffer
                buffer[character + newLineCount + 1] = preBuffer[character]; // add the current character to the next line
                newLineCount+=2; // Increment newLineCount to account for the added newline
            }
        }

        // Add the new line to the text that needs to be displayed
        try { // Can crash if char array is too small. This will prevent a crash.
            // Adding strings is called concatenation.
            strcat(textBuffer, buffer);
            strcat(textBuffer, "\n"); // Add a newline character to separate lines
        } catch (const std::exception& e) {
            // Handle the error (e.g., log it, throw a custom exception, etc.)
            printf("Error adding line to text buffer: %s\n", e.what());
        }
    }

    // Prints a line of text without needing a format string.
    void bufferLine(const char * text){
        // buffer holds 50 characters in each line.
        char preBuffer[150] = "\0";
        char buffer[150] = "\0";
        lv_point_t textSize;

        // This formats the text and value together as a string and stores it in preBuffer.
        snprintf(preBuffer, sizeof(preBuffer), "%s", text);
        short newLineCount = 0;
        // This adds every character and adds newlines to keep the text contained.
        for(int character = 0; character < sizeof(preBuffer); character++){
            // End the loop if the end of the string is reached
            if (preBuffer[character] == '\0') break;

            // Add the current character to the buffer
            buffer[character + newLineCount] = preBuffer[character];
            // Check to see if the line is longer than needed
            lv_text_get_size(&textSize, buffer, lv_obj_get_style_text_font(textContainer, LV_PART_MAIN), 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
            if (textSize.x > lv_obj_get_width(backdrop) - 15){
                // If the line is too long, add a newline character
                buffer[character + newLineCount] = '\n'; // adds a newline character to the end of the buffer
                newLineCount+=1; // Increment newLineCount to account for the added newline
                buffer[character + newLineCount] = preBuffer[character]; // add the current character to the next line
            //    newLineCount+=1; // Increment newLineCount to account for the added character
            }
        }

        // Add the new line to the text that needs to be displayed
        try { // Can crash if char array is too small. This will prevent a crash.
            // Adding strings is called concatenation.
            strcat(textBuffer, buffer);
            strcat(textBuffer, "\n"); // Add a newline character to separate lines
        } catch (const std::exception& e) {
            // Handle the error (e.g., log it, throw a custom exception, etc.)
            printf("Error adding line to text buffer: %s\n", e.what());
        }
    }

    // This refreshes the text container to display the full text
    void refresh_text(){
        // set the text of the label to the character array that holds all of the text
        lv_label_set_text(textContainer, textBuffer);
        textBuffer[0] = '\0'; // Clear the buffer after refreshing
    }
};

class uianimation {
    private:
    lv_obj_t * icon;
    short ticks = 0; // This counts until the next frame update
    const short TICKS_PER_FRAME = 5; // This is how many ticks it takes to update the frame
    const short SIZE = 25;
    short frame = 5; // This is the current frame of the animation
    lv_align_t alignment; // This is the alignment of the icon
    short x, y; // Position coordinates for the icon
    bool reverseAnimation = false;

    void printFrame(short frame){
        // Change the frame based on the current frame count
        if (frame == 1){
            lv_obj_align(icon, alignment, x-10, y);
        } else if (frame == 2){
            lv_obj_align(icon, alignment, x-9, y);
        } else if (frame == 3){
            lv_obj_align(icon, alignment, x-7, y);
        } else if (frame == 4){
            lv_obj_align(icon, alignment, x-3, y);
        } else if (frame == 5){
            lv_obj_align(icon, alignment, x, y);
        } else if (frame == 6){
            lv_obj_align(icon, alignment, x+3, y);
        } else if (frame == 7){
            lv_obj_align(icon, alignment, x+7, y);
        } else if (frame == 8){
            lv_obj_align(icon, alignment, x+9, y);
        } else if (frame == 9){
            lv_obj_align(icon, alignment, x+10, y);
        }
    }

    public:
    // This is a variable that can slow or speed up the animation
    const short SPEED = 1;
    // Constructor for an animation
    uianimation(lv_obj_t * parent, lv_align_t alignment, short x, short y){
        // This defines the position
        this->alignment = alignment;
        this->x = x;
        this->y = -y;

        icon = lv_obj_create(parent);
        lv_obj_set_size(icon, SIZE, SIZE);
        lv_obj_align(icon, alignment, x, y);
        // Set icon color to cherry blossom pink: FFB7C5
        lv_obj_set_style_bg_color(icon, CHERRY_PINK, LV_PART_MAIN);
        lv_obj_set_style_border_color(icon, CHERRY_PINK, LV_PART_MAIN);
    }

    void setParent(lv_obj_t * parent){
        lv_obj_set_parent(icon, parent);
    }

    void countTick(){
        ticks++;
        // scale ticks to speed
        ticks = ticks * SPEED;
        if (ticks >= TICKS_PER_FRAME){
            ticks = 0;
            if (reverseAnimation){
                frame--;
            } else {
                frame++;
            }
            
            // Rewind frames if at the end of animation
            if (frame > 8){
                reverseAnimation = true;
            }
            if (frame < 2){
                reverseAnimation = false;
            }
        }
        printFrame(frame);
    }
};