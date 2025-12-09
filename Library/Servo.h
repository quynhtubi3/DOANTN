#ifndef __SERVO_H__
#define __SERVO_H__
#include "main.h"
typedef struct
{
	uint8_t angle;
	TIM_HandleTypeDef *htim;
	uint32_t Channel;
}Servo_t;
void sv_write(Servo_t *sv,uint8_t angle);
void sv_init(Servo_t *sv,TIM_HandleTypeDef *htim,uint32_t Channel);
#endif