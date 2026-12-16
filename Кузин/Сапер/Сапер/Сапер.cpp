//предпроцессорные директивы
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <locale.h>

#define SIZE 12

//=====Код=======

//инициализация полей
char pole[SIZE][SIZE];
int bomb[SIZE][SIZE];
bool game_over = false; // флаг окончания текущей партии

//Функция заполнения поля
void napolnenie() {
	for (int i = 0; i < SIZE; i++) {
		for (int j = 0; j < SIZE; j++) {
			if ((i == 0 && j == 0) || (i == SIZE - 1 && j == SIZE - 1) || (i == 0 && j == SIZE - 1) || (i == SIZE - 1 && j == 0)) {
				pole[i][j] = '+';
			}
			else if (i == 0 || i == SIZE - 1) {
				pole[i][j] = '-';
			}
			else if (j == 0 || j == SIZE - 1) {
				pole[i][j] = '|';
			}
			else {
				pole[i][j] = '.';
			}
			bomb[i][j] = 0;
		}
	}
}

//Вывод поля игрока
void vivod() {
	system("cls");
	for (int i = 0; i < SIZE; i++) {
		if (i == 0 || i == SIZE - 1) {
			printf("    Y  ");
		}
		else {
			printf("%d ", i);	
		}
	}
	printf("\n");
	for (int i = 0; i < SIZE; i++) {
		if (i == 0 || i == SIZE - 1) {
			printf("X    ");
		}
		if (i != 0 && i != SIZE - 1) {
			if (i < 10) {
				printf("%d    ", i);
			}
			else if (i < 100) {
				printf("%d   ", i);
			}
			else {
				printf("%d  ", i);
			}
		}
		for (int j = 0; j < SIZE; j++) {
			switch (pole[i][j]) {
			case '1': printf("\033[94m%c \033[0m", pole[i][j]); break; // синий
			case '2': printf("\033[92m%c \033[0m", pole[i][j]); break; // зеленый
			case '3': printf("\033[96m%c \033[0m", pole[i][j]); break; // ярко-голубой
			case '4': printf("\033[95m%c \033[0m", pole[i][j]); break; // фиолетовый
			case 'F': printf("\033[93m%c \033[0m", pole[i][j]); break; // желтый
			case '*': printf("\033[91m%c \033[0m", pole[i][j]); break; // красный
			default:  printf("%c ", pole[i][j]); break;
			}
		}
		printf("\n");
	}
}

//создание бомб
void bombi() {
	for (int i = 1; i < SIZE - 1; i++) {
		for (int j = 1; j < SIZE - 1; j++) {
			if (rand() % 10 < 2) { // вероятность появления бомбы 20%
				bomb[i][j] = 9;
			}
		}
	}
}

//функция проверки на наличие бомб вокруг клетки
char check_bombs(int x, int y) {
	int count = 0;
	for (int i = x - 1; i <= x + 1; i++) {
		for (int j = y - 1; j <= y + 1; j++) {
			if (i >= 1 && i < SIZE - 1 && j >= 1 && j < SIZE - 1) {
				if (bomb[i][j] == 9) {
					count++;
				}
			}
		}
	}
	return '0' + count; // возвращаем количество бомб вокруг клетки
}

//Функция отображения всех бомб на поле при поражении игрока
void show_bombs() {
	for (int i = 1; i < SIZE - 1; i++) {
		for (int j = 1; j < SIZE - 1; j++) {
			if (bomb[i][j] == 9) {
				pole[i][j] = '*';
			}
		}
	}
}

//Функция открытия всех рядом стоящих пустых клеток	
void open_empty_cells(int x, int y) {
	if (x < 1 || x >= SIZE - 1 || y < 1 || y >= SIZE - 1) {
		return;
	}
	if (pole[x][y] != '.') {
		return;
	}
	pole[x][y] = check_bombs(x, y);
	if (pole[x][y] == '0') {
		for (int i = x - 1; i <= x + 1; i++) {
			for (int j = y - 1; j <= y + 1; j++) {
				if (i != x || j != y) {
					open_empty_cells(i, j);
				}
			}
		}
	}
}

//Функция установки и снятия флага
void flag(int x, int y) {
	if (x < 1 || x >= SIZE - 1 || y < 1 || y >= SIZE - 1) {
		printf("Неверные координаты!\n");
		return;
	}
	if (pole[x][y] == '.') {
		pole[x][y] = 'F';
	}
	else if (pole[x][y] == 'F') {
		pole[x][y] = '.';
	}
	else {
		printf("Нельзя поставить флаг на эту клетку!\n");
	}
}

//Функция проверки на победу
bool check_win() {
	for (int i = 1; i < SIZE - 1; i++) {
		for (int j = 1; j < SIZE - 1; j++) {
			if ((pole[i][j] == '.' || pole[i][j] == 'F') && bomb[i][j] != 9) {
				return false;
			}
		}
	}
	return true;
}

//Функция хода игрока
void hod() {
	int x, y;
	printf("Введите координаты хода (x y): ");
	if (scanf_s("%d %d", &x, &y) != 2) {
		while (getchar() != '\n');
		printf("Ошибка ввода!\n");
		return;
	}
	if (x < 1 || x >= SIZE - 1 || y < 1 || y >= SIZE - 1) {
		printf("Неверные координаты!\n");
		return;
	}
	if (pole[x][y] == 'F') {
		printf("Сначала снимите флаг с этой клетки!\n");
		return;
	}
	if (bomb[x][y] == 9 && pole[x][y] != 'F') {
		show_bombs(); // открываем все мины на поле
		vivod();      // выводим поле с минами
		printf("Вы подорвались на бомбе! Игра окончена.\n");
		game_over = true;
		return;
	}

	open_empty_cells(x, y);
}

//Главная функция
int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	srand((unsigned int)time(NULL));

	while (true) {
		game_over = false;
		napolnenie();
		bombi();
		vivod();

		while (!game_over) {
			int vibor;
			printf("1 - ход\n");
			printf("2 - поставить/снять флаг\n");
			printf("3 - начать заново\n");
			printf("4 - закончить игру\n");
			printf("> ");

			if (scanf_s("%d", &vibor) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода!\n");
				continue;
			}

			if (vibor == 1) {
				hod();
				if (!game_over) {
					vivod();
					if (check_win()) {
						printf("Поздравляю! Вы победили!\n");
						game_over = true;
					}
				}
			}
			else if (vibor == 2) {
				int x, y;
				printf("Введите координаты для флага (x y): ");
				if (scanf_s("%d %d", &x, &y) != 2) {
					while (getchar() != '\n');
					printf("Ошибка ввода!\n");
				}
				else {
					flag(x, y);
					vivod();
				}
			}
			else if (vibor == 3) {
				break; // прерываем текущую игру для мгновенного перезапуска
			}
			else if (vibor == 4) {
				return 0; // полный выход из программы
			}
		}

		// Запрос на перезапуск после победы или подрыва
		if (game_over) {
			int restart;
			printf("\nСыграть еще раз? (1 - да, 2 - выход): ");
			if (scanf_s("%d", &restart) != 1 || restart != 1) {
				break;
			}
		}
	}

	return 0;
}