#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.H"
#include "MyDMA.h" 


uint8_t DateA[]={0x01,0x02,0x03,0x04};
uint8_t DateB[]={0,0,0,0};

int main(void)
{
	OLED_Init();
	MyDMA_Init((uint32_t)DateA,(uint32_t)DateB,4);
	
	OLED_ShowString(1,1,"DateA");
	OLED_ShowString(3,1,"DateB");
	OLED_ShowHexNum(1,8,(uint32_t)DateA,8);
	OLED_ShowHexNum(3,8,(uint32_t)DateB,8);
	
	OLED_ShowHexNum(2,1,DateA[0],2);
	OLED_ShowHexNum(2,4,DateA[1],2);
	OLED_ShowHexNum(2,7,DateA[2],2);
	OLED_ShowHexNum(2,10,DateA[3],2);
	OLED_ShowHexNum(4,1,DateB[0],2);
	OLED_ShowHexNum(4,4,DateB[1],2);
	OLED_ShowHexNum(4,7,DateB[2],2);
	OLED_ShowHexNum(4,10,DateB[3],2);
		
	

	
	while(1)
	{
	DateA[0]++;
	DateA[1]++;
	DateA[2]++;
	DateA[3]++;	
		
	OLED_ShowHexNum(2,1,DateA[0],2);
	OLED_ShowHexNum(2,4,DateA[1],2);
	OLED_ShowHexNum(2,7,DateA[2],2);
	OLED_ShowHexNum(2,10,DateA[3],2);
	OLED_ShowHexNum(4,1,DateB[0],2);
	OLED_ShowHexNum(4,4,DateB[1],2);
	OLED_ShowHexNum(4,7,DateB[2],2);
	OLED_ShowHexNum(4,10,DateB[3],2);
	
		Delay_ms(1000);
		
		MyDMA_Transfer();
	}
}
