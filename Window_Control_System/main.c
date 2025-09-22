#include "tm4c123gh6pm.h"
#include "GPIO.h"
#include "std_types.h"
#include "FreeRTOS.h"
#include "task.h"
#include "Initialization.h"
#include "semphr.h"
#include "queue.h"
#include <stdint.h>


void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
void Automatic(void *pcTaskName);
void Manual(void *pcTaskName);
void GPIOF_Handler( void );
void Interrupt_Init(void);

void LockPassenger(void *pcTaskName);
void Queue(void *pcTaskName);
void Passenger(void *pcTaskName);
void Driver(void *pcTaskName);
void Jam(void *pcTaskName);

void PortEInterrupt(void);
void Timer0_Init();
void Timer0_delay(int time);

xSemaphoreHandle JamSemaphore;
xSemaphoreHandle LockSemaphore;
xSemaphoreHandle xMutex;

QueueHandle_t xQueue;
TaskHandle_t DriverHandle;
TaskHandle_t PassengerHandle;

portBASE_TYPE MotorFlag = pdFALSE;


int main(void)
{
	PortF_Init();
	PortA_Init();	
	PortB_Init();
	PortE_Init();
	PortEInterrupt();
	Timer0_Init();
	
	//Interrupt_Init();
  __ASM("CPSIE i");
  vSemaphoreCreateBinary(JamSemaphore);
	LockSemaphore = xSemaphoreCreateBinary();
	xMutex = xSemaphoreCreateMutex(); 
	
	xQueue = xQueueCreate( 2, sizeof( int ) );

	xTaskCreate(Driver 				, "Task1" ,configMINIMAL_STACK_SIZE , NULL , 1 , &DriverHandle);
  xTaskCreate(Passenger 		, "Task2" ,configMINIMAL_STACK_SIZE , NULL , 1 , &PassengerHandle);
	xTaskCreate(Queue 				, "Task3" ,configMINIMAL_STACK_SIZE , NULL , 3 , NULL);
	xTaskCreate(LockPassenger , "Task4" ,configMINIMAL_STACK_SIZE , NULL , 4 , NULL);
	xTaskCreate(Jam 					, "Task5" ,configMINIMAL_STACK_SIZE , NULL , 5 , NULL);	
	
	vTaskStartScheduler();

	while(1)
	{
	}
}

void Driver(void *pcTaskName)
{
	int State;
		while(1)
		{

			if(DriverButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1)
			{
						 State = UP;
						 xQueueSendToBack( xQueue, &State , 0 );
						 Timer0_delay(400);
						 if(DriverButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1)		//still pressed then it is manual
					{
						 while(DriverButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1){}				 
					}
					
							else if(DriverButtonUp()==1 && Limit_UP()==1 && IR_Sensor()==1)
					{
						 while(Limit_UP()==1 && IR_Sensor()==1){}
				 					 
					}
							 State = STOP;
							 xQueueSendToBack( xQueue, &State , 0 );	
		}
			
		
			
					if(DriverButtonDown()==0 && Limit_DOWN()==1)
			{
						 State = DOWN;
						 xQueueSendToBack( xQueue, &State , 0 );
						 Timer0_delay(400);
						 if(DriverButtonDown()==0 && Limit_DOWN()==1)		//still pressed then it is manual
					{
						 while(DriverButtonDown()==0 && Limit_DOWN()==1){}				 
					}
					
							else if(DriverButtonDown()==1 && Limit_DOWN()==1)
					{
						 while(Limit_DOWN()==1){}
				 					 
					}
							 State = STOP;
							 xQueueSendToBack( xQueue, &State , 0 );	
		}
			
		}
}

void Passenger(void *pcTaskName)
{
		int State;
		while(1)
		{
				
						if(PassengerButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1)
			{
						 State = UP;
						 xQueueSendToBack( xQueue, &State , 0 );
						 Timer0_delay(400);
						 if(PassengerButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1)		//still pressed then it is manual
					{
						 while(PassengerButtonUp()==0 && Limit_UP()==1 && IR_Sensor()==1)
								{	
								if (uxTaskPriorityGet(DriverHandle) == 2)									
									break;								
								}							 
					}
					
							else if(PassengerButtonUp()==1 && Limit_UP()==1 && IR_Sensor()==1)
					{
						 while(Limit_UP()==1 && IR_Sensor()==1)
							 	{	
								if (uxTaskPriorityGet(DriverHandle) == 2)									
									break;								
								}			 					 
					}
							 State = STOP;
							 xQueueSendToBack( xQueue, &State , 0 );	
		}
			

		
		
							if(PassengerButtonDown()==0 && Limit_DOWN()==1)
			{
						 State = DOWN;
						 xQueueSendToBack( xQueue, &State , 0 );
						 Timer0_delay(400);
						 if(PassengerButtonDown()==0 && Limit_DOWN()==1)		//still pressed then it is manual
					{
						 while(PassengerButtonDown()==0 && Limit_DOWN()==1)
								{	
								if (uxTaskPriorityGet(DriverHandle) == 2)									
									break;								
								}							 
					}
					
							else if(PassengerButtonDown()==1 && Limit_DOWN()==1)
					{
						 while(Limit_DOWN()==1)
							 	{	
								if (uxTaskPriorityGet(DriverHandle) == 2)									
									break;								
								}				 					 
					}
							 State = STOP;
							 xQueueSendToBack( xQueue, &State , 0 );	
		}
		
					
			}
}


void Queue(void *pcTaskName)
{
		int Val;
		portBASE_TYPE xStatus;
	
		while(1)
		{
				xStatus = xQueueReceive(xQueue,&Val,portMAX_DELAY);	
				switch(Val)
				{
					case UP:   Green_ON(); MotorFlag=UP ;  MotorUp();break;
					case DOWN: Blue_ON(); ; MotorFlag=DOWN;   MotorDown();break;
					case STOP: Green_OFF(); MotorFlag=STOP;  Blue_OFF();   MotorStop();break;			  
				}
		}
}

void LockPassenger(void *pcTaskName)
{
		xSemaphoreTake( LockSemaphore, 0 );
		while(1)
		{
				xSemaphoreTake( LockSemaphore, portMAX_DELAY );
				if(PassengerLockButton()==0)
				{
					Red_ON();
					vTaskPrioritySet( DriverHandle,2);
					//vTaskSuspend(PassengerHandle);
				}
				else
				{
				 Red_OFF();
				 vTaskPrioritySet( DriverHandle,1);
					//vTaskResume(PassengerHandle);
				}
			
		}
}

void Jam(void *pcTaskName)
{
		xSemaphoreTake( JamSemaphore, 0 );
		while(1)
		{
			xSemaphoreTake( JamSemaphore, portMAX_DELAY );
			if(MotorFlag==UP)
			{
			MotorDown();
			Timer0_delay(1000);
			
			MotorStop();
			MotorFlag=STOP;
			}
			
		}
}


void GPIOE_Handler(void)
{
    portBASE_TYPE xHigherPriorityTaskWoken = pdFALSE;
	
		if(GPIO_PORTE_RIS_R == (1<<3))         //lock interrupt
		{
			xSemaphoreGiveFromISR( LockSemaphore, &xHigherPriorityTaskWoken );
		}
		else if(GPIO_PORTE_RIS_R == (1<<2))			//Jam interrupt
		{
			xSemaphoreGiveFromISR( JamSemaphore, &xHigherPriorityTaskWoken );
		}
		//Clear Interrupt Flag
    GPIO_PORTE_ICR_R |= ((1<<3) | (1<<2));
    portEND_SWITCHING_ISR( xHigherPriorityTaskWoken );
}


void PortEInterrupt(void)
{
		// Configure Pins as interrupts
    GPIO_PORTE_IM_R  &=0;            	//prevent interrupt
    GPIO_PORTE_IS_R  &= ~((1<<3) | (1<<2)); 
    GPIO_PORTE_IEV_R |=  ((1<<3) | (1<<2));  //IS & IEV rising
		GPIO_PORTE_IBE_R |= ((1<<3) | (1<<2)); // To detect rising and falling edges
    GPIO_PORTE_ICR_R |= ((1<<3) | (1<<2));
    GPIO_PORTE_IM_R  |= ((1<<3) | (1<<2));	
	
	
	// Enable Interrrupts on PORTA
	  NVIC_PRI0_R |= (1<<3);
    NVIC_EN0_R |= (1<<4);
}

void Timer0_Init()
{
	SYSCTL_RCGCTIMER_R |= 0x01;
	TIMER0_CTL_R=0x00;
	TIMER0_CFG_R=0x00;
	TIMER0_TAMR_R=0x02;
	TIMER0_CTL_R=0x03;
}

void Timer0_delay(int time)
{
	TIMER0_CTL_R=0x00;
	TIMER0_TAILR_R=16000*time-1;
	TIMER0_ICR_R=0x01;
	TIMER0_CTL_R |=0x03;
	while((TIMER0_RIS_R & 0x01)==0);
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    // Handle stack overflow here
    // For example, you can halt the system or print an error message
    // In this example, we simply enter an infinite loop
    while (1)
    {
    }
}
