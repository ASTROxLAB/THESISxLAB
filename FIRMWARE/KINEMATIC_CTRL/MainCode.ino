#include "Parameter.h"

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200);
  delay(1000);
  IKinematic(0, 0, 0);
}
void loop() {
  SystemTick = millis() / 1000;

  /*
  while(Serial.available()>1)
  {
    int data = Serial.parseInt();
    IKinematic(0,0,data);// Vx Vy Wz
    Serial.println(data);
    delay(100);

  }
*/
  if (SystemTick == 3) {
    Velocity_X = 10;
    Velocity_Y = 0;
    Velocity_Z = 0;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Velocity_X");
  }
  if (SystemTick == 13) {
    Velocity_X = 0;
    Velocity_Y = 0;
    Velocity_Z = 0;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Stop");
    delay(50);
  }
  if (SystemTick == 15) {
    Velocity_X = 0;
    Velocity_Y = 10;
    Velocity_Z = 0;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Velocity_Y");
    delay(50);
  }
  if (SystemTick == 25) {
    Velocity_X = 0;
    Velocity_Y = 0;
    Velocity_Z = 0;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Stop");
    delay(50);
  }
  if (SystemTick == 27) {
    Velocity_X = 0;
    Velocity_Y = 0;
    Velocity_Z = 10;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Velocity_Z");
    delay(50);
  }
  if (SystemTick == 37) {
    Velocity_X = 0;
    Velocity_Y = 0;
    Velocity_Z = 0;
    IKinematic(Velocity_X, Velocity_Y, Velocity_Z);
    Serial.println("Stop");
    delay(50);
  }
}
