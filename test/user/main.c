#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Motor.H"
#include "motorr.h"

int main(void)
{
	Motor_Init();
		
	MotorA_SetSpeed(50);
	MotorB_SetSpeed(50);
	while(1)
	{
		
	}
}
