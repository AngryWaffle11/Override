#include "munch/vars.hpp"

// TODO: Make tilt correction. target pos is -1.3

//TODO: Make claw auto lift

// Heading PID
Pid_Tuning headingPid{1.6, 1.0, 0.68};

void updateHeading(float setPoint){
    // Declare local variables
    float prevHeading=0, error, prevError, derivative, integral;
    const float INTEGRAL_CAP = 25/headingPid.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 10; // this is the range that integral kicks in +-20 degrees

    // Collect sensor values
    float heading = -imu.get_rotation();

    // Base calculations
    error = setPoint - heading;
    derivative = prevError-error;
    if (fabs(error) < INTEGRAL_RANGE){
        integral += error;
    }

    // Prevent an extremely large integral wind up.
    if (integral>INTEGRAL_CAP){
        integral = INTEGRAL_CAP;
    } else if (integral<-INTEGRAL_CAP){
        integral = -INTEGRAL_CAP;
    }
    
    // Scale everything to the output
    float output = headingPid.kp*error + headingPid.ki*integral + headingPid.kd*derivative;

    // Set the motors to react to the output
    leftMotors.move(output);
    rightMotors.move(-output);

    // Delay to give time to refresh
    pros::delay(20);
    prevHeading = imu.get_heading();
    prevError = error;
}

// Calculate turning curve using pure pursuit
float calculateCurve(float x, float y){
    static const int LOOK_AHEAD_DISTANCE = 10; // look ahead distance is 10 inches

    // Draw line from current position to point
    // Draw a normal line in the direction the robot is facing

    // compare lateral distance from line to the point

    return 0;
}