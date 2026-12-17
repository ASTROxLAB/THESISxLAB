#include "InversKinematic.h"
#include "variable.h"
void FB_RPM(void) {  // Feedback RPM
  //input Linear Velocity
  rpm = kinematics.getRPM(speed_req_x, speed_req_y, speed_req_z);
  //Get RPM
  motorFL_RPM = rpm.FL_motor;
  motorFR_RPM = rpm.FR_motor;
  motorRL_RPM = rpm.RL_motor;
  motorRR_RPM = rpm.RR_motor;
}
void FB_PWM(void) {  // Feedback PWM
  //input Linear Velocity
  pwm = kinematics.getPWM(speed_req_x, speed_req_y, speed_req_z);
  //Get PWM
  motorFL_PWM = pwm.FL_motor;
  motorFR_PWM = pwm.FR_motor;
  motorRL_PWM = pwm.RL_motor;
  motorRR_PWM = pwm.RR_motor;
}
void FB_VEL(void) {  // Feedback Velocity
  //input Motor RPM
  RobotVelocity = kinematics.getVelocities(motorFL_RPM, motorFR_RPM, motorRL_RPM, motorRR_RPM);
  //Get Rotation
  robot_vel_x = RobotVelocity.linear_x;
  robot_vel_y = RobotVelocity.linear_y;
  robot_vel_z = RobotVelocity.angular_z;
}
void Debugging(String show) {
  if (show == "RPM") {  // Print RPM
    Serial.print(" FRONT LEFT MOTOR: "), Serial.print(motorFL_RPM);
    Serial.print(" FRONT RIGHT MOTOR: "), Serial.print(motorFR_RPM);
    Serial.print(" REAR LEFT MOTOR: "), Serial.print(motorRL_RPM);
    Serial.print(" REAR RIGHT MOTOR: "), Serial.println(motorRR_RPM);
  } else if (show == "PWM") {  // Print PWM
    Serial.print(" FRONT LEFT MOTOR: "), Serial.print(motorFL_PWM);
    Serial.print(" FRONT RIGHT MOTOR: "), Serial.print(motorFR_PWM);
    Serial.print(" REAR LEFT MOTOR: "), Serial.print(motorRL_PWM);
    Serial.print(" REAR RIGHT MOTOR: "), Serial.println(motorRR_PWM);
  } else if (show == "VEL") {  // Print Velocity
    Serial.print(" VEL X: "), Serial.print(robot_vel_x, 4);
    Serial.print(" VEL_Y: "), Serial.print(robot_vel_y, 4);
    Serial.print(" speed_req_z: "), Serial.println(robot_vel_z, 4);
  }
}
