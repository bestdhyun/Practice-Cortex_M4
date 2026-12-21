#include "device_driver.h"

void m_init (void) {
   Macro_Write_Block(GPIOA->MODER,0xf,0x5,0);
   Macro_Write_Block(GPIOA->OTYPER,0x3,0x0,0);
   Macro_Write_Block(GPIOA->ODR,0x3,0x0,0);
}

void m_cw (void){
    Macro_Clear_Bit(GPIOA->ODR,0);
   Macro_Set_Bit(GPIOA->ODR,1);
}

void m_ccw(void){
   Macro_Set_Bit(GPIOA->ODR,0);
    Macro_Clear_Bit(GPIOA->ODR,1);
}

void m_stop(void){
   Macro_Clear_Bit(GPIOA->ODR,0);
    Macro_Clear_Bit(GPIOA->ODR,1);
}

void m_invert(int d){
    Macro_Write_Block(GPIOA->ODR,0x3,d,0);
}
