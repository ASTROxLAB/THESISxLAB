#ifndef _VARIABLE_H
#define _VARIABLE_H

#include "Arduino.h"
#include "math.h"
/*----------------------- Rotary Encoder Pins ---------------------*/
#define EncoderI_A 2
#define EncoderI_B 3
#define EncoderII_A 4
#define EncoderII_B 5
/*------------------------ Encoder Parameter ----------------------*/
volatile signed long Rotary_L, Rotary_R;
volatile long RotaryEncoder_L, RotaryEncoder_R;
signed int LastEncoder_L, LastEncoder_R ;
float Encoder_tick = 100;
float Encoder_Wheel = 0.03;
/*--------------------- Invers Kinematic Parameter ----------------*/
#define MOTOR_MAX_RPM 1500
#define WHEEL_DIAMETER 0.14
#define FR_WHEEL_DISTANCE 0.475
#define LR_WHEEL_DISTANCE 0.45
#define wheelbase 0.4
#define PWM_resolution 8
#define pi 3.14
#define Encoder_PPM 445
#define LOOPTIME 100
/*--------------------- Invers Kinematic Parameter ----------------*/
int V[5] = { 0, 0, 0, 0, 0 };  // InversKinematic Parameter
float Vmax = 10;
float gZ;
/*--------------------- BOADRATE for System -----------------------*/
#define GLOBLE_BOADRATE 115200
#define ROS_BOADRATE 57600

/*--------------------- Feedback RPM ------------------------------*/
int16_t motorRR_RPM = 0;
int16_t motorFR_RPM = 0;
int16_t motorRL_RPM = 0;
int16_t motorFL_RPM = 0;
/*--------------------- Feedback PWM ------------------------------*/
float motorRR_PWM = 0;
float motorFR_PWM = 0;
float motorRL_PWM = 0;
float motorFL_PWM = 0;
/*--------------------- Feedback VEL ------------------------------*/
float robot_vel_x ;
float robot_vel_y ;
float robot_vel_z ;

float left_motor_speed, right_motor_speed;
/*--------------------- Rotation Robot ----------------------------*/
int AngleRobot;


#endif
