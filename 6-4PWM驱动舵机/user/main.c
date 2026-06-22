#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "Servo.H"
#include "Key.h"

uint8_t KeyNum;
float Angle;

int main(void)
{
	OLED_Init();
	Servo_Init();
	Key_Init();
	OLED_ShowString(1,1,"GDPU Re0 Team");
	OLED_ShowString(2,1,"Angle:");
	OLED_ShowString(3,1,"KeyNum:");

	while(1)
	{
		KeyNum=Key_GetNum();
		if(KeyNum ==1)
		{
			Angle+=30;
			if(Angle>180)
			{
				Angle =0;
			}
		}
		if(KeyNum==2)
		{
			Angle-=30;
			if(Angle<0)
			{
				Angle=180;
			}
			
		}
		Servo_SetAngle(Angle);
		OLED_ShowNum(2,7,Angle,3); 
		OLED_ShowNum(3,8,KeyNum,3);
	}
}
