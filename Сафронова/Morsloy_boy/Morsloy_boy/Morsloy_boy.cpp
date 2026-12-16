#include <iostream>
#include <cstdio>   // Для printf и scanf
#include <windows.h>
#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h> // библиотека для русского языка


const int h = 10; // высота
const int w = 10; // ширина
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
	for (int i = 0; i < h; i++) 
	{
		for (int j = 0; j < w; j++) 
		{ 
			arry[i][j] = fru[i][j] = '.'; 
		}
	}

	for (int j = 0; j < w; j++) 
	{ 
		arry[0][j] = '_';
		fru[0][j] = '_';
		arry[9][j] = '_'; 
		fru[9][j] = '_'; 
	}
	for (int i = 1; i < 9; i++)
	{ 
		arry[i][0] = '|'; 
		fru[i][0] = '|'; 
		arry[i][9] = '|'; 
		fru[i][9] = '|';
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
	int num = 0;
	int place = 0;
	char ch;
	int l = -1;

	clear();
		printf("Сколько кораблей вы хотите выставить? (от 1 до 10): ");
		scanf_s("%d", &place);

	while (place < 1 || place > 10) 
	{ 
		if (place < 1) 
		{
			printf("Нельзя поставить меньше одного коробля!"); 
			Sleep(2000);
			exit(0); // выход, взято из подключённой библиотеки
		}
		else if (place > 10) 
		{ 
			printf("Нельзя поставить больше десяти кораблей!"); 
			Sleep(2000); 
			exit(0);
		}

	}
		
	while (place > 0)
	{
		int row, col, length, isMorizontal;

		clear();
		draw();
		printf("\nТаблица кораблей:\n");

		printf("\n Введите строку (Б - И):  "); 
		scanf_s(" %c", &ch, 1);

		if (ch >= 'Б' && ch <= 'И') {
			l = ch - 'Б' + 1;
		}
		else if (ch >= 'б' && ch <= 'и') {
			l = ch - 'б' + 1;
		}

		printf("\n Введите столбик (2-9): ");
		scanf_s("%d", &col);

		printf("\n Введите длину (1-4): ");
		scanf_s("%d", &length);

		printf("\n Ориентация (1 - вертикально, 0 - горизонтально): ");
		scanf_s("%d", &isMorizontal);

		int r = l;
		int c = col;
		bool canPlace = true;

		if (length >= 1 && length <= 4)
		{
			bool canPlace = true;

			if (isMorizontal == 1 && r >= 1 && r + length - 1 <= 8 && c >= 1 && c <= 8) 
			{ // вертикально
				for (int i = r - 1; i <= r + length; i++)
				{
					for (int j = c - 1; j <= c + 1; j++) 
					{
						if (arry[i][j] == '#') canPlace = false;
					}
				}
				}
				if (canPlace) 
				{
					for (int i = 0; i < length; i++) arry[r + i][c] = '#';
					count += length;
					place--;
				}
			}
			else if (isMorizontal == 0 && r >= 1 && r <= 8 && c >= 1 && c + length - 1 <= 8) 
			{ // горизонтально
			for (int i = r - 1; i <= r + 1; i++) 
			{
				for (int j = c - 1; j <= c + length; j++) 
				{
					if (arry[i][j] == '#') canPlace = false;
				}
			}
				
				if (canPlace) {
					for (int i = 0; i < length; i++) 
					{ 
						arry[r][c + i] = '#'; 
					}
					count += length;
					place--;
				}
			}
			else 
			{
				printf("Error! Выход за границы поля.\n");
				Sleep(1500);
			}

			if (!canPlace) {
				printf("Error! Клетки уже заняты.\n");
				Sleep(1500);
			}
		}
	}

void Player()
{
	int shot = 0; // выстрелы 
	char cf;
	int r = -1;

	while (true)
	{
		row = 0;
		clear(); 
		draw();
		printf("\nТаблица игрока (выстрел): ");

		printf("\n Введите строку (Б - И): ");
		scanf_s(" %c", &cf, 1);

		if (cf >= 'Б' && cf <= 'И') {
			r = cf - 'Б' + 1;
		}
		else if (cf >= 'б' && cf <= 'и') {
			r = cf - 'б' + 1;
		}

		printf("\n Введите столбик (2-9): ");
		scanf_s("%d", &col);

		int c = col - 1;

		if (r >= 1 && r <= 8 && c >= 1 && c <= 8) 
		{
			if (arry[r][c] == '#') 
			{
				arry[r][c] = 'X';
				count--;
				if (count == 0) { break; }
			}
			else if (arry[r][c] == '.') 
			{
				arry[r][c] = '*';
			}

			shot++;
		}
		else 
		{
			printf("Координаты выходят за границы поля!\n");
			Sleep(1000);
		}
	}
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

bool mode()
{
	int mode;
	while (true) 
	{
		printf("\nВыберите режим (2 - Бот): ");
		scanf_s("%d", &mode);
		 if (mode == 2) 
		{ 
			random();  
			return true;
		}
		else 
		{
			printf("Ошибка! Вы вели не ту цифру."); 
			Sleep(2000); 
			return false; 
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

	mode();
	Player();
	clear();
	draw();
	win();

	return 0;
}