#include "InversKinematic.h"
#include "variable.h"

void MotorDrive(int driver_I, int driver_II, int driver_III, int driver_IV) {

  // Send RPM to Motor
  V[2] = driver_I, V[4] = driver_II;
  V[3] = driver_III, V[1] = driver_IV;
  // Change Direction Motor
  V[2] = -1 * (V[2]);
  V[3] = -1 * (V[3]);

  for (int M = 1; M <= 4; M++) {
    if (V[M] > Vmax) V[M] = Vmax;
    if (V[M] < -Vmax) V[M] = -Vmax;
    MotorControl(M, V[M]);
  }
}
void MotorControl(long ID, int Speed) {  // Driver Motor Control
  int SD;
  SD = ID * 10000 + (Speed > 0 ? 1 : 0) * 1000 + abs(Speed);
  Serial1.println(SD);
}
