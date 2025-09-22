#include "gpio.h"
#include "bitwise_operation.h"
#include "systick.h"
#include "tm4c123gh6pm.h"

void SysTickDisable(void)
 {
   NVIC_ST_CTRL_R=0;
   NVIC_ST_CURRENT_R=0;
 }
void SysTickEnable(void)
{
  SET_BIT(NVIC_ST_CTRL_R,0);
  SET_BIT(NVIC_ST_CTRL_R,1);
  SET_BIT(NVIC_ST_CTRL_R,2);
}
uint32 SysTickPeriodGet(void)
{
  return NVIC_ST_RELOAD_R;
}
void SysTickPeriodSet(uint32 period)
{
  NVIC_ST_RELOAD_R=(period*(16*(1000))-1);
}
uint32 SysTickValueGet(void)
{
  return NVIC_ST_CURRENT_R;
}
uint8 SysTick_Is_Time_out(void)
{
  if(GET_BIT(NVIC_ST_CTRL_R,16))
    return 1;
  else 
    return 0;
}



