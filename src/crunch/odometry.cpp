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
#include <math.h>

// Settings
const float WHEELCIRCUMFERENCE = 6.1742; // ! changed to 6.17422 from 6.1642 from the original 6.2832 based on tuning
const float HORIZONTALENCODERDISTANCE = -2.75; // set h encoder distance from pivot point to 6 inches

Position pivotGlobal = {0, 0, 0};

bool settingPosition = false;

float scaleTheta(float theta){
    return theta * IMU_SCALE;
}

// This gets the lateral distance in inches based off of wheel encoders
double getDriveDistance(){
    float sv = (leftMotors.get_position(1)+leftMotors.get_position(2)+rightMotors.get_position(0)+rightMotors.get_position(1))/4;
    float verticalDist = sv*(DRIVETRAIN_TRACKING_CONSTANT); // convert encoder units to turns
    return verticalDist;
}

float wrapTheta(float theta){
    while (true){
        if (theta < 0){
            theta += 2*M_PI;
        } else if (theta > 2*M_PI){
            theta -= 2*M_PI;
        } else {
            break;
        }
    }
    return theta;
}

// This is the local offset that the robot tracks from.
Position trackingCenter = {0, 0, 0};
Position trackingCenterBuffer = trackingCenter;

void changeTrackingCenter(Position newCenter){
    // This changes the tracking center of the robot to a new point
    trackingCenterBuffer = newCenter;
}

// Set the position of the robot and account for the tracking point
void setPosition(float x, float y, float theta){
    settingPosition = true;
    imu.set_rotation(-theta * (180/M_PI));
    // Use theta in radians, the native unit for trig in c++
    pivotGlobal.x = x - (trackingCenter.x*cos(theta) - trackingCenter.y*sin(theta));
    pivotGlobal.y = y - (trackingCenter.y*cos(theta) + trackingCenter.x*sin(theta));
    settingPosition = false;
}

// Odometry is updated in main using this function
void updateOdometry(){
    // Define local variables used for odom
    Position local = {0, 0, 0};
    static double prevHeading = 0;
    static double prevPosV = 0;
    static double prevPosH = 0;
    trackingCenter = trackingCenterBuffer;

    // Get sensor values
    float headingDeg = scaleTheta(-imu.get_rotation()); // heading in degrees for brain screen
    float heading = headingDeg*(M_PI / 180); // heading in radians for calculations
    float verticalDist = getDriveDistance(); // convert encoder units to turns
    float horizontalDist = horizontalPod.get_position()/36000.0; // convert encode units to turns

    // Get change in encoder distance
    double deltasv = double(verticalDist - prevPosV);
    double deltash = double(horizontalDist - prevPosH) * WHEELCIRCUMFERENCE;
    // Get change in heading
    double deltaTheta = heading-prevHeading;

    // Get previous values
    prevHeading = heading;
    prevPosV = verticalDist;
    prevPosH = horizontalDist;

    // Use linear method if deltaTheta is 0
    if (fabs(deltaTheta) < 0.00001){
        // Get sideways movement: distance - arc caused by rotation
        local.x = deltasv;
        // Get forwards movement
        local.y = deltash;
    }
    // Use arc method if deltaTheta is anything other than 0
    else {
        // Get radius
        float radius_v = deltasv/deltaTheta;
        // Get from forwards movement
    //    local.x = radius*sin(deltaTheta);
    //    local.y = radius - radius*cos(deltaTheta);

        // Recollect new radius
    //    radius = (deltash - (HORIZONTALENCODERDISTANCE * deltaTheta)) / deltaTheta;
        float radius_h = (deltash / deltaTheta) - HORIZONTALENCODERDISTANCE;
        // Get from strafing movement
    //    local.x -= radius - radius*cos(deltaTheta);
    //    local.y += radius*sin(deltaTheta);
        // ! new local calculations using chord aproximations
        double chordScale = 2.0 * sin(deltaTheta/2.0);
        local.x = chordScale * radius_v;
        local.y = chordScale * radius_h;
    }

    // Use average heading for more accuracy on high speed turns
    double averageHeading = heading - (deltaTheta / 2.0);


    // Accumulate global position of the robot's pivot point
    pivotGlobal.x += local.x*cos(averageHeading) - local.y*sin(averageHeading);
    pivotGlobal.y += local.x*sin(averageHeading) + local.y*cos(averageHeading);

    // Add the offset of the tracking point
    global.x = pivotGlobal.x + (trackingCenter.x*cos(averageHeading) - trackingCenter.y*sin(averageHeading));
    global.y = pivotGlobal.y + (trackingCenter.y*cos(averageHeading) + trackingCenter.x*sin(averageHeading));
    global.theta.radians = heading; // use this for consistent heading throughout all code
    global.theta.average = averageHeading; // use for external odom calculations
    global.theta.degrees = headingDeg;
    global.theta.wrapped = wrapTheta(heading);
    global.theta.wrappedReversed = wrapTheta(heading - M_PI);

    // Delay to let robot refresh
    pros::delay(10);
}

int runOdom(){
    trackingCenter = frontClaw; // set tracking center to front claw position  
    while (true){
        if (!settingPosition){
            updateOdometry();
        }
    }
    return 1;
}

// initialize odom sensors
void initialize_odom(){
    //verticalPod.set_position(0);
    horizontalPod.set_position(0);
    imu.set_rotation(0);

    pros::Task RUNODOM(runOdom);
}