#include "Servo.h"
#include "Map.h"
void sv_write(Servo_t *sv,uint8_t angle)
{
	uint16_t ccr= map(angle,0,180,1000,2000);
__HAL_TIM_SetCompare(sv->htim,sv->Channel,ccr);
}
void sv_init(Servo_t *sv,TIM_HandleTypeDef *htim,uint32_t Channel)
{
	sv->htim = htim;
	sv->Channel = Channel;
	sv->angle = 0;
	HAL_TIM_PWM_Start(htim,Channel);
}