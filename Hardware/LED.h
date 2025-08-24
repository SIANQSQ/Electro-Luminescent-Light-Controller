#ifndef __LED_H
#define __LED_H

void LED_Init(void);
void PWM_SetCompare1(uint16_t);
uint16_t Get_LED_Spd(uint16_t);
void LED();
void EL();
void Car_HBL();
#endif
