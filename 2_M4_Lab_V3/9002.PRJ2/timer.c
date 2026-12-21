#include "device_driver.h"

#define TIM2_ARR_MAX 0xffffffff
#define TIM2_TICK    20   /* usec */
#define TIM2_FREQ    (1000000.0 / TIM2_TICK)  /* Hz */
#define TIM2_PLS_1ms (1000. / TIM2_TICK)     /* (TIM2_FREQ / 1000.) */

void delay_ms(int time)
{
	Macro_Set_Bit(RCC->APB1ENR, 0);

	// TIM2 CR1 설정: down count, one pulse
	// PSC 초기값 설정 => 20usec tick이 되도록 설계 (50KHz)
	// ARR 초기값 설정 => 요청한 time msec에 해당하는 초기값 설정
	// UG 이벤트 발생
	TIM2->CR1 = (0x1 << 4) | (0x1 << 3);
	TIM2->PSC = (int)(TIMXCLK / TIM2_FREQ + 0.5) - 1;
	TIM2->ARR = time * (int)(TIM2_PLS_1ms + 0.5);
	Macro_Set_Bit(TIM2->EGR, 0);
	// UIF(Update Interrupt Pending) Clear
	Macro_Clear_Bit(TIM2->SR, 0);
	// TIM2 start
	Macro_Set_Bit(TIM2->CR1, 0);
	// Wait timeout	
	while(!Macro_Check_Bit_Set(TIM2->SR, 0));
	// TIM2 Stop
	Macro_Clear_Bit(TIM2->CR1, 0);
}