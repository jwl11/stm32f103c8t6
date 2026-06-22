#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "CountSensor.h"
#include "Key.h" 



int main(void)
{
	OLED_Init();
	Key_Init();
	
	OLED_ShowString (1,1,"Count:00000");
	
	while(1)
	{
	
	}
}
