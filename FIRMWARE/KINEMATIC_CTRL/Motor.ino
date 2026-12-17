#include "Parameter.h"

void Motor(int ID,int Speed)
{
  int SD;
  SD = ID*10000 + (Speed>0? 1:0)*1000 + abs(Speed);
  Serial1.println(SD);
}