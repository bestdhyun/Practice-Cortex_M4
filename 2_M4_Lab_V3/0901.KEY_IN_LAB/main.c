#include "device_driver.h"
#include <stdio.h>

static void Sys_Init(int baud) 
{
	SCB->CPACR |= (0x3 << 10*2)|(0x3 << 11*2); 
	Clock_Init();
	Uart2_Init(baud);
	setvbuf(stdout, NULL, _IONBF, 0);
	LED_Init();
}

/* Key 인식 */

#if 0

void Main(void)
{
	Sys_Init(115200);
	printf("KEY Input Test #1\n");

	/* 아래 코드 수정 금지 : Port-C Clock Enable */
	Macro_Set_Bit(RCC->AHB1ENR, 2); 

	// KEY(PC13)을 GPIO 입력으로 선언
	Macro_Clear_Area(GPIOC->MODER, 0x03, 26);
	
	int a = 0;

	for(;;)
	{
		
		// KEY가 눌렸으면 LED(PA5) ON, 안 눌렸으면 OFF
		Macro_Write_Block(GPIOA->ODR, 0x1, Macro_Extract_Area(~GPIOC->IDR, 0x1, 13), 5);
		// if (Macro_Check_Bit_Clear(GPIOC->IDR, 13))
		// {
		// 	LED_On();
		// 	if (a == 0) {a = 1;  printf("%d\n", Macro_Check_Bit_Clear(GPIOC->IDR, 13));}
		// }
		// else
		// {
		// 	LED_Off();
		// 	if (a == 1) {a = 0; printf("%d\n", Macro_Check_Bit_Clear(GPIOC->IDR, 13));}
		// }
	
	}
}

#endif

/* Key에 의한 LED Toggling */

#if 0

void Main(void)
{
	Sys_Init(115200);
	printf("KEY Input Toggling #1\n");

	Macro_Set_Bit(RCC->AHB1ENR, 2); 
	Macro_Write_Block(GPIOC->MODER, 0x3, 0x0, 26);

	int lock = 0;

	for(;;)
	{
		if((lock == 0) && (Macro_Check_Bit_Clear(GPIOC->IDR, 13)))
		{
			Macro_Invert_Bit(GPIOA->ODR, 5);
			lock = 1;
		}
		
		else if((lock == 1) && (Macro_Check_Bit_Set(GPIOC->IDR, 13)))
		{
			lock = 0;
		}
	}
}

#endif



///////////////////////////과제 외부key를 연결하고 입력에 따른 led 제어하기/////////////////////

#if 0
void Main(void)
{
	Sys_Init(115200);
	printf("KEY Input Toggling #1\n");

	Macro_Set_Bit(RCC->AHB1ENR, 2); 
	Macro_Write_Block(GPIOC->MODER, 0x3, 0x0, 14);
	Macro_Write_Block(GPIOC->PUPDR, 0x3, 0x1, 14);

	for(;;)
	{
		Macro_Write_Block(GPIOA->ODR, 1, Macro_Check_Bit_Clear(GPIOC->IDR, 7), 5);
	}
}

#endif

void Main(void)
{
	Sys_Init(115200);
	printf("KEY Input Toggling #1\n");

	Macro_Set_Bit(RCC->AHB1ENR, 2); 
	Macro_Write_Block(GPIOC->MODER, 0x3, 0x0, 14);
	Macro_Write_Block(GPIOC->PUPDR, 0x3, 0x1, 14);

	int lock = 0;

	for(;;)
	{
		if((lock == 0) && (Macro_Check_Bit_Clear(GPIOC->IDR, 7)))
		{
			Macro_Invert_Bit(GPIOA->ODR, 5);
			lock = 1;
		}
		
		else if((lock == 1) && (Macro_Check_Bit_Set(GPIOC->IDR, 7)))
		{
			lock = 0;
		}
	}
}