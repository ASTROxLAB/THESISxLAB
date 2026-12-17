#ifndef _VARIABLE_H
#define _VARIABLE_H

#include "Arduino.h"
/*----------------------- Rotary Encoder Pins ---------------------*/
#define EncoderI_A 2
#define EncoderI_B 3
#define EncoderII_A 4
#define EncoderII_B 5
/*------------------------ Encoder Parameter ----------------------*/
static volatile long Rotary_X, Rotary_Y;
int RotaryEncoder_X, RotaryEncoder_Y;
/*--------------------- Invers Kinematic Parameter ----------------*/
#define MOTOR_MAX_RPM 14000
#define WHEEL_DIAMETER 0.14
#define FR_WHEEL_DISTANCE 0.475
#define LR_WHEEL_DISTANCE 0.45
#define PWM_resolution 8
#define wheelbase 0.45
/*--------------------- Invers Kinematic Parameter ----------------*/
int V[5] = { 0, 0, 0, 0, 0 };  // InversKinematic Parameter
double Vmax = 200;
int SpeedMotor[5] = { 0, 0, 0, 0, 0 };  // Maxmun Speed Control
double speed_act_left_avg = 0.0;
double speed_act_right_avg = 0.0;
/*--------------------- BOADRATE for System -----------------------*/
#define GLOBLE_BOADRATE 115200
#define ROS_BOADRATE 57600
/*--------------------- Robot linear_vel --------------------------*/
float linear_vel_x, linear_vel_y, rotation_z;
/*--------------------- Rotation Robot ----------------------------*/
int AngleRobot;
char ros_txBuffer[15];
float heading;
/*--------------------- Odometry Data -----------------------------*/
char base_link[] = "/base_link";
char odom[] = "/odom";
char imu_link[] = "/imu_link";
double x_pos, y_pos = 0.0;
double theta = 1.57, dx = 0, dy = 0, dt = 0.1;
double dth, dth_odom, dxy = 0.0;
bool publish_tf = true;
bool fuse_imu = true;
double alpha = 0.5;
double two_pi = 6.28319;

#endif