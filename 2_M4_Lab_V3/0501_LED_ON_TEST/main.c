// 여기에 사용자 임의의 define을 작성하시오

#define GPIOA_MODER		(*(unsigned int *)0x40020000) //address에 접근
#define GPIOA_OTYPER	(*(unsigned int *)0x40020004)
#define GPIOA_ODR		(*(unsigned int *)0x40020014)

void Main(void)
{
	// LED GPA[5]를 출력(General Push Pull) 모드로 설정하시오

	GPIOA_MODER = 0x1 << 14; //0x4000;
	GPIOA_OTYPER = 0x1 << 7; //0x40;

	// GPA[5] LED를 ON 시키도록 설정하시오

	//GPIOA_ODR = 0x0;
}