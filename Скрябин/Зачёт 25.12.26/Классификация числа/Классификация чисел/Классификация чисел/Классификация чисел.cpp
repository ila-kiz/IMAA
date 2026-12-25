// Вариант номер 1
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include <clocale>

int main(void)
{
	setlocale(LC_ALL, "Russian");
	int a;
	printf("Введите число: \n");
	if (scanf("%d", &a) != 1) 
	{
		printf("Ошибка, введите целое число.\n");
		return 1;
	}
	

	if (a < 0)
	{
		printf("Число отрицательное\n");
	}
	else if (a == 0)
	{
		printf(" Это число - 0 ");
	}
	else if (a > 0 && a % 2 != 0) 
	{
		printf(" Число положительное и нечётное");
	}
	else 
	{
		printf(" Число положительное и чётное");
	}
	return 0;
}