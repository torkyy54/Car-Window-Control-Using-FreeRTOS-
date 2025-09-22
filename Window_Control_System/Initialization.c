

#include "Initialization.h"
#include "GPIO.h"

void PortF_Init(void){ 
	volatile unsigned long delay;
  SYSCTL_RCGCGPIO_R |= 0x00000020;     // 1) F clock
  delay = SYSCTL_RCGC2_R;           // delay   
  GPIO_PORTF_LOCK_R = 0x4C4F434B;   // 2) unlock PortF PF0  
  GPIO_PORTF_CR_R = 0x1F;           // allow changes to PF4-0       
  GPIO_PORTF_AMSEL_R = 0x00;        // 3) disable analog function
  GPIO_PORTF_PCTL_R = 0x00000000;   // 4) GPIO clear bit PCTL  
  GPIO_PORTF_DIR_R = 0x0E;          // 5) PF4,PF0 input, PF3,PF2,PF1 output   
  GPIO_PORTF_AFSEL_R = 0x00;        // 6) no alternate function
  GPIO_PORTF_PUR_R = 0x11;          // enable pullup resistors on PF4,PF0       
  GPIO_PORTF_DEN_R = 0x1F;          // 7) enable digital pins PF4-PF0    
	
}

void PortA_Init(void) {
    // Enable clock to GPIO Port A in RCGC2
    SYSCTL_RCGCGPIO_R |= 0x01;
    
    // Wait for the clock to stabilize
    while((SYSCTL_PRGPIO_R & 0x01) == 0) {}
    
    // Unlock the port (LOCK = 0x4C4F434B)
    GPIO_PORTA_LOCK_R = 0x4C4F434B;
    
    // Disable analog function of the pins
    GPIO_PORTA_AMSEL_R &= ~( (1<<0) | (1<<1) | (1<<2) | (1<<3) | (1<<4) | (1 << 5) | (1<<6) | (1<<7) ); // Assuming pins PA0-7 are used

			
    // Clear bits in the port control register (PCTL) to select regular digital function
    GPIO_PORTA_PCTL_R &= ~0xFFFFFFFF; // Assuming pins PA0-7 are used
    
    // Set the direction register (DIR)
    // Set pins 2 and 3 as inputs and all other pins as outputs
    GPIO_PORTA_DIR_R |= ( (1<<0) | (1<<1) | (1<<3) | (1<<4) | (1<<5) | (1<<6) ); 
		GPIO_PORTA_DIR_R &=~ ( (1<<2) | (1 << 5)  | (1<<7) ); 
    
    // Clear bits in the alternate Function Select register (AFSEL)
    GPIO_PORTA_AFSEL_R &= ~0xFF; // Assuming pins PA0-7 are used
    
    // Enable pull-up resistors for pins 2 3 7
    GPIO_PORTA_PUR_R |= ( (1<<2) | (1 << 5) | (1<<7) );
    
    // Enable digital port in the Digital Enable register (DEN)
    GPIO_PORTA_DEN_R |= ( (1<<0) | (1<<1) | (1<<2) | (1<<3) | (1<<4) | (1 << 5) | (1<<6) | (1<<7) ); // Assuming pins PA0-7 are used
}


void PortB_Init(void) {
    // Enable clock to GPIO Port B in RCGC2
    SYSCTL_RCGCGPIO_R |= 0x02;
    
    // Wait for the clock to stabilize
    while((SYSCTL_PRGPIO_R & 0x02) == 0) {}
    
    // Unlock the port (LOCK = 0x4C4F434B)
    GPIO_PORTB_LOCK_R = 0x4C4F434B;
    
    // Disable analog function of the pins
    GPIO_PORTB_AMSEL_R &= ~((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7)); // Assuming pins PB0-7 are used

    // Clear bits in the port control register (PCTL) to select regular digital function
    GPIO_PORTB_PCTL_R &= ~0xFFFFFFFF; // Assuming pins PB0-7 are used
    
    // Set the direction register (DIR)
    GPIO_PORTB_DIR_R &= ~((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); 
    
    // Clear bits in the alternate Function Select register (AFSEL)
    GPIO_PORTB_AFSEL_R &= ~0xFF; // Assuming pins PB0-7 are used
    
    // Enable pull-up resistors for pins 0, 1, 2, and 3
    GPIO_PORTB_PUR_R |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); 
    
    // Enable digital port in the Digital Enable register (DEN)
    GPIO_PORTB_DEN_R |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); // Assuming pins PB0-7 are used
}

void PortE_Init(void)
{
		GPIO_Port_INIT(PORTE_ID);
	
		    // Disable analog function of the pins
    GPIO_PORTE_AMSEL_R &= ~((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7)); // Assuming pins PB0-7 are used
	
		    // Clear bits in the port control register (PCTL) to select regular digital function
    GPIO_PORTE_PCTL_R &= ~0xFFFFFFFF; // Assuming pins PB0-7 are used
	
    // Set the direction register (DIR)
    GPIO_PORTE_DIR_R &= ~((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); 
	
	    // Clear bits in the alternate Function Select register (AFSEL)
    GPIO_PORTE_AFSEL_R &= ~0xFF; // Assuming pins PB0-7 are used
		
		    // Enable pull-up resistors for pins 0, 1, 2, and 3
    GPIO_PORTE_PUR_R |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); 
	
	    // Enable digital port in the Digital Enable register (DEN)
    GPIO_PORTE_DEN_R |= ((1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) | (1 << 4) | (1 << 5) | (1 << 6) | (1 << 7)); // Assuming pins PB0-7 are used
}

uint8 DriverButtonUp(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN0_ID);			//PB0
	return value;
}
uint8 DriverButtonDown(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN2_ID);			//PB2
	return value;
}

uint8 DriverManualUp(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN1_ID);			 //PB1
	return value;
}
uint8 DriverManualDown(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN3_ID);       //PB3
	return value;
}
uint8 PassengerButtonUp(void)
{
		uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN4_ID);       //PB4
	return value;
}

uint8 PassengerButtonDown(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN5_ID);       //PB5
	return value;
}
uint8 PassengerManualUp(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN6_ID);       //PB6
	return value;
}
uint8 PassengerManualDown(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTB_ID,PIN7_ID);       //PB7
	return value;
}
void Red_ON()
{
	GPIO_PORTF_DATA_R |= 0x02;
}
void Blue_ON()
{
	GPIO_PORTF_DATA_R |= 0x04;
}
void Green_ON()
{
	GPIO_PORTF_DATA_R |= 0x08;
}

void Red_OFF()
{
	GPIO_PORTF_DATA_R &= ~0x02;
}
void Blue_OFF()
{
	GPIO_PORTF_DATA_R &= ~0x04;
}
void Green_OFF()
{
	GPIO_PORTF_DATA_R &= ~0x08;
}

uint8 Limit_UP(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTA_ID,PIN2_ID);   //PA2
	return value;
}

uint8 Limit_DOWN(void)
{
	uint8 value = 3;
	value = GPIO_readPin(PORTA_ID,PIN5_ID);   //PA5
	return value;
}
void MotorUp()
{
  GPIO_PORTA_DATA_R |= (1<<3);						//PA3
	GPIO_PORTA_DATA_R &=~ (1<<4);						//PA4
	GPIO_PORTA_DATA_R |= (1<<6);						//PA6
}
void MotorDown()
{
  GPIO_PORTA_DATA_R |= (1<<4);
	GPIO_PORTA_DATA_R &=~ (1<<3);
	GPIO_PORTA_DATA_R |= (1<<6);
}

void MotorStop(void)
{
	  GPIO_PORTA_DATA_R &=~ (1<<3);
	  GPIO_PORTA_DATA_R &=~ (1<<4);
	  GPIO_PORTA_DATA_R &=~ (1<<6);	
}
uint8 PassengerLockButton(void)
{
  uint8 value = 3;
	value = GPIO_readPin(PORTE_ID,PIN3_ID);				//PE3
	return value;
}

uint8 IR_Sensor(void)
{
  uint8 value = 3;
	value = GPIO_readPin(PORTE_ID,PIN2_ID);				//PE2
	return value;
}

