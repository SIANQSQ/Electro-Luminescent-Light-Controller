#include "stm32f10x.h"                  // Device header
#include <ChangeModeKey.h>
#include <stdlib.h>
float l = 0;
float el = 0;
float cl = 0;
float HBL_Spd = 1;
int dir = 0;
int dir2 = 0;
int dir3 = 0;
int rd = 0;
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 |GPIO_Pin_1 | GPIO_Pin_2 |GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM2);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 100-1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72-1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OC1Init(TIM2, &TIM_OCInitStructure);
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);
	TIM_OC3Init(TIM2, &TIM_OCInitStructure);
	TIM_OC4Init(TIM2, &TIM_OCInitStructure);
	TIM_Cmd(TIM2, ENABLE);
}

void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM2, Compare);		
}

void PWM_SetCompare2(uint16_t Compare)
{
	TIM_SetCompare2(TIM2, Compare);		
}

void PWM_SetCompare3(uint16_t Compare)
{
	TIM_SetCompare3(TIM2, Compare);		
}

void PWM_SetCompare4(uint16_t Compare)
{
	TIM_SetCompare4(TIM2, Compare);		
}

float Get_LED_Spd(uint16_t mode)
{
    float Spd=0;
	switch(mode)
	{
		case 1:
		{
			Spd=1;
			l=100;
			break;
		}
		case 2:
		{
			Spd=0.5;
			break;
		}
		case 3:
		{
			Spd=1;
			break;
		}
		case 4:
		{
			Spd=2;
			break;
		}
	}
	return Spd;
}	

void LED()
{
	
	if(dir==0)
	{
		l+=Get_LED_Spd(Get_LED_Mode());
		PWM_SetCompare1(l);
		if(l>100) dir=1;
	}
	else
	{
		l-=Get_LED_Spd(Get_LED_Mode());
		PWM_SetCompare1(l);
		if(l<=3) dir=0;
	}
}

float Get_EL_Spd(uint16_t mode)
{
    float Spd=0;
	switch(mode)
	{
		case 1:
		{
			Spd=1;
			el=100;
			break;
		}
		case 2:
		{
			Spd=0.5;
			break;
		}
		case 3:
		{
			Spd=1;
			break;
		}
		case 4:
		{
			Spd=2;
			break;
		}
	}
	return Spd;
}	



void EL()
{
	
	if(dir2==0)
	{
		el+=Get_EL_Spd(Get_EL_Mode());
		PWM_SetCompare2(el);
		if(el>100) dir2=1;
	}
	else
	{
		el-=Get_EL_Spd(Get_EL_Mode());
		PWM_SetCompare2(el);
		if(el<=3) dir2=0;
	}
}

void Car_HBL()
{
	if(dir3==0)
	{
		cl+=HBL_Spd;
		PWM_SetCompare3(cl);
		PWM_SetCompare4(cl);
		if(cl>100) dir3=1;
	}
	else
	{
		cl-=HBL_Spd;
		PWM_SetCompare3(cl);
		PWM_SetCompare4 (cl);
		if(cl<=0) dir3=0;
	}
}

