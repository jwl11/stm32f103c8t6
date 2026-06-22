#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "AD.h"

uint16_t AD_Value;

int main(void)
{
	OLED_Init();
	AD_Init();
	
	OLED_ShowString(1,1,"AD_Value:");
	
	while(1)
	{
		AD_Value=AD_GetValue();
		OLED_ShowNum(1,10,AD_Value,4);
	}
}
