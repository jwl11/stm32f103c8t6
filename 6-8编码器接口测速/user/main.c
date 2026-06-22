#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Timer.h"
#include "Encoder.h" 



int16_t speed;

int main(void)
{
	OLED_Init();
	Encoder_Init();
	Timer_Init();
	
	OLED_ShowString(1,1,"CNT:");
	
	while(1)
	{
		OLED_ShowSignedNum (1,5,speed ,5);
	}
}

void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
	{
		speed  = Encoder_Get();
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}

