#include "button.h"
//-------------------------button------------------------------------
__weak void btn_pressing_callback(Button_t *btn)
{

}
__weak void btn_pressed_short_callback(Button_t *btn,uint16_t pressed_ms)
{

}
__weak void btn_pressed_timeout_callback(Button_t *btn)
{

}
__weak void btn_realese_callback(Button_t *btn)
{

}
void button_handle(Button_t *btn)
{
	uint8_t sta = HAL_GPIO_ReadPin(btn->port,btn->pin);
	if(sta != btn->btn_filter)
	{
		btn->btn_filter = sta;
		btn->t_debounce = HAL_GetTick();
	}
	if(HAL_GetTick() - btn->t_debounce >= 15)
	{
		btn->btn_current = btn->btn_filter;
		if(btn->btn_current != btn->btn_last)
		{
			if(btn->btn_current ==0 )//nhan nut
			{
				btn->time_start_press = HAL_GetTick();
				btn_pressing_callback(btn);
				btn->is_press = 1;
			}
			else //nha nut
			{
				uint16_t ms = HAL_GetTick() - btn->time_start_press;
				if(ms <=1000)
				{
					btn_pressed_short_callback(btn,ms);
				}
				btn_realese_callback(btn);
				btn->is_press = 0;
			}
			btn->btn_last = btn->btn_current;
		}
		if(btn->is_press && (HAL_GetTick() - btn->time_start_press >= 3000))
		{
			btn_pressed_timeout_callback(btn);
			btn->is_press = 0;
		}
	}
}
void button_init(Button_t *btn, GPIO_TypeDef *port, uint16_t pin)
{
	btn->port = port;
	btn->pin = pin;
	btn->btn_last = 1;
	btn->btn_filter = 1;
	btn->t_debounce = 0;
	btn->time_start_press = 0;
	btn->is_press =0;
}


