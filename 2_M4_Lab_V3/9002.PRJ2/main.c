#include "device_driver.h"
#include <stdio.h>


static void Sys_Init(int baud) 
{
    SCB->CPACR |= (0x3 << 10*2)|(0x3 << 11*2); 
    Clock_Init();
    setvbuf(stdout, NULL, _IONBF, 0);
	usart_init(baud);
    LED_Init();
}


void Main(void)
{
	
    Sys_Init(115200);
	

    Macro_Set_Bit(RCC->AHB1ENR, 2); 
	printf("Motor Test\n");
    

    m_init();
    sw_init(); 

    int dir = 0; 
	volatile char data;
    volatile int on = 0;

    for(;;)
    {
        
        switch (sw_ispressed())
        {
            case 2: 
            {
                if (on == 0){
                    motor_on(); break;
                }
            }

            case 1:
            {
                m_stop();
                delay_ms(1000);
            
            
                if(x == 1) 
                {
                    m_cw();
				    LED_On();
                    x = 0;
				
                }
                else if(x == 0) 
                {
                    m_ccw();
				    LED_Off();
                    x = 1;

                }
            }
            case 0:
           
        }

		
		if(data=='S'||data=='s') {m_stop(); LED_Blink();}
		else if(data=='F'||data=='f') { m_stop();delay_ms(1000);m_cw(); LED_On(); x=0;}
		else if(data=='R'||data=='r') {m_stop();delay_ms(1000);m_ccw(); LED_Off(); x=1;}
    }
}