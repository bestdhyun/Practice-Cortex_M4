#include "device_driver.h"

void LED_Init(void)
{
	/* 아래 코드 수정 금지 : Port-A Clock Enable */
	Macro_Set_Bit(RCC->AHB1ENR, 0); 

	Macro_Write_Block(GPIOA->MODER, 0x3, 0x1, 10);
	Macro_Clear_Bit(GPIOA->OTYPER, 5);
	Macro_Clear_Bit(GPIOA->ODR, 5);
}

void LED_On(void)
{
	Macro_Set_Bit(GPIOA->ODR, 5); 
}

void LED_Off(void)
{
	Macro_Clear_Bit(GPIOA->ODR, 5); 
}

void LED_Display(int on)
{
	Macro_Write_Block(GPIOA->ODR, 0x1, on & 0x1, 5);
}

void Motor_Init()
{
	Macro_Write_Block(GPIOA->MODER, 0xF, 0x5, 0);
	Macro_Clear_Area(GPIOA->OTYPER, 0x3, 0);
	Macro_Clear_Area(GPIOA->ODR, 0x3, 0);
}

void Motor_CW()
{
	Macro_Set_Bit(GPIOA->ODR, 0);
	Macro_Clear_Bit(GPIOA->ODR, 1);
	Macro_Set_Bit(GPIOA->ODR, 5);
}

void Motor_CCW()
{
	Macro_Set_Bit(GPIOA->ODR, 1);
	Macro_Clear_Bit(GPIOA->ODR, 0);
	Macro_Clear_Bit(GPIOA->ODR, 5);
}

void Motor_Stop()
{
	Macro_Clear_Area(GPIOA->ODR, 0x3, 0);
}