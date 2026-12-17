#ifndef INVERSKINEMATICS_H
#define INVERSKINEMATICS_H

#include "Arduino.h"

class Kinematics {
public:
  struct output {
    int FL_motor;
    int FR_motor;
    int RL_motor;
    int RR_motor;
  };
  struct velocities {
    float linear_x;
    float linear_y;
    float angular_z;
  };
  Kinematics(int motor_max_rpm, float wheel_diameter, float fr_wheels_dist, float lr_wheels_dist, int pwm_bits);
  velocities getVelocities(int FL_motor, int FR_motor);
  velocities getVelocities(int FL_motor, int FR_motor, int RL_motor, int RR_motor);
  output getRPM(float linear_x, float linear_y, float angular_z);
  output getPWM(float linear_x, float linear_y, float angular_z);
  int rpmToPWM(int rpm);

private:
  float linear_vel_x_mins_;
  float linear_vel_y_mins_;
  float angular_vel_z_mins_;
  float circumference_;
  float tangential_vel_;
  float x_rpm_;
  float y_rpm_;
  float tan_rpm_;
  int max_rpm_;
  float fr_wheels_dist_;
  float lr_wheels_dist_;
  float pwm_res_;
};

#endif