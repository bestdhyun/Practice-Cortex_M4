#include "device_driver.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void Uart2_Init(int baud)
{
  double div;
  unsigned int mant;
  unsigned int frac;

  Macro_Set_Bit(RCC->AHB1ENR, 0);                   // PA2,3 해당 전원 on
  Macro_Set_Bit(RCC->APB1ENR, 17);                  // USART2 ON  해당 전원 on
  Macro_Write_Block(GPIOA->MODER, 0xf, 0xa, 4);     // PA2,3 => ALT 1010
  Macro_Write_Block(GPIOA->AFR[0], 0xff, 0x77, 8);  // PA2,3 => AF07 0111 0111
  Macro_Write_Block(GPIOA->PUPDR, 0xf, 0x5, 4);     // PA2,3 => Pull-Up  굳이 안써도 됨

  volatile unsigned int t = GPIOA->LCKR & 0x7FFF;
  GPIOA->LCKR = (0x1<<16)|t|(0x3<<2);                // Lock PA2, 3 Configuration
  GPIOA->LCKR = (0x0<<16)|t|(0x3<<2);
  GPIOA->LCKR = (0x1<<16)|t|(0x3<<2);
  t = GPIOA->LCKR;

  div = PCLK1/(16. * baud);  // Baud rate 계산
  mant = (int)div;           // 계산 값을 정수화
  frac = (int)((div - mant) * 16. + 0.5);    //소수점 자리수는 16 곱해서 반올림 후 정수화
  mant += frac >> 4;           // 반올림한 값을 4번 오른쪽 쉬프트 후 정수값에 더하기
  frac &= 0xf;                 // 반올림한 값의 앞 4비트를 저장

  USART2->BRR = (mant<<4)|(frac<<0); //BRR 레지스터에 정수부 실수부 합쳐서 대입
  USART2->CR1 = (1<<13)|(0<<12)|(0<<10)|(1<<3)|(1<<2);   //CR1 레지스터에 기본동작 설정
  USART2->CR2 = 0<<12;               //CR2레지스터 스탑비트 개수 설정
  USART2->CR3 = 0;                //CR3레지스터 모두 clear
}
