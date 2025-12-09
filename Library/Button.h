
#ifndef __BUTTON_H__
#define __BUTTON_H__

#include "main.h"

typedef struct
{
	GPIO_TypeDef *port;
	uint16_t pin;
	uint8_t btn_current;
	uint8_t btn_last;
	uint8_t btn_filter;
	uint32_t t_debounce;
	uint32_t time_start_press;
	uint8_t is_press;
}Button_t;

void button_handle(Button_t *btn);
void button_init(Button_t *btn, GPIO_TypeDef *port, uint16_t pin);

#endif


