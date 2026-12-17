#include "Arduino.h"
#include "InversKinematic.h"

InversKinematic::InversKinematic(int MotorRPM, float WheelDiameter, float FR_Wheel_Distance, float LR_Wheel_Distance, int PWM_bits)
  :
    circumference_(PI * WheelDiameter),
    max_rpm_(MotorRPM),
    fr_wheels_dist_(FR_Wheel_Distance),
    lr_wheels_dist_(LR_Wheel_Distance),
    pwm_res_(pow(2, PWM_bits) - 1) {
}

InversKinematic::outputControl InversKinematic::getRPM(float velocity_x, float velocity_y, float angular_z) {
  //convert m/s to m/min
  linear_vel_x_mins_ = velocity_x * 60;
  linear_vel_y_mins_ = velocity_y * 60;

  //convert rad/s to rad/min
  angular_vel_z_mins_ = angular_z * 60;

  //Vt = ω * radius
  tangential_vel_ = angular_vel_z_mins_ * lr_wheels_dist_;

  x_rpm_ = linear_vel_x_mins_ / circumference_;
  y_rpm_ = linear_vel_y_mins_ / circumference_;
  tan_rpm_ = tangential_vel_ / circumference_;

  InversKinematic::outputControl rpm;

  //calculate for the target motor RPM and direction

  rpm.FL_Motor = x_rpm_ - y_rpm_ - tan_rpm_;  //front-left motor
  rpm.RL_Motor = x_rpm_ + y_rpm_ - tan_rpm_;  //rear-left motor
  rpm.FR_Motor = x_rpm_ + y_rpm_ + tan_rpm_;  //front-right motor
  rpm.RR_Motor = x_rpm_ - y_rpm_ + tan_rpm_;  //rear-right motor

  return rpm;
}

InversKinematic::outputControl InversKinematic::getPWM(float velocity_x, float velocity_y, float angular_z) {

  InversKinematic::outputControl rpm;
  InversKinematic::outputControl pwm;

  rpm = getRPM(velocity_x, velocity_y, angular_z);

  //convert from RPM to PWM

  pwm.FL_Motor = rpmToPWM(rpm.FL_Motor);  //front-left motor
  pwm.FR_Motor = rpmToPWM(rpm.FR_Motor);  //front-right motor
  pwm.RL_Motor = rpmToPWM(rpm.RL_Motor);  //rear-left motor
  pwm.RR_Motor = rpmToPWM(rpm.RR_Motor);  //rear-right motor

  return pwm;
}

InversKinematic::RobotVelocities InversKinematic::getVelocities(int FL_Motor, int FR_Motor) {

  InversKinematic::RobotVelocities velocity;

  float average_rpm_x = (float)(FL_Motor + FR_Motor) / 2;  // RPM
  //convert revolutions per minute to revolutions per second
  float average_rps_x = average_rpm_x / 60;                // RPS
  velocity.velocity_x = (average_rps_x * circumference_);  // m/s

  float average_rpm_a = (float)(FR_Motor - FL_Motor) / 2;
  //convert revolutions per minute to revolutions per second
  float average_rps_a = average_rpm_a / 60;
  velocity.angular_z = (average_rps_a * circumference_) / (lr_wheels_dist_ / 2);

  return velocity;
}

InversKinematic::RobotVelocities InversKinematic::getVelocities(int FL_Motor, int FR_Motor, int RL_Motor, int RR_Motor) {

  InversKinematic::RobotVelocities velocity;

  float average_rpm_x = (float)(FL_Motor + FR_Motor + RL_Motor + RR_Motor) / 4;  // RPM
  //convert revolutions per minute to revolutions per second
  float average_rps_x = average_rpm_x / 60;                // RPS
  velocity.velocity_x = (average_rps_x * circumference_);  // m/s

  float average_rpm_y = (float)(-FL_Motor + FR_Motor + RL_Motor - RR_Motor) / 4;  // RPM
  //convert revolutions per minute in y axis to revolutions per second
  float average_rps_y = average_rpm_y / 60;                // RPS
  velocity.velocity_y = (average_rps_y * circumference_);  // m/s

  float average_rpm_a = (float)(-FL_Motor + FR_Motor - RL_Motor + RR_Motor) / 4;
  //convert revolutions per minute to revolutions per second
  float average_rps_a = average_rpm_a / 60;
  velocity.angular_z = (average_rps_a * circumference_) / ((fr_wheels_dist_ / 2) + (lr_wheels_dist_ / 2));

  return velocity;
}

int InversKinematic::rpmToPWM(int rpm) {
  //remap scale of target RPM vs MAX_RPM to PWM
  return (((float)rpm / (float)max_rpm_) * pwm_res_);
}