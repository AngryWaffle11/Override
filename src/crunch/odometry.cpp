/**
 * @file odometry.cpp
 * @author Logan Glover loganglover11@outlook.com
 * @brief Odometry logic is here
 * @version 0.1
 * @date 2026-08-12
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "munch/vars.hpp"

// Settings
const float WHEELCIRCUMFERENCE = 6.2832;
const float HORIZONTALENCODERDISTANCE = 1; // set h encoder distance from pivot point to 1 inch

// Odometry is updated in main using this function
void updateOdometry(){
    // Define local variables used for odom
    static Position local;
    static double prevHeading;
    static double prevPosV;
    static double prevPosH;

    // Get sensor values
    float heading = imu.get_rotation()*(M_PI / 180); // heading in radians
    float verticalDist = verticalPod.get_position()/36000.0; // convert encoder units to turns
    float horizontalDist = horizontalPod.get_position()/36000.0; // convert encode units to turns

    // Get change in encoder distance
    double deltasv = double(verticalDist - prevPosV) * WHEELCIRCUMFERENCE;
    double deltash = double(horizontalDist - prevPosH) * WHEELCIRCUMFERENCE;
    // Get change in heading
    double deltaTheta = heading-prevHeading;

    // Get previous values
    prevHeading = heading;
    prevPosV = verticalDist;
    prevPosH = horizontalDist;

    // Use linear method if deltaTheta is 0
    if (fabs(deltaTheta) < 0.0001){
        // Get sideways movement: distance - arc caused by rotation
        local.y = deltash - (HORIZONTALENCODERDISTANCE * deltaTheta);
        // Get forwards movement
        local.x = deltasv;
    }
    // Use arc method if deltaTheta is anything other than 0
    else {
        // Get radius
        float radius = deltasv/deltaTheta;
        // Get from forwards movement
        local.x = radius*sin(deltaTheta);
        local.y = radius - radius*cos(deltaTheta);

        // Recollect new radius
        radius = (deltash - (HORIZONTALENCODERDISTANCE * deltaTheta)) / deltaTheta;
        // Get from strafing movement
        local.x -= radius - radius*cos(deltaTheta);
        local.y += radius*sin(deltaTheta);
    }

    // Translate to global cordinates
    global.x += local.x*cos(heading) - local.y*sin(heading);
    global.y += local.y*cos(heading) + local.x*sin(heading);
    global.theta = heading; // use this for consistent heading

    // Delay to let robot refresh
    pros::delay(20);
}

int runOdom(){
    while (true){
        updateOdometry();
    }
    return 1;
}

// initialize odom sensors
void initialize_odom(){
    verticalPod.set_position(0);
    horizontalPod.set_position(0);
    imu.set_rotation(0);

    pros::Task RUNODOM(runOdom);
}