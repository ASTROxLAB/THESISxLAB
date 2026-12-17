#include "Arduino.h"
#include "InversKinematic.h"

Kinematics::Kinematics(int motor_max_rpm, float wheel_diameter, float fr_wheels_dist, float lr_wheels_dist, int pwm_bits)
  : circumference_(PI * wheel_diameter),
    max_rpm_(motor_max_rpm),
    fr_wheels_dist_(fr_wheels_dist),
    lr_wheels_dist_(lr_wheels_dist),
    pwm_res_(pow(2, pwm_bits) - 1) {
}

Kinematics::output Kinematics::getRPM(float linear_x, float linear_y, float angular_z) {

  linear_vel_x_mins_ = linear_x * 60;                     // convert m/s to m/min ---------!
  linear_vel_y_mins_ = linear_y * 60;                     // convert m/s to m/min ---------!
  angular_vel_z_mins_ = angular_z * 60;                   // convert m/s to m/min ---------!
  tangential_vel_ = angular_vel_z_mins_ * lr_wheels_dist_;  //Vt = ω * radius

  x_rpm_ = linear_vel_x_mins_ / circumference_;
  y_rpm_ = linear_vel_y_mins_ / circumference_;
  tan_rpm_ = tangential_vel_ / circumference_;

  Kinematics::output rpm;

  //calculate for the target motor RPM and direction
  rpm.FL_motor = x_rpm_ - y_rpm_ - tan_rpm_;           //front-left motor
  rpm.RL_motor = x_rpm_ + y_rpm_ - tan_rpm_;           //rear-left motor
  rpm.FR_motor = x_rpm_ + y_rpm_ + tan_rpm_;           //front-right motor
  rpm.RR_motor = x_rpm_ - y_rpm_ + tan_rpm_;           //rear-right motor
  return rpm;
}

Kinematics::output Kinematics::getPWM(float linear_x, float linear_y, float angular_z) {
  Kinematics::output rpm;
  Kinematics::output pwm;
  rpm = getRPM(linear_x, linear_y, angular_z);  //convert from RPM to PWM
  pwm.FL_motor = rpmToPWM(rpm.RR_motor);  //front-left motor
  pwm.RR_motor = rpmToPWM(rpm.FL_motor);  //rear-left motor
  pwm.FR_motor = rpmToPWM(rpm.RL_motor);  //front-right motor
  pwm.RL_motor = rpmToPWM(rpm.FR_motor);  //rear-right motor
  return pwm;
}

Kinematics::velocities Kinematics::getVelocities(int FL_motor, int FR_motor) {
  Kinematics::velocities vel;
  float average_rpm_x = (float)(FL_motor + FR_motor) / 2;  // RPM
  //convert revolutions per minute to revolutions per second
  float average_rps_x = average_rpm_x / 60;         // RPS
  vel.linear_x = (average_rps_x * circumference_);  // m/s
  float average_rpm_a = (float)(FR_motor - FL_motor) / 2;
  //convert revolutions per minute to revolutions per second
  float average_rps_a = average_rpm_a / 60;
  vel.angular_z = (average_rps_a * circumference_) / (lr_wheels_dist_ / 2);
  return vel;
}

Kinematics::velocities Kinematics::getVelocities(int FL_motor, int FR_motor, int RL_motor, int RR_motor) {
  Kinematics::velocities vel;

  float average_rpm_x = (float)(FL_motor + FR_motor + RL_motor + RR_motor) / 4;  // RPM
  //convert revolutions per minute to revolutions per second
  float average_rps_x = average_rpm_x / 60;         // RPS
  vel.linear_x = (average_rps_x * circumference_);  // m/s

  float average_rpm_y = (float)(-FL_motor + FR_motor + RL_motor - RR_motor) / 4;  // RPM
  //convert revolutions per minute in y axis to revolutions per second
  float average_rps_y = average_rpm_y / 60;         // RPS
  vel.linear_y = (average_rps_y * circumference_);  // m/s
  float average_rpm_a = (float)(-FL_motor + FR_motor - RL_motor + RR_motor) / 4;
  //convert revolutions per minute to revolutions per second
  float average_rps_a = average_rpm_a / 60;
  vel.angular_z = (average_rps_a * circumference_) / ((fr_wheels_dist_ / 2) + (lr_wheels_dist_ / 2));
  return vel;
}

int Kinematics::rpmToPWM(int rpm) {
  return (((float)rpm / (float)max_rpm_) * pwm_res_);  //remap scale of target RPM vs MAX_RPM to PWM
}
