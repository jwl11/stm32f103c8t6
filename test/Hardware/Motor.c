#include "stm32f10x.h"                  // Device header
#include "PWM.H"

#define MotorA_port GPIOA
#define MotorA_IN1 GPIO_Pin_3
#define MotorA_IN2 GPIO_Pin_4


#define MotorB_port GPIOA
#define MotorB_IN1 GPIO_Pin_5
#define MotorB_IN2 GPIO_Pin_6


void Motor_Init(void)
{	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef  GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode= GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin= MotorB_IN2|MotorA_IN2|MotorB_IN1|MotorA_IN1;
	GPIO_InitStructure.GPIO_Speed= GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	

	PWM_Init();
	
}

void MotorA_SetSpeed(int8_t Speed)
{
	if(Speed>=0)
	{
		GPIO_SetBits(MotorA_port,MotorA_IN2);
		GPIO_ResetBits(MotorA_port,MotorA_IN1);
		PWM_SetCompare3(Speed);
	}
	else
	{
		GPIO_SetBits(MotorA_port,MotorA_IN1);
		GPIO_ResetBits(MotorA_port,MotorA_IN2);
		PWM_SetCompare3(-Speed);

	}
}

void MotorB_SetSpeed(int8_t Speed)
{
	if(Speed>=0)
	{
		GPIO_SetBits(MotorB_port,MotorB_IN1);
		GPIO_ResetBits(MotorB_port,MotorB_IN2);
		PWM_SetCompare2(Speed);
	}
	else
	{
		GPIO_SetBits(MotorB_port,MotorB_IN2);
		GPIO_ResetBits(MotorB_port,MotorB_IN1);
		PWM_SetCompare2(-Speed);

	}
}
