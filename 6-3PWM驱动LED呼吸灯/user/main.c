#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "PWM.H"


uint8_t i;
int main(void)
{
	OLED_Init();
	PWM_Init();
	OLED_ShowString(1,1,"GDPU Re0 Team");
	
	
	while(1)
	{
		for(i=0;i<=100;i++)
		{
			PWM_TIM_SetCompare1(i);
			Delay_ms(10);
		}
		for(i=0;i<=100;i++)
		{
			PWM_TIM_SetCompare1(100-i);
			Delay_ms(10);
		}
		
	}
}
