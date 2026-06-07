#include "stm32f4xx.h"
#include <stdbool.h>
#include "led.h"

void delay(unsigned int count);

void led_breath_1(int duty, int time)
{
	for (int t = 0; t < time; t++)
	{
		led_on(1);
		for (int i = 0; i < duty; i++)
			;
		led_off(1);
		for (int i = duty; i < 100; i++)
			;
	}
}

void led_breath_2(int period, int duty)
{
	led_on(2);
	for (int i = 0; i < duty; i++)
		;
	led_off(2);
	for (int i = duty; i < period; i++)
		;
}

int main(void)
{
	led_init();

	led_all_off();
	while (1)
	{
		int period = 150;
		for (int d = 0; d <= period; d++)
		{
			led_breath_1(d, 2000);
		}
		for (int d = period; d > 0; d--)
		{
			led_breath_1(d, 2000);
		}
	}
}

void delay(unsigned int count)
{
	int i;
	for (i = 0; i < count; i++)
		;
}
