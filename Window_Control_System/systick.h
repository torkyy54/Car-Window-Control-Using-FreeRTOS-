#ifndef SYSTICK_H_
#define SYSTICK_H_


#include "std_types.h"
#include "tm4c123gh6pm.h"
#include "bitwise_operation.h"

void SysTickDisable(void);
void SysTickEnable(void);
uint32 SysTickPeriodGet(void);
void SysTickPeriodSet(uint32 period);
uint32 SysTickValueGet(void);
uint8 SysTick_Is_Time_out(void);


#endif