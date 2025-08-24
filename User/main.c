#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "ChangeModeKey.h"
#include "led.h"

int main(void)
{
	OLED_Init();
	LED_Init();
	Change_Mode_Key_Init();
	int r = 0;
	OLED_ShowString(1, 1, "E L:");
	OLED_ShowString(2, 1, "LED:");
	while (1)
	{
		LED();
		EL();
		Car_HBL();
		OLED_ShowNum(1, 5, Get_EL_Mode(), 5);
		OLED_ShowNum(2, 5, Get_LED_Mode(), 5);
		OLED_ShowNum(3, 1, r++, 7);
	}
}
