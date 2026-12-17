#include "variable.h"

void ReadEncoderII_B(void) {                // Read Rotary Encoder for Velocity_Y !!!
  int even_Y = !digitalRead(EncoderII_B);  // Problem Solded
  (even_Y > 0) ? Rotary_Y++ : Rotary_Y--;
}
void ReadEncoderI_B(void) {              // Read Rotary Encoder for Velocity_X !!!
  int even_X = !digitalRead(EncoderI_B);  // Problem Solded
  (even_X > 0) ? Rotary_X++ : Rotary_X--;
}