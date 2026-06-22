#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Timer.h"


uint16_t Num;

int main(void)
{
	OLED_Init();
	Timer_Init();
	
	OLED_ShowString(1,1,"GDPU Re0 Team");
	OLED_ShowString(2,1,"Num:");
	OLED_ShowString(3,1,"CNT:");
	
	while(1)
	{
		OLED_ShowNum (2,5,Num,5);
		OLED_ShowNum(3,5,Timer_GetCount(),5);
	}
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
	{
		Num++;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}

