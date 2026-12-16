#include <iostream>
#include <cstdio>   // Для printf и scanf
#include <windows.h>
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h> // библиотека для русского языка


const int h = 11; // высота
const int w = 11; // ширина
char arry[h][w]; //поле
char fru[h][w]; // второе поле
int choice; // выбор для меню
const int num = 10;
int count = 0;

int shipR = 0, shipC = 0;
int row = 0, col = 0;

void clear()
{
	system("cls"); // Функция очистки
}


void line()
{
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			arry[i][j] = fru[i][j] = '.';
		}
	}
	for (int j = 0; j < w; j++) {
		arry[0][j] = '_';
		fru[0][j] = '_';
		arry[h - 1][j] = '_'; // нижняя граница
		fru[h - 1][j] = '_';
	}
	for (int i = 1; i < h - 1; i++) {
		arry[i][0] = '|';
		fru[i][0] = '|';
		arry[i][w - 1] = '|'; // правая граница
		fru[i][w - 1] = '|';
	}
}


void draw()
{
	printf("   "); // Заголовок столбцов (буквы А–К )
	for (int j = 0; j < w; j++) {
		printf(" %c ", (char)(192 + j));
	}
	printf("\n");

	for (int i = 0; i < h; i++) {
		printf("%2d ", i + 1); // Номер строки слева 
		for (int j = 0; j < w; j++) {
			printf(" %c ", arry[i][j]);
		}
		printf("\n");
	}

	printf("\n");

	printf("   "); // Второе поле
	for (int j = 0; j < w; j++) {
		printf(" %c ", (char)(192 + j));
	}
	printf("\n");

	for (int i = 0; i < h; i++) {
		printf("%2d ", i + 1);
		for (int j = 0; j < w; j++) {
			printf(" %c ", fru[i][j]);
		}
		printf("\n");
	}
}

bool menu()
{
	int choice;
	while (true)
	{
		printf("\n Введите цифру (1 - Начать; 0 - выход): "); 
		scanf_s("%d", &choice);

		if (choice == 1) { return true; }

		else if (choice == 0) { return false;}
		else 
		{ 
			printf("Ошибка! Вы вели не ту цифру."); 
			Sleep(2000); 
			return false; 
		}
	}
}

void random()
{
	int ships[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 }; //корабли: 1 четырёхпалубный, 2 трёхпалубных, 3 двухпалубных, 4 однопалубных
	int num = 10;
	int placed = 0;

	while (placed < num) {
		int length = ships[placed];
		int ver = rand() % 2; // 1 - вертикально, 0 - горизонтально
		int r, c;

		// Генерируем координаты внутри рамки (индексы от 1 до 8)
		if (ver == 1) {
			r = 1 + rand() % (9 - length); // чтобы корабль не вылез за нижнюю границу 8
			c = 1 + rand() % 8;
		}
		else {
			r = 1 + rand() % 8;
			c = 1 + rand() % (9 - length); // чтобы корабль не вылез за правую границу 8
		}

		// проверка свободного места
		bool canPlace = true;
		if (ver == 1)
		{
			for (int i = r - 1; i <= r + length && i <= 9; i++)
			{
				for (int j = c - 1; j <= c + 1; j++)
				{
					if (i < 0 || j < 0 || i > 9 || j > 9)
					{
						continue;
					}
					if (arry[i][j] == '#')
					{
						canPlace = false;
					}
				}
			}
			if (canPlace)
			{
				for (int i = 0; i < length; i++)
				{
					arry[r + i][c] = '#';
				}
				count += length;
				placed++;
			}
		}
		else
		{
			for (int i = r - 1; i <= r + 1; i++)
			{
				for (int j = c - 1; j <= c + length && j <= 9; j++)
				{
					if (i < 0 || j < 0 || i > 9 || j > 9)
					{
						continue;
					}
					if (arry[i][j] == '#')
					{
						canPlace = false;
					}
				}
			}
			if (canPlace)
			{
				for (int i = 0; i < length; i++)
				{
					arry[r][c + i] = '#';
				}
				count += length;
				placed++;
			}
		}
	}
}

void boat()
{
	int place = 0;
	char ch;
	clear();
	printf("Сколько кораблей вы хотите выставить? (от 1 до 10): ");
	scanf_s("%d", &place);
	while (place < 1 || place > 10) {
		printf("Ошибка! Введите число от 1 до 10: ");
		scanf_s("%d", &place);
	}

	while (place > 0) {
		int r = -1, c = -1, length, isMorizontal;
		clear();
		draw();
		printf("\nТаблица кораблей:\n");
		printf("\n Введите строку (2-9): ");
		scanf_s("%d", &row);
		r = row - 1;

		printf("\n Введите столбик (Б - И): ");
		scanf_s(" %c", &ch, 1);
		if (ch >= 'Б' && ch <= 'И') {
			c = ch - 'Б' + 1;
		}
		else if (ch >= 'б' && ch <= 'и') {
			c = ch - 'б' + 1;
		}

		printf("\n Введите длину (1-4): ");
		scanf_s("%d", &length);
		printf("\n Ориентация (1 - вертикально, 0 - горизонтально): ");
		scanf_s("%d", &isMorizontal);

		bool canPlace = true;
		if (length >= 1 && length <= 4 && isMorizontal == 1 && r >= 1 && r + length - 1 <= 8 && c >= 1 && c <= 8) {
			for (int i = r - 1; i <= r + length; i++) {
				for (int j = c - 1; j <= c + 1; j++) {
					if (arry[i][j] == '#') canPlace = false;
				}
			}
			if (canPlace) {
				for (int i = 0; i < length; i++) arry[r + i][c] = '#';
				count += length;
				place--;
			}
			else {
				printf("Error! Клетки рядом или уже заняты.\n");
				Sleep(1500);
			}
		}
		else if (length >= 1 && length <= 4 && isMorizontal == 0 && r >= 1 && r <= 8 && c >= 1 && c + length - 1 <= 8) {
			for (int i = r - 1; i <= r + 1; i++) {
				for (int j = c - 1; j <= c + length; j++) {
					if (arry[i][j] == '#') canPlace = false;
				}
			}
			if (canPlace) {
				for (int i = 0; i < length; i++) arry[r][c + i] = '#';
				count += length;
				place--;
			}
			else {
				printf("Error! Клетки рядом или уже заняты.\n");
				Sleep(1500);
			}
		}
		else {
			printf("Error! Выход за границы поля или неверная длина.\n");
			Sleep(1500);
		}
	}
}

void Player()
{
	int shot = 0; // выстрелы
	char cf;
	while (true) {
		int r = -1, c = -1;
		clear();
		draw();
		printf("\nТаблица игрока (выстрел): ");
		printf("\n Введите строку (2-9): ");
		scanf_s("%d", &row);
		r = row - 1;

		printf("\n Введите столбик (Б - Й): ");
		scanf_s(" %c", &cf, 1);
		if (cf >= 'Б' && cf <= 'Й') {
			c = cf - 'Б' + 1;
		}
		else if (cf >= 'б' && cf <= 'й') {
			c = cf - 'б' + 1;
		}

		if (r >= 1 && r <= 8 && c >= 1 && c <= 8) {
			if (arry[r][c] == '#') {
				arry[r][c] = 'X';
				count--;
				if (count == 0) {
					break;
				}
			}
			else if (arry[r][c] == '.') {
				arry[r][c] = '*';
			}
			shot++;
		}
		else {
			printf("Координаты выходят за границы поля!\n");
			Sleep(1000);
		}
	}
}

void logo()
{
	HANDLE с = GetStdHandle(STD_OUTPUT_HANDLE); //меняет цвет следующего выводимого в консоль текста на ярко-бирюзовый. HANDLE - из библиотеки <windows.h>, с -переменная, GetStdHandle - запрашивает ввод и вывод, STD_OUTPUT_HANDLE - стандартный вывод
	SetConsoleTextAttribute(с, 11); //устанавливает ярко-голубой цвет текста в консоли

	printf("  __  __  ____  _____   _____ _  __ ____   _   _    ____   ____   _   _ \n");
	printf(" |  \\/  |/ __ \\|  __ \\ / ____| |/ // __ \\ | \\_/ |  |  _ \\ / __ \\ | \\_/ |\n");
	printf(" | \\  / | |  | | |__) | |    | ' /| |  | ||  /  |  | |_) | |  | ||  /  |\n");
	printf(" | |\\/| | |  | |  _  /| |    |  < | |  | || / / |  |  _ <| |  | || / / |\n");
	printf(" | |  | | |__| | | \\ \\| |____| . \\| |__| ||/ /| |  | |_) | |__| ||/ /| |\n");
	printf(" |_|  |_|\\____/|_|  \\_\\\\_____|_|\\_\\\\____/ |_/ |_|  |____/ \\____/ |_/ |_|\n");
	printf("========================================================================\n");

	SetConsoleTextAttribute(с, 7); // устанавливает белый цвет текста в консоли

}

void win()
{
	if (count == 0)
	{
		printf("\nВы выиграли!\n");
	}
	else
	{
		printf("\nВы проиграли!\n");
	}

}


int main()
{

	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	srand((unsigned int)time(NULL));

	line();

	logo();

	if (!menu()) 
	{ 
		return 0;
	} // !menu то же самое, что menu == false

	random();
	Player();
	clear();
	draw();
	win();

	return 0;
}