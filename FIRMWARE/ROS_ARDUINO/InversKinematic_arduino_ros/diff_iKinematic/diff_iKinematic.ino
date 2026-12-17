#include "InversKinematic.h"
#include "variable.h"
#define USE_USBCON
#include <ros.h>
#include <geometry_msgs/Vector3Stamped.h>
#include <geometry_msgs/Twist.h>
#include <nav_msgs/Odometry.h>
#include <ros/time.h>

float speed_req_x, speed_req_y, speed_req_z = 0; // Go to Goal
unsigned long lastMillis = 0;
float x_pos = 0.0;  // Initial X position
float y_pos = 0.0;  // Initial Y position
//*-------------------------------- Request Velocity ROS -------------------------------*/
ros::NodeHandle astrobot;
void handle_cmd(const geometry_msgs::Twist& cmd_vel) { // for map scanning
  speed_req_x = cmd_vel.linear.x * 10;
  speed_req_z = cmd_vel.angular.z * 10;
  FB_RPM(), FB_PWM(), FB_VEL();
  MotorDrive(motorFL_PWM, motorRL_PWM, motorRR_PWM, motorFR_PWM);  //Control Motor
}
//*-------------------------------- InversKinematic Paramet ----------------------------*/
Kinematics kinematics(MOTOR_MAX_RPM, Encoder_Wheel, FR_WHEEL_DISTANCE, LR_WHEEL_DISTANCE, PWM_resolution);
Kinematics::output rpm;
Kinematics::output pwm;
Kinematics::velocities RobotVelocity;
//*-------------------------------- ROS -----------------------------------------------*/
geometry_msgs::Vector3Stamped vector_speed;
//*------------------------------ ROS node --------------------------------------------*/
ros::Subscriber<geometry_msgs::Twist> cmd_vel("cmd_vel", handle_cmd);  // Request velocity from ros
ros::Publisher vector_vel("motor_speed", &vector_speed);
//*-------------------------------- attachInterupt Pin --------------------------------*/
void setup() {
  Serial.begin(GLOBLE_BOADRATE);
  Serial1.begin(GLOBLE_BOADRATE);
  Serial2.begin(GLOBLE_BOADRATE);
  Serial3.begin(GLOBLE_BOADRATE);
  //*-------------------------------- attachInterupt Pin ------------------------------*/
  pinMode(EncoderI_A, INPUT_PULLUP);
  pinMode(EncoderI_B, INPUT_PULLUP);
  pinMode(EncoderII_A, INPUT_PULLUP);
  pinMode(EncoderII_B, INPUT_PULLUP);
  //*-------------------------------- attachInterupt Pin ------------------------------*/
  attachInterrupt(digitalPinToInterrupt(EncoderI_A), ReadEncoderI_B, RISING);
  attachInterrupt(digitalPinToInterrupt(EncoderII_A), ReadEncoderII_B, RISING);
  //*-------------------------------- ROS ---------------------------------------------*/
  astrobot.initNode();
  astrobot.getHardware()->setBaud(115200);
  astrobot.subscribe(cmd_vel);
  astrobot.advertise(vector_vel);
}

void loop() {
  astrobot.spinOnce();
  if ((millis() - lastMillis) >= LOOPTIME) {
    lastMillis = millis();
    // Read Encoder ***
    RotaryEncoder_L = RotaryEncoder_L - Rotary_L;
    RotaryEncoder_R = RotaryEncoder_R - Rotary_R;
    interrupts();
    // Read IMU Sensor ***
    UART2_rxBuffer();
    // ros odom calculation ***
    LastEncoder_L = Rotary_L;
    LastEncoder_R = Rotary_R;
    //*--------- Odom Parameter ---------------*/
    left_motor_speed = (2 * pi * (RotaryEncoder_L / Encoder_tick) * Encoder_Wheel) * (1000 / LOOPTIME);
    right_motor_speed = (2 * pi * (RotaryEncoder_R / Encoder_tick) * Encoder_Wheel) * (1000 / LOOPTIME);
    gZ = ((AngleRobot * pi) / 180); gZ = gZ * 0.1;
    // reset encoder
    RotaryEncoder_L = LastEncoder_L;
    RotaryEncoder_R = LastEncoder_R;
    // *** Publish /speed ***
    //*----- vector data ------------*/
    vector_speed.header.stamp = astrobot.now();
    vector_speed.vector.x = left_motor_speed;
    vector_speed.vector.y = right_motor_speed;
    vector_speed.vector.z  = gZ;
    vector_vel.publish(&vector_speed);
    astrobot.spinOnce();
  }
}
