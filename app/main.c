#include "stm32f4xx.h"
#include <stdbool.h>
#include "led.h"

void delay(unsigned int count); // 定义一个延时函数
/*用系统延时模拟pwm*/
void led_breath_1(int duty, int time) // duty占空比，time持续时间
{
	for (int t = 0; t < time; t++) // 每个循环里都有一部分时间点亮LED1，一部分时间熄灭LED1，模拟pwm的效果
	{
		led_on(1); // 点亮LED1
		for (int i = 0; i < duty; i++)
			;		// 占空比时间，就这么干耗着cpu
		led_off(1); // 熄灭LED1
		for (int i = duty; i < 100; i++)
			; // 剩余时间继续耗着cpu
	}
}

int main(void)
{
	led_init(); // 初始化LED

	led_all_off(); // 先把LED都关掉
	while (1)
	{
		int period = 150;
		for (int d = 0; d <= period; d++) // 占空比从0到150，LED1逐渐变亮
		{
			led_breath_1(d, 2000);
		}
		for (int d = period; d > 0; d--) // 占空比从150到0，LED1逐渐变暗
		{
			led_breath_1(d, 2000);
		}
	}
}

/*延时函数*/
void delay(unsigned int count)
{
	int i;
	for (i = 0; i < count; i++)
		;
}
