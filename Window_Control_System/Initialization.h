#ifndef _INITIALIZATION_H_
#define _INITIALIZATION_H_

#include "tm4c123gh6pm.h"
#include "std_types.h"

#define PortF_IRQn 30
#define UP 				 2
#define DOWN 			 1
#define STOP 		   0


void PortF_Init(void);
void PortA_Init(void);
void PortB_Init(void);
void PortE_Init(void);
uint8 DriverButtonUp(void);
uint8 DriverButtonDown(void);
uint8 PassengerButtonUp(void);
uint8 PassengerButtonDown(void);
void Red_ON(void);
void Blue_ON(void);
void Green_ON(void);
void Red_OFF(void);
void Blue_OFF(void);
void Green_OFF(void);
uint8 Limit_UP(void);
uint8 Limit_DOWN(void);
void MotorUp(void);
void MotorDown(void);
void MotorStop(void);
uint8 PassengerLockButton(void);
uint8 IR_Sensor(void);

#endif
