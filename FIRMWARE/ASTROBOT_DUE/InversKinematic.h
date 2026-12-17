#include "wiring_constants.h"
#ifndef INVERSKINEMATIC_H
#define INVERSKINEMATIC_H

#include "Arduino.h"

class InversKinematic {
public:
  struct outputControl {
    int FL_Motor;  //Front left Motor
    int FR_Motor;  //Front right Motor
    int RL_Motor;  //!Front left Motor
    int RR_Motor;  //!Front right Motor
  };
  struct RobotVelocities {
    float velocity_x;
    float velocity_y;
    float angular_z;
  };
  InversKinematic(int MotorRPM, float WheelDiameter, float FR_Wheel_Distance, float LR_Wheel_Distance, int PWM_bits);
  RobotVelocities getVelocities(int FL_Motor, int FR_Motor);
  RobotVelocities getVelocities(int FL_Motor, int FR_Motor, int RL_Motor, int RR_Motor);
  outputControl getRPM(float velocity_x, float velocity_y, float angular_z);
  outputControl getPWM(float velocity_x, float velocity_y, float angular_z);
  int rpmToPWM(int motorRPM);
private:
  int max_rpm_;
  float linear_vel_x_mins_;
  float linear_vel_y_mins_;
  float angular_vel_z_mins_;
  float circumference_;
  float tangential_vel_;
  float x_rpm_;
  float y_rpm_;
  float tan_rpm_;
  float fr_wheels_dist_;
  float lr_wheels_dist_;
  float pwm_res_;
};

#endif