//Вариант номер 5.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <clocale>


int main()
{

	setlocale(LC_ALL, "Russian");
	int zagchis;
	int chislo_igroka;
	int schetchik = 0;
	srand((unsigned)time(NULL));
	zagchis = rand() % 100 + 1;

	while (1)
	{
		printf("Попытка номер: %d\n", schetchik + 1);

		if (scanf_s("%d", &chislo_igroka) != 1)
		{
			printf("Ошибка, введите целое число!\n");
		}

		schetchik++;

		if (chislo_igroka == zagchis)
		{
			printf("Вы угадали и выиграли! Попыток: %d \n", schetchik);
			break;
		}
		else if (chislo_igroka > zagchis)
		{
			printf("Меньше\n");

		}
		else
		{
			printf("Больше\n");
		}
	}

	return 0;
}