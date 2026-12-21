/***********************************************************/
// [8-18] Global static: main.c와 함께 사용
/***********************************************************/

#if 0
#include <stdio.h>
	
extern int a;
static int b = 20;
static int c = 30;

void func(void)
{
	a++; b++; c++;

	printf("%d, %d, %d\n", a, b, c);
}
#endif

/***********************************************************/
// [8-20] 함수의 static: main.c와 함께 사용
/***********************************************************/

#if 0
#include <stdio.h>

static int sqr(int a)
{
	return a * a * 2;
}

void func(void)
{
	printf("%d\n", sqr(3));
}
#endif
