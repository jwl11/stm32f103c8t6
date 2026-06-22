#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Encoder.h"


int16_t Num;

int main(void)
{
	OLED_Init();
	Encoder_Init();
	
	OLED_ShowString(1,1,"GDPU Re0 Team");
	OLED_ShowString(2,1,"Num:");
	
	while(1)
	{
		Num+=Encoder_Get();
		OLED_ShowSignedNum(2,5,Num,5);
	}
}
