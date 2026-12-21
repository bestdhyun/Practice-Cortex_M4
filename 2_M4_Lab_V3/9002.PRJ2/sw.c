#include "device_driver.h"


void sw_init(void)
{
    Macro_Write_Block(GPIOC->MODER, 0x3, 0x0, 26);
}

int sw_ispressed(void)
{
    static int lock = 0;

    if ((lock == 0) && (Macro_Check_Bit_Clear(GPIOC->IDR, 13)))
    {
        //Macro_Invert_Bit(GPIOA->ODR, 5); // LED, PA5 출력 토글
        lock = 1;
    }
    else if ((lock == 1) && (Macro_Check_Bit_Clear(GPIOC->IDR, 13)))
    {
        if (TIM4_Check_Timeout())
        {
            return 2;
        }
    }
    else if ((lock == 1) && (Macro_Check_Bit_Set(GPIOC->IDR, 13)))
    {
        lock = 0;
        return 1;
    }
    return 0;

    return 0;
}