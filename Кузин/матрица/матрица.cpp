#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include <time.h>

const int B_SIZE = 12;

char ti[B_SIZE][B_SIZE];
char wrag[B_SIZE][B_SIZE];
char cim = '.';  // прочее заполнение
char cim1 = '0'; // корабль
char cim2 = '#'; // промах
char cim3 = '*'; // попадание
int schet = 10;

struct ship {
	bool isHor;
	int x;
	int y;
	int razm;
};

ship odn = { true, 4, 7, 1 };
ship dwu = { true, 7, 2, 2 };
ship tri = { true, 1, 8, 3 };
ship chetir = { true, 9, 3, 4 };

// Вспомогательная рекурсивная функция для поиска целых палуб корабля
bool has_intact_parts(char field[B_SIZE][B_SIZE], int x, int y, bool visited[B_SIZE][B_SIZE]) {
	if (x < 1 || x > 10 || y < 1 || y > 10 || visited[y][x]) {
		return false;
	}

	visited[y][x] = true;

	// Если нашли хотя бы одну целую палубу — корабль ещё жив
	if (field[y][x] == cim1) {
		return true;
	}

	// Если клетка подбита, проверяем соседние клетки по горизонтали и вертикали
	if (field[y][x] == cim3) {
		return has_intact_parts(field, x + 1, y, visited) ||
			has_intact_parts(field, x - 1, y, visited) ||
			has_intact_parts(field, x, y + 1, visited) ||
			has_intact_parts(field, x, y - 1, visited);
	}

	return false;
}

// Основная функция проверки: true — уничтожен, false — только ранен
bool is_ship_sunk(char field[B_SIZE][B_SIZE], int x, int y) {
	bool visited[B_SIZE][B_SIZE] = { false };
	return !has_intact_parts(field, x, y, visited);
}

// Рекурсивная функция для обводки всех палуб уничтоженного корабля
void outline_ship_dfs(char field[B_SIZE][B_SIZE], int x, int y, bool visited[B_SIZE][B_SIZE]) {
	if (x < 1 || x > 10 || y < 1 || y > 10 || visited[y][x]) {
		return;
	}
	if (field[y][x] != cim3) {
		return;
	}

	visited[y][x] = true;

	// Ставим символ промаха '#' во все 8 соседних клеток, если там пусто ('.')
	for (int dy = -1; dy <= 1; dy++) {
		for (int dx = -1; dx <= 1; dx++) {
			int nx = x + dx;
			int ny = y + dy;
			if (nx >= 1 && nx <= 10 && ny >= 1 && ny <= 10) {
				if (field[ny][nx] == cim) {
					field[ny][nx] = cim2;
				}
			}
		}
	}

	// Переходим к соседним подбитым палубам этого же корабля
	outline_ship_dfs(field, x + 1, y, visited);
	outline_ship_dfs(field, x - 1, y, visited);
	outline_ship_dfs(field, x, y + 1, visited);
	outline_ship_dfs(field, x, y - 1, visited);
}

// Запуск обводки уничтоженного корабля на указанном поле
void outline_sunk_ship(char field[B_SIZE][B_SIZE], int x, int y) {
	bool visited[B_SIZE][B_SIZE] = { false };
	outline_ship_dfs(field, x, y, visited);
}

void table() {
	for (int k = 0; k < B_SIZE; k++) {
		for (int j = 0; j < B_SIZE; j++) {
			if (k == 0 || k == B_SIZE - 1) {
				ti[k][j] = '-';
			}
			else if (j == 0 || j == B_SIZE - 1) {
				ti[k][j] = '|';
			}
			else {
				ti[k][j] = cim;
			}
		}
	}
}

void table2() {
	for (int k = 0; k < B_SIZE; k++) {
		for (int j = 0; j < B_SIZE; j++) {
			if (k == 0 || k == B_SIZE - 1) {
				wrag[k][j] = '-';
			}
			else if (j == 0 || j == B_SIZE - 1) {
				wrag[k][j] = '|';
			}
			else {
				wrag[k][j] = cim;
			}
		}
	}
}

void vod() {
	system("cls");
	printf("     A Б В Г Д Е Ж З И К");
	printf("			");
	printf("     A Б В Г Д Е Ж З И К");
	printf("\n");
	for (int i = 0; i < B_SIZE; i++) {
		if (i != 0 && i != 11) {
			if (i == 10) {
				printf("%d ", i);
			}
			else {
				printf("%d  ", i);
			}
		}
		else {
			printf("   ");
		}
		for (int j = 0; j < B_SIZE; j++) {
			if (ti[i][j] == '-' || ti[i][j] == '|') {
				printf("\033[33m%c\033[0m ", ti[i][j]);
			}
			else if (ti[i][j] == '.') {
				printf("\033[34m%c\033[0m ", ti[i][j]);
			}
			else if (ti[i][j] == '#') {
				printf("\033[36m%c\033[0m ", ti[i][j]);
			}
			else if (ti[i][j] == '*') {
				printf("\033[31m%c\033[0m ", ti[i][j]);
			}
			else if (ti[i][j] == '0') {
				printf("\033[32m%c\033[0m ", ti[i][j]);
			}
			else {
				printf("\033[36m%c\033[0m ", ti[i][j]);
			}
		}
		printf("			");
		if (i != 0 && i != 11) {
			if (i == 10) {
				printf("%d ", i);
			}
			else {
				printf("%d  ", i);
			}
		}
		else {
			printf("   ");
		}
		for (int k = 0; k < B_SIZE; k++) {
			if (wrag[i][k] == '-' || wrag[i][k] == '|') {
				printf("\033[33m%c\033[0m ", wrag[i][k]);
			}
			else if (wrag[i][k] == '.') {
				printf("\033[34m%c\033[0m ", wrag[i][k]);
			}
			else if (wrag[i][k] == '#') {
				printf("\033[36m%c\033[0m ", wrag[i][k]);
			}
			else if (wrag[i][k] == '*') {
				printf("\033[31m%c\033[0m ", wrag[i][k]);
			}
			else if (wrag[i][k] == '0') {
				printf("\033[32m%c\033[0m ", wrag[i][k]);
			}
			else {
				printf("\033[36m%c\033[0m ", wrag[i][k]);
			}
		}
		printf("\n");
	}
	printf("\nОсталось ваших кораблей: %d\n\n", schet);
}

bool can_place_ship(ship* q, int x, int y, bool isHor) {
	int razm = q->razm;
	int end_x = isHor ? x + razm - 1 : x;
	int end_y = isHor ? y : y + razm - 1;

	if (x < 1 || y < 1 || end_x > 10 || end_y > 10) {
		return false;
	}

	for (int row = y - 1; row <= end_y + 1; row++) {
		for (int col = x - 1; col <= end_x + 1; col++) {
			if (ti[row][col] == cim1) {
				return false;
			}
		}
	}
	return true;
}

bool mena(ship* z, int x, int y, bool ish) {
	if (!can_place_ship(z, x, y, ish)) {
		return false;
	}

	z->x = x;
	z->y = y;
	z->isHor = ish;

	for (int i = 0; i < z->razm; i++) {
		if (ish) {
			ti[y][x + i] = cim1;
		}
		else {
			ti[y + i][x] = cim1;
		}
	}
	return true;
}

void popodanie() {
	int v;
	char q;
	int m;
	printf("1 - по врагу\n");
	printf("2 - по мне\n");
	printf("> ");
	int h;
	scanf_s("%d", &h);

	printf("куда выстрелить (строка 1-10 и буква А-К)\n");
	printf("Строка > ");
	scanf_s("%d", &v);
	printf("Буква > ");
	scanf_s(" %c", &q, 1);

	if (v < 1 || v > 10) {
		printf("Неверная строка! Допустимо от 1 до 10.\n");
		Sleep(1500);
		return;
	}
	switch (q) {
	case 'А': case 'а': m = 1; break;
	case 'Б': case 'б': m = 2; break;
	case 'В': case 'в': m = 3; break;
	case 'Г': case 'г': m = 4; break;
	case 'Д': case 'д': m = 5; break;
	case 'Е': case 'е': m = 6; break;
	case 'Ж': case 'ж': m = 7; break;
	case 'З': case 'з': m = 8; break;
	case 'И': case 'и': m = 9; break;
	case 'К': case 'к': m = 10; break;
	default:
		printf("Неверная буква, выбран столбец А\n");
		m = 1;
		break;
	}

	if (h == 1) {
		int g;
		printf("1 - попал (ранен)\n");
		printf("2 - не попал\n");
		printf("3 - попал (уничтожен)\n");
		printf("> ");
		scanf_s("%d", &g);
		if (g == 1) {
			wrag[v][m] = cim3;
		}
		else if (g == 2) {
			wrag[v][m] = cim2;
		}
		else if (g == 3) {
			wrag[v][m] = cim3;
			outline_sunk_ship(wrag, m, v); // Обводим уничтоженный корабль врага
		}
		else {
			printf("ERROR\n");
			Sleep(1000);
		}
	}
	else if (h == 2) {
		if (ti[v][m] == cim1) {
			ti[v][m] = cim3;
			if (is_ship_sunk(ti, m, v)) {
				outline_sunk_ship(ti, m, v); // Обводим свой уничтоженный корабль
				schet--;
				printf("\033[31mКорабль УНИЧТОЖЕН!\033[0m\n");

				if (schet == 0) {
					printf("Все ваши корабли потоплены! Игра окончена.\n");
				}
			}
			else {
				printf("\033[33mКорабль РАНЕН!\033[0m\n");
			}
			Sleep(1000);
		}
		else if (ti[v][m] == '.') {
			ti[v][m] = cim2;
		}
		else {
			printf("Сюда уже стреляли!\n");
			Sleep(1000);
		}
	}
}

void Random_Ship_plase() {
	table();
	schet = 10;

	int c1 = 0;
	int c2 = 0;
	int c3 = 0;
	int c4 = 0;

	while (c4 < 1) {
		int x = 1 + rand() % 10;
		int y = 1 + rand() % 10;
		bool ish = (rand() % 2 == 1);
		if (mena(&chetir, x, y, ish)) {
			c4++;
		}
	}
	while (c3 < 2) {
		int x = 1 + rand() % 10;
		int y = 1 + rand() % 10;
		bool ish = (rand() % 2 == 1);
		if (mena(&tri, x, y, ish)) {
			c3++;
		}
	}
	while (c2 < 3) {
		int x = 1 + rand() % 10;
		int y = 1 + rand() % 10;
		bool ish = (rand() % 2 == 1);
		if (mena(&dwu, x, y, ish)) {
			c2++;
		}
	}
	while (c1 < 4) {
		int x = 1 + rand() % 10;
		int y = 1 + rand() % 10;
		if (mena(&odn, x, y, true)) {
			c1++;
		}
	}
}

void Ship_place() {
	printf("какой поставить корабль (1-4)\n");
	printf("> ");
	int a;
	scanf_s("%d", &a);

	printf("введите координаты (строка 1-10 и буква А-К)\n");
	int c;
	int b;
	char z;
	printf("Строка > ");
	scanf_s("%d", &b);
	printf("Буква > ");
	scanf_s(" %c", &z, 1);

	switch (z) {
	case 'А': case 'а': c = 1; break;
	case 'Б': case 'б': c = 2; break;
	case 'В': case 'в': c = 3; break;
	case 'Г': case 'г': c = 4; break;
	case 'Д': case 'д': c = 5; break;
	case 'Е': case 'е': c = 6; break;
	case 'Ж': case 'ж': c = 7; break;
	case 'З': case 'з': c = 8; break;
	case 'И': case 'и': c = 9; break;
	case 'К': case 'к': c = 10; break;
	default:
		printf("Неверная буква, выбран столбец А\n");
		c = 1;
		break;
	}

	printf("горизонтально?\n");
	printf("1 - да ; 2 - нет\n");
	printf("> ");
	int h;
	scanf_s("%d", &h);
	bool ish = (h == 1);

	bool ok = false;
	if (a == 1) ok = mena(&odn, c, b, ish);
	else if (a == 2) ok = mena(&dwu, c, b, ish);
	else if (a == 3) ok = mena(&tri, c, b, ish);
	else if (a == 4) ok = mena(&chetir, c, b, ish);
	else {
		printf("Неверный размер корабля!\n");
		Sleep(1500);
		return;
	}

	if (!ok) {
		printf("Нельзя поставить корабль сюда (касание или выход за поле)!\n");
		Sleep(1500);
	}
}

int main() {
	srand((unsigned int)time(NULL));
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	setlocale(LC_ALL, "Russian");
	table();
	table2();
	vod();

	while (true) {
		char vibor;
		printf("1 - поставить корабль\n");
		printf("2 - выстрел\n");
		printf("3 - выход\n");
		printf("> ");
		scanf_s(" %c", &vibor, 1);

		if (vibor == '1') {
			printf("1 - случайная расстановка\n");
			printf("2 - расстановка вручную\n");
			printf("> ");
			int vibor2;
			scanf_s("%d", &vibor2);
			if (vibor2 == 1) {
				Random_Ship_plase();
				vod();
			}
			else if (vibor2 == 2) {
				Ship_place();
				vod();
			}
		}
		else if (vibor == '2') {
			popodanie();
			vod();
		}
		else if (vibor == '3') {
			break;
		}
		else {
			printf("ERROR\n");
		}
	}
	return 0;
}
