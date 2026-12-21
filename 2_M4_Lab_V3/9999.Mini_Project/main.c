#include "device_driver.h"
#include <stdio.h>

static void Sys_Init(int baud) 
{
	SCB->CPACR |= (0x3 << 10*2)|(0x3 << 11*2); 
	Clock_Init();
	//Uart2_Init(baud);
	setvbuf(stdout, NULL, _IONBF, 0);
	LED_Init();
	Motor_Init();
	Key_Poll_Init();
}

void Main(void)
{
	Sys_Init(115200);
	//printf("\nUART1 Driver Test\n");

	//Uart1_Init(115200);

	volatile int i;
	int lock = 0;
	int CW_Invert = 0;
	for(;;)
	{
		if((lock == 0) && (Macro_Check_Bit_Clear(GPIOC->IDR, 13)))
		{
			lock = 1;
			Motor_Stop();
			for(i=0; i<0x500000; i++);
			if (CW_Invert == 0)
			{
				Motor_CW();
				CW_Invert = 1;
			}
			else
			{
				Motor_CCW();
				CW_Invert = 0;
			}
		}
		
		else if((lock == 1) && (Macro_Check_Bit_Set(GPIOC->IDR, 13)))
		{
			lock = 0;
		}
	}
}
