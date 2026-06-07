#include "stm32f4xx.h"
#include <stdbool.h>
//LED1  PE5
//LED2  PB0
//LED3  PB1
#define LED1_PORT  GPIOE
#define LED1_PIN   GPIO_Pin_5
#define LED2_PORT  GPIOE
#define LED2_PIN   GPIO_Pin_6


void led_init(void)
{
		//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
				GPIO_InitTypeDef  GPIO_InitStructure;   
				RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

				GPIO_StructInit(&GPIO_InitStructure);//这一行注释不注释都可以

				GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6;

				GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
				GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
				GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;
				GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
		//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;  从实例里复制过来的，和上面两行的功能没有什么区别
		//  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
					
				GPIO_Init(GPIOE, &GPIO_InitStructure);

}


void led_set(uint8_t idx, bool onoff)
{
		switch(idx)
		{
			case 1:
					GPIO_WriteBit(LED1_PORT, LED1_PIN, onoff ? Bit_RESET : Bit_SET);
					break;
			case 2:
					GPIO_WriteBit(LED2_PORT, LED2_PIN, onoff ? Bit_RESET : Bit_SET);
					break;
			default:
					break;
		}

}

void led_on(uint8_t idx)
{
		led_set(idx, true);
}

void led_off(uint8_t idx)
{
		led_set(idx, false);
}

void led_all_off(void)
{
		led_set(1, false);
		led_set(2, false);

}

	