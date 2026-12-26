#include "munch/vars.hpp"
#include "munch/odometry.hpp"
#include <cmath>

// Signnum function returns positive or negative one depending on the sign of the value
short sgn(auto value){
    if (value == 0){
        return 1;
    } else {
        return value/fabs(value);
    }
}

// Clamps the value to a max value
float clamp(auto value, auto max_value){
    short sign = sgn(value);
    if (fabs(value) > max_value){
        // Clamps to the negative value if value is negative
        return max_value * sign;
    } else {
        // Return the value if it is not needed to be clamped
        return value;
    }
}

// Zeros the lift and returns to where it was before
void homeLift(){
    int run_time = 0;
    int currentPosition = liftPosition;
    int prevLiftSpeed = maxLiftSpeed;
    maxLiftSpeed = 127;
    liftPosition = -3000; // this is a negative value to ensure the lift goes down all the way
    while(run_time < 2000){
        // Lower lift fully with one press
        if (liftLimit.get_value()==1){
            liftPosition = 0;
            lift.set_zero_position_all(0);
            break;
        }
        pros::delay(20);
        run_time += 20;
    }
    liftPosition = currentPosition; // reset lift position to what it was before
    maxLiftSpeed = prevLiftSpeed; // reset lift speed to what it was before
}

void setLiftPos(short position){
    liftPosition = liftPositions[armSide][armHeight][position - 1];
}

void waitForLift(int timeout){
    int run_time = 0;
    while (!liftPositioned && run_time < timeout){
        pros::delay(20);
        run_time += 20;
    }
}

void waitForArm(int timeout){
    int run_time = 0;
    while (!armPositioned && run_time < timeout){
        pros::delay(20);
        run_time += 20;
    }
}

void waitForClick(){
    while (!click){
        pros::delay(20);
    }
    click = false;
}

void press(int voltage, int timeout){
    leftMotors.move(voltage);
    rightMotors.move(voltage);
    int run_time = 0;
    while (run_time < timeout){
        pros::delay(20);
        run_time += 20;
    }
    leftMotors.brake();
    rightMotors.brake();
}

// Angular pid tuning
Pid_Tuning headingPid{4.0, 0.8, 0.22}; //old: {4.0, 0.3, 7.0};
// Pid tuning for turning to a point
Pid_Tuning pointTurnTuning{1.9, 0.3, 0.3};
// Pid tuning for turning to a point while in motion
Pid_Tuning moveTurnTuning{1.0, 0.0, 0.0};
// Linear pid tuning
Pid_Tuning linearPid{10.0, 0.3, 6.0}; // old: {12.0, 0.15, 5.6}
// Vision pid tuning
Pid_Tuning visionTuning{2.0, 0.0, 0.0};

float updateVisionGuidance(float setPoint){
    // Declare local variables
    float error, prevError, derivative, integral;
    const float INTEGRAL_CAP = 15/visionTuning.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 6; // this is the error range that integral kicks in
    const float DERIVATIVE_INTEGRAL_RANGE = 2000; // this is the minimum rate of change where integral can kick in
    const short MAX_POWER = 18; // This is the max % of power that this loop can use to turn the robot. domain: [1, 100]

    // Get object x
    for (int object = 0; object < clawCam.get_object_count(); object++){
        float pinX = clawCam.get_object(object).object.color.xoffset;
        if (clawCam.get_object(object).id == 1) break;
    }
    float pinX = clawCam.get_object(0).object.color.xoffset; // This needs to take the pin location from the camera

    // This is the raw distance the lift needs to travel
    error = setPoint - pinX;
    derivative = error - prevError;
    prevError = error;
    // Get integral
    if (fabs(error) < INTEGRAL_RANGE){
        if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
            integral += error;
        }
    }
    // Clamp to prevent an extremely large integral wind up.
    integral = clamp(integral, INTEGRAL_CAP);
    // zero integral when it crosses 0;
    if (fabs(error) < 3){
        integral = 0;
    }

    if (clawCam.get_object_count() < 1){
        // return 0 if no objects are found
        return 0;
    }

    float output = visionTuning.kp*error + visionTuning.ki*integral + visionTuning.kd*derivative;

    if (fabs(error) < 6){
        output = 0;
        leftMotors.brake();
        rightMotors.brake();
    }


 
    return clamp(output, MAX_POWER);
//    return 20 * sgn(output);
}

// Heading PID
int updateHeadingCounts = 0;
void updateHeading(float setPoint, int maxSpeed, int timeout, const char * comment, bool instantTimeout){
    updateHeadingCounts += 1;
    printf("    updateHeading %i // %s \n", updateHeadingCounts, comment);
    // Declare local variables
    float heading;
    float prevHeading=0, error =0, prevError =0, derivative =0, integral =0, output;
    const float INTEGRAL_CAP = 25/headingPid.ki; // this prevents integral windup
    const float INTEGRAL_RANGE = 5.0; // this is max error to where integral can kick in
    const float VISION_RANGE = 15.0; // this is the max error to where the vision can guide the robot (10 degrees)
    const float DERIVATIVE_INTEGRAL_RANGE = 360; // this is the rate of change where integral can kick in 360 essentially disables it
    const bool END_CONDITION = true; // This allows the function to end via end condition
    const float EXIT_RANGE = 0.7; // This is the range of error +- that the control loop will end
    const short EARLY_EXIT_TIME = 100; // this is how many ms the robot will wait to settle
    short run_time = 0; // counts for the function timeout
    short zero_time; // stores the time for end condition
    bool timing = false; // leave this be

    while (run_time < timeout){
        // Collect sensor values
        heading = global.theta.degrees;

        // Calculate values
        error = setPoint - heading;
        derivative = imu.get_gyro_rate().z;
        if (fabs(error) < INTEGRAL_RANGE){
            if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
                integral += error;
            }
        }

        // Clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, INTEGRAL_CAP);
        if (fabs(error)< 0.5){ // eliminates integral when extremely close to position
            integral = 0;
        }
        
        output = clamp(headingPid.kp*error + headingPid.ki*integral + headingPid.kd*derivative, maxSpeed);
        
        if (fabs(error)< 0.4){
            output = 0;
        }

        // Set the motors to react to the output
        leftMotors.move(-output);
        rightMotors.move(output);

        // Delay to give time to refresh
        pros::delay(20);
        prevHeading = heading;
        prevError = error;

        // Check end condition
        if (END_CONDITION) {
            if (fabs(error) < EXIT_RANGE) {
                // Exit immediately if instantTimeout is enabled
                if (instantTimeout) {
                    leftMotors.brake();
                    rightMotors.brake();
                    break;
                }

                // Start timer on the first loop inside EXIT_RANGE
                if (zero_time == 0) {
                    zero_time = run_time;
                }

                // Check if it has stayed in range long enough
                if (run_time - zero_time >= EARLY_EXIT_TIME) {
                    leftMotors.brake();
                    rightMotors.brake();
                    printf("!!!! Robot successfully ended within exit range!\n");
                    break;
                }
            } else {
                // Reset timer if the robot overshoots or leaves EXIT_RANGE
                zero_time = 0;
            }
        }
        pros::delay(20);
        run_time += 20;
    }
    // Add feedback in the terminal
    printf("Robot turned to %f degrees in %i ms \n", heading, run_time);
    printf("Setpoint was %.2f degrees\n", setPoint);
    printf("Robot was off by %f degrees \n", error);
    printf("\n"); // newline for terminal formatting

    // Stop motors if function ends early
    leftMotors.brake();
    rightMotors.brake();
}
int turnToPointCounts = 0;
// Convert heading offset to degrees and move as standard heading
void turnToPoint(float x, float y, int timeout, const char * comment, int direction, bool instantTimeout){
    printf("    turnToPoint %i // %s \n", turnToPointCounts, comment);
    // Declare local variables
    float error =0, prevError =0, derivative =0, integral =0, output;
    const float INTEGRAL_CAP = 25/headingPid.ki; // this prevents integral windup
    const float INTEGRAL_RANGE = 5.0; // this is max error to where integral can kick in
    const float VISION_RANGE = 15.0; // this is the max error to where the vision can guide the robot (10 degrees)
    const float DERIVATIVE_INTEGRAL_RANGE = 360; // this is the rate of change where integral can kick in 360 essentially disables it
    const bool END_CONDITION = true; // This allows the function to end via end condition
    const float EXIT_RANGE = 2; // This is the range of error +- that the control loop will end
    const short EARLY_EXIT_TIME = 100; // this is how many ms the robot will wait to settle
    short run_time = 0; // counts for the function timeout
    short zero_time; // stores the time for end condition
    bool timing = false; // leave this be

    if (abs(direction) != 1){
        direction = 1; // prevent invalid direction values
    }

    // This is the start of the loop
    while (run_time <= timeout){
        // Get the heading the robot needs to turn to in radians
        double pointTheta = atan2(y - global.y, x - global.x); // translate robot to (0,0)
        tempTheta = pointTheta * (180/M_PI);
        // This wraps pointTheta so that it is within [0, 2pi)
        if (pointTheta < 0){ // if pointTheta is negative
            pointTheta = (2*M_PI) + pointTheta;
        }
        if (direction == -1){
            // If the robot is moving backwards, add/subtract 180 degrees to the heading
            pointTheta += M_PI;
        }
        double currentHeading = global.theta.wrapped; // get odometry heading
        
        // Calculate pid
        error = atan2(sin(pointTheta - currentHeading), cos(pointTheta - currentHeading)) * (180/M_PI); // convert to degrees
        tempError = error;
        derivative = imu.get_gyro_rate().z; // get velocity of imu
        if (fabs(error) < INTEGRAL_RANGE){
            if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
                integral += error;
            }
        }
        // Clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, INTEGRAL_CAP);
        float output = error * pointTurnTuning.kp + integral * pointTurnTuning.ki + derivative * pointTurnTuning.kd;

        // This is the deadband of output power
        if (fabs(error)< 0.5){
            output = 0;
        }

        // Set motor voltage
        leftMotors.move(-output);
        rightMotors.move(output);

        // Check end condition
        if (END_CONDITION) {
            if (fabs(error) < EXIT_RANGE) {
                // Exit immediately if instantTimeout is enabled
                if (instantTimeout) {
                    leftMotors.brake();
                    rightMotors.brake();
                    break;
                }

                // Start timer on the first loop inside EXIT_RANGE
                if (zero_time == 0) {
                    zero_time = run_time;
                }

                // Check if it has stayed in range long enough
                if (run_time - zero_time >= EARLY_EXIT_TIME) {
                    leftMotors.brake();
                    rightMotors.brake();
                    printf("!!!! Robot successfully ended within exit range!\n");
                    break;
                }
            } else {
                // Reset timer if the robot overshoots or leaves EXIT_RANGE
                zero_time = 0;
            }
        } 
        run_time += 20;
        pros::delay(20); // delay to save resources
    }
    leftMotors.brake();
    rightMotors.brake();

    // Add feedback in the terminal
    printf("Robot turned to %f degrees in %i ms \n", global.theta.degrees, run_time);
    printf("Setpoint was (%.2f, %.2f)\n", x, y);
    printf("Robot was off by %f degrees \n", error);
    printf("\n"); // newline for terminal formatting
}

int moveToPointCounts = 0;
// Turn and move towards the point
void moveToPoint(float x, float y, int maxSpeed, int timeout, const char * comment, int direction, int minSpeed, bool instantTimeout){
    printf("    moveToPoint %i // %s \n", moveToPointCounts, comment);
    // Declare local variables
    float prevHeading=0, error =0, prevError =0, derivative =0, integral =0, output;
    const float ANGULAR_INTEGRAL_CAP = 25/headingPid.ki; // this prevents integral windup
    const float ANGULAR_INTEGRAL_RANGE = 5.0; // this is max error to where integral can kick in
    const float LINEAR_INTEGRAL_CAP = 25/linearPid.ki;
    const float LINEAR_INTEGRAL_RANGE = 5.0;
    const float VISION_RANGE = 15.0; // this is the max error to where the vision can guide the robot (10 degrees)
    const bool END_CONDITION = true; // This allows the function to end via end condition
    const float EXIT_RANGE = 0.7; // This is the range of error +- that the control loop will end
    const short EARLY_EXIT_TIME = 100; // this is how many ms the robot will wait to settle
    short run_time = 0; // counts for the function timeout
    short zero_time; // stores the time for end condition
    bool timing = false; // leave this be

    if (abs(direction) != 1){
        direction = 1; // prevent invalid direction values
    }

    // Get both legs of the triangle
    float a = (y-global.y);
    float b = (x-global.x);

    // Get the distance that needs to be traveled with pythagoras therom
    double setPoint = sqrt(a*a + b*b); // #pythagoras therom
    double encoderZero = getDriveDistance(); // gets drive distance in inches

    // This is the start of the loop
    while (run_time <= timeout){
        // Get the heading the robot needs to turn to in radians
        double pointTheta = atan2(y - global.y, x - global.x); // translate robot to (0,0)
        // This wraps pointTheta so that it is within [0, 2pi)
        if (pointTheta < 0){ // if pointTheta is negative
            pointTheta = (2*M_PI) + pointTheta;
        }
        double currentHeading = global.theta.wrapped; // get odometry heading
        if (direction == -1){
            // If the robot is moving backwards, add 180 degrees to the heading
            pointTheta += M_PI;
        }

        // Calculate angular pid
        error = atan2(sin(pointTheta - currentHeading), cos(pointTheta - currentHeading)) * (180/M_PI); // convert to degrees
        derivative = -imu.get_gyro_rate().z; // get velocity of imu
        if (fabs(error) < ANGULAR_INTEGRAL_RANGE){
            integral += error;
        }
        // Clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, ANGULAR_INTEGRAL_CAP);
        float angularOutput = error * moveTurnTuning.kp + integral * moveTurnTuning.ki + derivative * moveTurnTuning.kd;
        // This is the deadband of output power
        if (fabs(error)< 0.5){
            angularOutput = 0;
        }

        // Get linear distance with wheel encoders
        double distance = (getDriveDistance() - encoderZero) * direction; // multiply by direction to reverse if needed

        // Calculate linear pid
        error = setPoint - distance;
        derivative = error - prevError; // get negative velocity
        prevError = error; // store prev error
        if (fabs(error) < LINEAR_INTEGRAL_RANGE){
            integral += error;
        }
        // Clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, LINEAR_INTEGRAL_CAP);
        // Calculate linear output
        float linearOutput = error * linearPid.kp + integral * linearPid.ki + derivative * linearPid.kd;
        float maxTurn = maxSpeed;
        if (fabs(error) < 1.5){
            maxTurn = 0; // cut turning power when close to target
        } else if (fabs(error) <10){
            // Proportionately reduce turn power when approaching to target
            maxTurn = maxSpeed * (fabs(error)/10);
        }
        linearOutput = clamp(linearOutput, maxSpeed);
        linearOutput *= direction; // multiply linear output by direction to reverse if needed
        angularOutput = clamp(angularOutput, maxTurn);

        // Clamp minimum value
        if (fabs(linearOutput) < minSpeed){
            linearOutput = minSpeed * sgn(linearOutput);
        }

        // Set motor voltage
        leftMotors.move(linearOutput - angularOutput);
        rightMotors.move(linearOutput + angularOutput);

        // Check end condition
        if (END_CONDITION) {
            if (fabs(error) < EXIT_RANGE) {
                // Exit immediately if instantTimeout is enabled
                if (instantTimeout) {
                    leftMotors.brake();
                    rightMotors.brake();
                    break;
                }

                // Start timer on the first loop inside EXIT_RANGE
                if (zero_time == 0) {
                    zero_time = run_time;
                }

                // Check if it has stayed in range long enough
                if (run_time - zero_time >= EARLY_EXIT_TIME) {
                    leftMotors.brake();
                    rightMotors.brake();
                    printf("!!!! Robot successfully ended within exit range!\n");
                    break;
                }
            } else {
                // Reset timer if the robot overshoots or leaves EXIT_RANGE
                zero_time = 0;
            }
        } 

        run_time += 20; // increase timer
        pros::delay(20); // delay to save resources
    }
    leftMotors.brake();
    rightMotors.brake();
}

// Linear pid to drive in a direct line
int driveForCounts = 0; // used for debugging routes
void driveFor(float setpoint, int maxSpeed, int timeout, const char * comment, float addToExitRange, bool instantTimeout){
    driveForCounts +=1;
    printf("    driveFor %i // %s\n", driveForCounts, comment);
    // Declare local variables
    float prevHeading=0, error = 0, prevError = 0, derivative = 0, integral = 0;
    const float INTEGRAL_CAP = 25/linearPid.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 3; // this is the error range that integral kicks in
    const float DERIVATIVE_INTEGRAL_RANGE = 2.0; // this is the rate of change where integral can kick in
    bool END_CONDITION = true; // This allows the function to end via end condition
    const float EXIT_RANGE = 0.5 + addToExitRange; // This is the range of error +- that the control loop will end
    const short EARLY_EXIT_TIME = 100; // robot will exit if settled for 100ms
    int run_time = 0; // this counts for the timeout exit condition
    short zero_time = 0; // this stores the time for the exit condition
    bool timing = false;

    float origin = getDriveDistance();

    while (run_time < timeout){
        // Get sensor values
        float verticalDist = getDriveDistance();
        float distance = verticalDist - origin;
        xDistance = distance; // this is for printing on the controller

        // Get error
        error = setpoint - distance;
        // Get derivative
        derivative = prevError - error;
        // Get integral
        if (fabs(error) < INTEGRAL_RANGE){
            if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
                integral += error;
            }
        }
        // Clamp to prevent an extremely large integral wind up.
        integral = clamp(integral, INTEGRAL_CAP);
        // zero integral when it crosses 0;
        if (fabs(error) < 0.05){
            integral = 0;
        }

        // Perform main calculation
        float output = linearPid.kp*error + linearPid.ki*integral + linearPid.kd*derivative;
        clamp(output, maxSpeed); // prevent extremely large values

        int leftPower = clamp(output, maxSpeed);
        int rightPower = clamp(output, maxSpeed);

        // Set the motor voltage
        leftMotors.move(leftPower);
        rightMotors.move(rightPower);

        // Check end condition
        if (END_CONDITION){
            if (timing){
                // starts timer if not already started
                if (zero_time > 0) zero_time = run_time;
            }
            if (fabs(error) < EXIT_RANGE){
                timing = true;
                if (run_time - zero_time >= EARLY_EXIT_TIME){
                    if (fabs(error) < EXIT_RANGE){
                        // Stop motors and end the loop
                        leftMotors.brake();
                        rightMotors.brake();
                        printf("!!!! Robot successfully ended within exit range!\n");
                        break;
                    }
                } else {
                    timing = false;
                    zero_time = 0; // reset time origin
                }
            }
        }

        pros::delay(20);
        run_time += 20;
    }
    // Add feedback in the terminal
    printf("Robot drove %f inches in %i ms \n", setpoint - error, run_time);
    printf("Setpoint was %.3f inches\n", setpoint);
    printf("Robot was off by %f inches \n", error);
    printf("\n"); // newline for terminal format

    // Stop motors if code times out
    leftMotors.brake();
    rightMotors.brake();
}

// // Calculate turning curve using pure pursuit
// float calculateCurve1(float setx, float sety){
//     static const int LOOK_AHEAD_DISTANCE = 10; // look ahead distance is 10 inches

//     // Get path slope and angle
//     float mPath = (sety-global.y)/(setx-global.x); // slope form equation
//     float pathTheta = atan(mPath); // inverse tangent of slope gets angle

//     // Find the angle of the line perpendicular to the robot's line
//     float mInverseRobot = -1/tan(global.theta.radians);
//     float inverseRobotLine = atan(mInverseRobot);

//     // Find horizontal distance to path
//     float Lx = fabs(cos(pathTheta - inverseRobotLine) * LOOK_AHEAD_DISTANCE);

//     // Figure out what side of the path the robot is on
//     short side = sgn(sin(global.theta.raw) * (setx - global.x) - cos(global.theta.raw) * (sety - global.y));

//     // Find curvature
//     float k = (2 * Lx) / (LOOK_AHEAD_DISTANCE * LOOK_AHEAD_DISTANCE) * side;

//     // Return the curvature to be used in motion functions
//     return k;
// }

// float calculateCurve(float setx, float sety) {
//     // 1. Translate point relative to the robot's position
//     float dx = setx - global.x;
//     float dy = sety - global.y;

//     // 2. Rotate into the robot's local coordinate frame
//     float localX =  dx * cos(-global.theta.raw) - dy * sin(-global.theta.raw);
//     float localY =  dx * sin(-global.theta.raw) + dy * cos(-global.theta.raw);

//     // 3. Distance to the target point acts as our dynamic lookahead distance
//     float distance = sqrt(dx * dx + dy * dy);
//     if (distance <= 0.001f) return 0.0f;

//     // 4. Calculate curvature using the actual distance to the target
//     float lSquared = distance * distance;
//     float curvature = (2.0f * localY) / lSquared;

//     return curvature;
// }

// // Standard drive to a with linear pid using a linear equation
// void moveToPoint(float setx, float sety){
//     float prevError=0, integral = 0, sign = 1;
//     const float INTEGRAL_RANGE = 5;
//     const float INTEGRAL_CAP = 25/linearPid.ki; // this prevents integral windup
//     const int EXIT_RANGE = 3;
//     const bool EXIT_CONDITION = true; // this allows the loop to end when at the point
//     const short REFRESH_DELAY = 20; // refreshes every 20ms

//     // Scales slew to refresh delay
//     float slew = linearPid.slew * (REFRESH_DELAY/1000.0); // slew is in v/sec
//     float slewed = 0; // holds the max voltage as per acceleration

//     while (true){
//         // Find linear distance to point
//         float distance = sqrt((setx-global.x)*(setx-global.x) + (sety-global.y)*(sety-global.y));

//         // Find error: setpoint is for distance to be 0 so is equal to distance - 0
//         float error = distance;
//         // Find derivative
//         float derivative = error - prevError;
//         // Get previous error
//         prevError = error;
//         // Find integral
//         if (fabs(error) < INTEGRAL_RANGE){
//             integral += error;
//         }
//         // clamp to prevent an extremely large integral wind up.
//         integral = clamp(integral, INTEGRAL_CAP);
//         // Perform main linear calculation for output
//         float linearOutput = linearPid.kp * error + linearPid.ki * integral + linearPid.kd * derivative;
//         slewed += slew;
//         // Clamp linear output to the max motor voltage of 127
//         linearOutput = clamp(linearOutput, slewed);
//         linearOutput = clamp(linearOutput, 127);

//         // Get angular output
//         float k = calculateCurve(setx, sety);
//         float angularOutput = 127 - (127 * ((2 - trackWidth * k)/2));
//         if (k == 0) angularOutput = 0;

//         angularOutput = clamp(angularOutput, 127);

//         // Initiate motor movement
//         leftMotors.move(linearOutput - angularOutput);
//         rightMotors.move(linearOutput + angularOutput);

//         // Check proximity to the point for end condition
//         if (EXIT_CONDITION){
//             if (fabs(error) < EXIT_RANGE){
//                 pros::delay(0);
//                 if (fabs(error) < EXIT_RANGE){
//                     // Stop when close to the error
//                     leftMotors.brake();
//                     rightMotors.brake();
//                     break;
//                 }
//             }
//         }
//         pros::delay(REFRESH_DELAY);
//     }
// }

// This is the pid tuning for the lift
Pid_Tuning liftTuning = {1.0, 0.0, 0.0};
// This controls the lift position in a task
float controlLift(float setPoint){
    // Declare local variables
    float error, prevError, derivative, integral;
    const float INTEGRAL_CAP = 25/liftTuning.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 100; // this is the error range that integral kicks in
    const float DERIVATIVE_INTEGRAL_RANGE = 2.0; // this is the rate of change where integral can kick in

    // This is the raw distance the lift needs to travel
    error = setPoint - lift.get_position();
    derivative = error - prevError;
    // Get integral
    if (fabs(error) < INTEGRAL_RANGE){
        if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
            integral += error;
        }
    }
    // Clamp to prevent an extremely large integral wind up.
    integral = clamp(integral, INTEGRAL_CAP);
    // zero integral when it crosses 0;
    if (fabs(error) < 0.05){
        integral = 0;
    }

    float output = liftTuning.kp*error + liftTuning.ki*integral + liftTuning.kd*derivative;
    return clamp(output, maxLiftSpeed); // This is used in task_manager
}

// This is the pid tuning for the lift
Pid_Tuning armTuning = {0.2, 0.0, 0.15};
// This controls the lift position in a task
float controlArm(float setPoint){
    // Declare local variables
    float error, derivative, integral;
    static float prevError = 0;
    const float INTEGRAL_CAP = 25/armTuning.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 100; // this is the error range that integral kicks in
    const float DERIVATIVE_INTEGRAL_RANGE = 2.0; // this is the rate of change where integral can kick in

    // This is the raw distance the lift needs to travel
    error = setPoint - armPot.get_value();
    derivative = error - prevError;
    prevError = error;
    // Get integral
    if (fabs(error) < INTEGRAL_RANGE){
        if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
            integral += error;
        }
    }
    // Clamp to prevent an extremely large integral wind up.
    integral = clamp(integral, INTEGRAL_CAP);
    // zero integral when it crosses 0;
    if (fabs(error) < 0.05){
        integral = 0;
    }

    float output = armTuning.kp*error + armTuning.ki*integral + armTuning.kd*derivative;
    return clamp(output, maxArmSpeed); // This is used in task_manager
}

// This is the pid tuning for the toggles
Pid_Tuning rollerTuning = {0.4, 0.0, 0.0};
// This controls the roller position for modular pull toggles
float controlRoller(float setPoint){
    // Declare local variables
    float error, prevError, derivative, integral;
    const float INTEGRAL_CAP = 25/rollerTuning.ki; // this prevents integral windup
    const int INTEGRAL_RANGE = 100; // this is the error range that integral kicks in
    const float DERIVATIVE_INTEGRAL_RANGE = 2.0; // this is the rate of change where integral can kick in

    // This is the raw distance the lift needs to travel
    error = setPoint - roller.get_position();
    derivative = error - prevError;
    // Get integral
    if (fabs(error) < INTEGRAL_RANGE){
        if (fabs(derivative) < DERIVATIVE_INTEGRAL_RANGE){
            integral += error;
        }
    }
    // Clamp to prevent an extremely large integral wind up.
    integral = clamp(integral, INTEGRAL_CAP);
    // zero integral when it crosses 0;
    if (fabs(error) < 0.05){
        integral = 0;
    }

    float output = rollerTuning.kp*error + rollerTuning.ki*integral + rollerTuning.kd*derivative;
    return clamp(output, 127); // This can limit the force of the motor
}