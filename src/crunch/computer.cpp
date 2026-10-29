#include "munch/vars.hpp"

// Signnum function returns positive or negative one depending on the sign of the value
short sgn(auto value){
    if (value == 0){
        return 1;
    } else {
        return -value/fabs(value);
    }
}

// Clamps the value to a max value
auto clamp(auto value, auto max){
    short sign = sgn(value);
    if (fabs(value) > max){
        // Clamps to the negative value if value is negative
        return max * sign;
    } else {
        // Return the value if it is not needed to be clamped
        return value;
    }
}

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

    // Clamp to prevent an extremely large integral wind up.
    integral = clamp(integral, INTEGRAL_CAP);
    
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
float calculateCurve(float setx, float sety){
    static const int LOOK_AHEAD_DISTANCE = 10; // look ahead distance is 10 inches

    // Get path slope and angle
    float mPath = (sety-global.y)/(setx-global.x); // slope form equation
    float pathTheta = atan(mPath); // inverse tangent of slope gets angle

    // Find the angle of the line perpendicular to the robot's line
    float mInverseRobot = -1/tan(global.theta);
    float inverseRobotLine = atan(mInverseRobot);

    // Find horizontal distance to path
    float Lx = fabs(cos(pathTheta - inverseRobotLine) * LOOK_AHEAD_DISTANCE);

    // Figure out what side of the path the robot is on
    short side = sgn(sin(global.theta) * (setx - global.x) - cos(global.theta) * (sety - global.y));

    // Find curvature
    float k = (2 * Lx) / (LOOK_AHEAD_DISTANCE * LOOK_AHEAD_DISTANCE) * side;

    // Return the curvature to be used in motion functions
    return k;
}

// Tune pid for pure pursuit
Pid_Tuning linearPid = {1.0, 0.0, 0.0};

void moveToPoint(float setx, float sety){
    float integral = 0;
    const float INTEGRAL_RANGE = 5;
    const float INTEGRAL_CAP = 25/linearPid.ki; // this prevents integral windup
    while (true){
        // Find linear distance to point
        float distance = sqrt((setx-global.x)*(setx-global.x) + (sety-global.y)*(sety-global.y));

        // Find error: setpoint is for distance to be 0 so is equal to distance - 0
        float error = distance;
        // Get previous error
        float prevError = error;
        // Find derivative
        float derivative = error - prevError;
        // Find integral
        if (fabs(error) < INTEGRAL_RANGE){
            integral += error;
        }
        // clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, INTEGRAL_CAP);
        // Perform main linear calculation for output
        float linearOutput = linearPid.kp * error + linearPid.ki * integral + linearPid.kd * derivative;
        // Clamp linear output to the max motor voltage of 127
        linearOutput = clamp(linearOutput, 127);

        // Get angular output
        float angularOutput = 127((2 - trackWidth * calculateCurve(setx, sety))/2);

        // Initiate motor movement
        leftMotors.move(linearOutput);
        rightMotors.move(linearOutput);
    }
}