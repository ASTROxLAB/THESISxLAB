#include "Parameter.h"

void IKinematic(int Vx, int Vy, int Wz) {
  /*
  V[4] =  Vx - Vy - L*Wz;//4
  V[2] = -Vx - Vy + L*Wz;//2
  V[3] =  Vx - Vy + L*Wz;//3
  V[1] = -Vx - Vy - L*Wz;//1
*/
/*-------------- Invers Kinematic for Mobile robot ----------*/
  V[1] = -Vx - Vy - L * Wz;  //1
  V[2] = -Vx - Vy + L * Wz;  //2
  V[3] = Vx - Vy + L * Wz;   //3
  V[4] = Vx - Vy - L * Wz;   //4
/*-------------- Change Direction Motor ---------------------*/
  V[1] = -1 * (V[1]);
  V[4] = -1 * (V[4]);

  for (int M = 1; M <= 4; M++) {

    if (V[M] > Vmax) V[M] = Vmax;
    if (V[M] < -Vmax) V[M] = -Vmax;
    Motor(M, V[M]);
  }
}