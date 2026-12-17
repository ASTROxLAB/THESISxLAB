#include "InversKinematic.h"
#include "variable.h"
#define USE_USBCON
#include <ros.h>
#include <geometry_msgs/Twist.h>
#include <ros/time.h>
#include <tf/tf.h>
#include <tf/transform_broadcaster.h>
#include <nav_msgs/Odometry.h>
#include <sensor_msgs/Imu.h>
#include <std_msgs/String.h>
#include <std_msgs/Empty.h>
#include <math.h>

/* ---------------------------------- InversKinematic --------------------------------*/
InversKinematic Ikinematics(MOTOR_MAX_RPM, WHEEL_DIAMETER, FR_WHEEL_DISTANCE, LR_WHEEL_DISTANCE, PWM_resolution);
/*----------------------------------- ROS Subcribe -----------------------------------*/
ros::NodeHandle ROS_Control;
geometry_msgs::Twist msg;

void ros_rxBuffer(const geometry_msgs::Twist& cmd_vel) {

  InversKinematic::outputControl rpm;
  linear_vel_x = cmd_vel.linear.x;
  linear_vel_x = constrain(linear_vel_x, -20, 20);  // Limit Speed from ROS
  linear_vel_y = cmd_vel.linear.y;
  linear_vel_y = constrain(linear_vel_y, -20, 20);  // Limit Speed from ROS
  rotation_z = cmd_vel.angular.z;
  rotation_z = constrain(rotation_z, -20, 20);  // Limit Speed from ROS

  rpm = Ikinematics.getRPM(linear_vel_x, linear_vel_y, rotation_z);
  // Speed Motor
  SpeedMotor[1] = rpm.FR_Motor;
  SpeedMotor[2] = rpm.RL_Motor;
  SpeedMotor[3] = rpm.FL_Motor;
  SpeedMotor[4] = rpm.RR_Motor;
  // Control Motor Drive
  MotorDrive(SpeedMotor[2], SpeedMotor[4], SpeedMotor[3], SpeedMotor[1]);
}
ros::Subscriber<geometry_msgs::Twist> sub("/cmd_vel", &ros_rxBuffer);
/*---------------------------------- ROS Publisher ----------------------------------*/
geometry_msgs::TransformStamped t;
nav_msgs::Odometry odom_msg;
std_msgs::String arduino_Odom;
ros::Publisher odom_pub("odom", &odom_msg);
tf::TransformBroadcaster broadcaster;
sensor_msgs::Imu imu;
ros::Publisher imu_pub("imu/data_raw", &imu);

void setup() {

  Serial.begin(GLOBLE_BOADRATE);
  Serial1.begin(GLOBLE_BOADRATE);
  Serial2.begin(GLOBLE_BOADRATE);
  Serial3.begin(GLOBLE_BOADRATE);
  /*-------------------------------- attachInterupt Pin ------------------------------*/
  pinMode(EncoderI_A, INPUT_PULLUP);
  pinMode(EncoderI_B, INPUT_PULLUP);
  pinMode(EncoderII_A, INPUT_PULLUP);
  pinMode(EncoderII_B, INPUT_PULLUP);
  /*-------------------------------- attachInterupt Pin ------------------------------*/
  attachInterrupt(digitalPinToInterrupt(EncoderI_A), ReadEncoderI_B, RISING);
  attachInterrupt(digitalPinToInterrupt(EncoderII_A), ReadEncoderII_B, RISING);
  /*-------------------------------- Initial ROS -------------------------------------*/
  ROS_Control.initNode();
  ROS_Control.getHardware()->setBaud(115200);
  ROS_Control.advertise(odom_pub);
  ROS_Control.advertise(imu_pub);
  ROS_Control.subscribe(sub);
  broadcaster.init(ROS_Control);

  while (!ROS_Control.connected()) {
    ROS_Control.spinOnce();
  }
  ROS_Control.loginfo("ASTRO-BOT CONNECTED");
  delay(1);
}
void loop() {
  ROS_Control.spinOnce();
  // Read Encoder
  RotaryEncoder_X = Rotary_X;
  RotaryEncoder_Y = Rotary_Y;
  interrupts();
  UART2_rxBuffer();
  // *** Publishing /imu/data_raw ***
  imu.header.stamp = ROS_Control.now();
  imu.header.frame_id = imu_link;
  imu.angular_velocity.z = AngleRobot;
  imu_pub.publish(&imu);
  // *** Publishing Odometry ***
  speed_act_left_avg = (SpeedMotor[2] + SpeedMotor[3]) / 2.0;
  speed_act_right_avg = (SpeedMotor[1] + SpeedMotor[4]) / 2.0;
  dxy = (speed_act_left_avg + speed_act_right_avg) * dt / 2.0;
  dth_odom = ((speed_act_right_avg - speed_act_left_avg) * dt) / wheelbase;
  if (fuse_imu) {
    dth = alpha * dth_odom + (1 - alpha) * dt * AngleRobot;
  } else {
    dth = dth_odom;
  }
  dx = cos(dth) * dxy;
  dy = sin(dth) * dxy;

  x_pos += (cos(theta) * dx - sin(theta) * dy);
  y_pos += (sin(theta) * dx + cos(theta) * dy);
  theta += dth;

  if (theta >= two_pi) theta -= two_pi;
  if (theta <= -two_pi) theta += two_pi;

  // *** broadcast odom--> base_link transform ***
  geometry_msgs::TransformStamped t;
  t.header.frame_id = odom;
  t.child_frame_id = base_link;
  t.transform.translation.x = x_pos;
  t.transform.translation.y = y_pos;
  t.transform.translation.z = 0.0;
  t.transform.rotation = tf::createQuaternionFromYaw(theta);
  t.header.stamp = ROS_Control.now();
  broadcaster.sendTransform(t);

  // *** Publisht /odom ***
  nav_msgs::Odometry odom_msg;
  odom_msg.header.stamp = ROS_Control.now();
  odom_msg.header.frame_id = odom;
  odom_msg.pose.pose.position.x = x_pos;
  odom_msg.pose.pose.position.y = y_pos;
  odom_msg.pose.pose.position.z = 0.0;
  odom_msg.pose.pose.orientation = tf::createQuaternionFromYaw(theta);
  odom_msg.child_frame_id = base_link;
  odom_msg.twist.twist.linear.x = (speed_act_left_avg + speed_act_right_avg) / 2.0;         // forward linear velovity
  odom_msg.twist.twist.linear.y = 0.0;                                                      // robot does not move sideways
  odom_msg.twist.twist.angular.z = (speed_act_right_avg - speed_act_left_avg) / wheelbase;  // anglular velocity
  odom_pub.publish(&odom_msg);
  delay(1);
}