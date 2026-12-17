#include "variable.h"
void CheckUART2(void) {

  if (!Serial2) {
    Serial.println(" Check Serial From GyroScopeSensor !!! ");
    while (1)
      ;
  } else {
    Serial.println(" Ready For GyroScopeSensor !!! ");
  }
}
void UART2_rxBuffer(void) {
  while (Serial2.available() > 1) {
    AngleRobot = Serial2.parseInt();
  }
}