#include <stdint.h>
#ifndef _PARAMETER_H
#define _PARAMETER_H
#include <Arduino.h>

/*--------------------- Invers Kinematic Parameter ----------------*/
#define L 0.4  /*------ Robot Dimension ---------------------------*/
int V[5] = { 0, 0, 0, 0, 0 };
int Vmax = 80; /*------ Maxmun Speed Control ----------------------*/
/*--------------------- Motor Control Parameter -------------------*/
int Speed_Max = 250;
/*--------------------- Serial Data -------------------------------*/
char SerialData[10];
/*--------------------- SystemTick  -------------------------------*/
long SystemTick = 0;
/*--------------------- Robot Motion  -----------------------------*/
int8_t Velocity_X,Velocity_Y,Velocity_Z;

#endif