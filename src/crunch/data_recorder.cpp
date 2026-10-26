/**
 * @file data_recorder.cpp
 * @author Logan Glover
 * @brief All code and logic for recording sensor data is stored here. This file also controls the state of the data recorder
 * @version 0.1
 * @date 2026-08-14
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "munch/vars.hpp"
#include "munch/data_recorder.hpp"

using namespace pros;

// This is the early prototype right now. This will be more modular in the future
// This records the torque on both sides of the drivetrain

Motor l1(-10);
Motor l2(-9);
Motor l3(-8);
Motor r1(20);
Motor r2(19);
Motor r3(18);

int collectTestData(){
    // Tell gui that we are recording data
    recording = true;

    // Clear the sensor data array
    for (int i = 0; i < 6; i++){
        sensorData[i] = 0;
    }

    // Move drive motors
    leftMotors.move(127);
    rightMotors.move(127);
    // Allow motors to overcome static friction
    delay(500);
    // Collect data from each sensor and replace the old value if it is the max
    for (int i = 0; i < 40; i++){
        sensorValue = l1.get_torque();
        if (sensorValue > sensorData[0]){
            sensorData[0] = sensorValue;
        }
        sensorValue = l2.get_torque();
        if (sensorValue > sensorData[1]){
            sensorData[1] = sensorValue;
        }
        sensorValue = l3.get_torque();
        if (sensorValue > sensorData[2]){
            sensorData[2] = sensorValue;
        }
        sensorValue = r1.get_torque();
        if (sensorValue > sensorData[3]){
            sensorData[3] = sensorValue;
        }
        sensorValue = r2.get_torque();
        if (sensorValue > sensorData[4]){
            sensorData[4] = sensorValue;
        }
        sensorValue = r3.get_torque();
        if (sensorValue > sensorData[5]){
            sensorData[5] = sensorValue;
        }
        // Get average
        averageSensorData = 
        (sensorData[0]+sensorData[1]+sensorData[2]+sensorData[3]+sensorData[4]+sensorData[5])/6;

        delay(10);
    }
    // Tell gui that we are done recording data
    leftMotors.brake();
    rightMotors.brake();
    recording = false;

    return 1;
}