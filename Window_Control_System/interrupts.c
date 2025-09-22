#include "bitwise_operation.h"
#include "interrupts.h"
#include "tm4c123gh6pm.h"
#include "DIO.h"



void INT_PORTF_INIT(uint8 pin,uint8 priority)
{
  pin=(1<<pin);
  GPIO_PORTF_IS_R  &=~ 0x11;//catch on edge 
  GPIO_PORTF_IBE_R &=~ 0x11;//clear ibe "use rising or falling edge only not both"
  GPIO_PORTF_IEV_R &=~ 0x11;//falling edge
  GPIO_PORTF_ICR_R |=  0x11;//clear interrupt flag "just in case"
  GPIO_PORTF_IM_R  |=  0x11;//unmask the pin
  NVIC_PRI7_R      |=  3 << 21; //set pririty
  NVIC_EN0_R       |=1<<30;//enable portf interrupt
  
}
