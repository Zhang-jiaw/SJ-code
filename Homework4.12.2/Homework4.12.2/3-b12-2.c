#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int main()
{
	int ret, x;
	while (1)
	{
		printf("请输入x的值[0-100] : ");
		ret = scanf("%d", &x);
		if (ret == 1 && (x >= 0 && x <= 100))
			break;
		else if (ret != 1)
		{
			while (getchar() != '\n');
			printf("输入格式错误，请输入0-100之间的整数！\n");
		}
		else
		{
			while (getchar() != '\n');
			printf("输入范围错误[x=%d]，请输入0-100之间的整数！\n", x);
		}
	}
	printf("ret=%d x=%d\n", ret, x);
	return 0;
}