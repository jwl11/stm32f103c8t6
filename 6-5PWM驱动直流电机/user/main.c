#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Motor.H"


int main(void)
{
	OLED_Init();
	Motor_Init();
	OLED_ShowString(1,1,"GDPU Re0 Team");
		
	Motor_SetSpeed(50);
	
	while(1)
	{
		
	}
}
