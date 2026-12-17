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
int count = 0; // счетчик
int enemyCount = 20; // сколько клеток кораблей противника ещё не потоплено

int shipR = 0, shipC = 0;
int row = 0, col = 0;

void clear()
{
    system("cls"); // Функция очистки
}

void line()
{
// Все клетки поля свободны, включая A1 и крайние строки/столбцы
    for (int i = 0; i < h; i++) 
    {
        for (int j = 0; j < w; j++) 
        {
        arry[i][j] = fru[i][j] = '.';
        }
    }
}

void draw() {
    const char cols[] = "АБВГДЕЖЗИК"; // 10 букв без Й

    printf("   "); // Заголовок столбцов (А–К без Й)
    for (int j = 0; j < w; j++) {
        printf(" %c ", cols[j]);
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
        printf(" %c ", cols[j]);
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

        else if (choice == 0) { return false; }
        else
    {
        printf("Ошибка! Вы ввели не ту цифру.");
        Sleep(2000);
    }
    }
}

int first()
{
    int who;
    while (true)
    {
        printf("\n Кто ходит первым? (1 - противник, 2 - пользователь): ");
        scanf_s("%d", &who);

        if (who == 1 || who == 2)
        {
            return who;
        }
        printf("Ошибка! Введите 1 или 2.");
        Sleep(1500);
    }
}

int letter(char ch) {
    if (ch >= 'А' && ch <= 'И') {
        return ch - 'А';
    }
    if (ch == 'К') {
        return 9; // индекс последнего столбца (вместо 10)
    }
    if (ch >= 'а' && ch <= 'и') {
        return ch - 'а';
    }
    if (ch == 'к') {
        return 9;
    }
    return -1; // не буква А-К
}

void random()
{
    int ships[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 }; //корабли: 1 четырёхпалубный, 2 трёхпалубных, 3 двухпалубных, 4 однопалубных
    int num = 10;
    int placed = 0;

    while (placed < num) 
    {
        int length = ships[placed];
        int ver = rand() % 2; // 1 - вертикально, 0 - горизонтально
        int r, c;

        if (ver == 1) 
        {
            r = rand() % (h - length + 1); // чтобы корабль не вылез за нижнюю границу
            c = rand() % w;
        }
        else 
        {
            r = rand() % h;
            c = rand() % (w - length + 1); // чтобы корабль не вылез за правую границу
        }

        bool canPlace = true;
        if (ver == 1)
        {
            for (int i = r - 1; i <= r + length; i++)
            {
                for (int j = c - 1; j <= c + 1; j++)
                {
                    if (i < 0 || j < 0 || i >= h || j >= w)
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
        for (int j = c - 1; j <= c + length; j++)
        {
            if (i < 0 || j < 0 || i >= h || j >= w)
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
    int left[5] = { 0, 4, 3, 2, 1 }; // сколько осталось кораблей длиной 1, 2, 3, 4
    int isMorizontal;

    clear();
    printf("Сколько кораблей вы хотите выставить? (от 1 до 10): ");
    scanf_s("%d", &place);
    while (place < 1 || place > 10) 
    {
        printf("Ошибка! Введите число от 1 до 10: ");
        scanf_s("%d", &place);
    }

    while (place > 0) 
    {
        int r = -1, c = -1, length,

        izontal;
        clear();
        draw();
        printf("\nТаблица кораблей:\n");
        printf("\n Введите строку (1-10): ");
        scanf_s("%d", &row);
        r = row - 1;

        printf("\n Введите столбик (А - Й): ");
        scanf_s(" %c", &ch, 1);
        c = letter(ch);

        printf("\n Введите длину (1-4): ");
        scanf_s("%d", &length);
        printf("\n Ориентация (1 - вертикально, 0 - горизонтально): ");
        scanf_s("%d", &isMorizontal);

        if (length >= 1 && length <= 4 && left[length] == 0) 
        {
            printf("Error! Корабли такой длины закончились.\n");
            Sleep(1500);
            continue;
        }

        bool canPlace = true;
        if (length >= 1 && length <= 4 && isMorizontal == 1 && r >= 0 && r + length - 1 <= h - 1 && c >= 0 && c <= w - 1) 
        {
            for (int i = r - 1; i <= r + length; i++) 
            {
                for (int j = c - 1; j <= c + 1; j++) 
                {
                    if (i < 0 || j < 0 || i >= h || j >= w) { continue; }
                    if (arry[i][j] == '#') { canPlace = false; }
                }
            }
            if (canPlace) 
            {
                for (int i = 0; i < length; i++) { arry[r + i][c] = '#';}
                count += length;
                left[length]--;
                place--;
            }
            else 
            {
                printf("Error! Клетки рядом или уже заняты.\n");
                Sleep(1500);
            }
    }
    else if (length >= 1 && length <= 4 && isMorizontal == 0 && r >= 0 && r <= h - 1 && c >= 0 && c + length - 1 <= w - 1) 
        {
            for (int i = r - 1; i <= r + 1; i++) 
            {
                for (int j = c - 1; j <= c + length; j++) 
                {
                    if (i < 0 || j < 0 || i >= h || j >= w) { continue; }
                    if (arry[i][j] == '#') canPlace = false;
                }
            }
            if (canPlace) 
            {
                for (int i = 0; i < length; i++) { arry[r][c + i] = '#'; }
                count += length;
                left[length]--;
                place--;
            }
            else 
            {
                printf("Error! Клетки рядом или уже заняты.\n");
                Sleep(1500);
            }
    }
    else 
    {
        printf("Error! Выход за границы поля или неверная длина.\n");
        Sleep(1500);
    }
    }
}

bool Player()
{
    char cf;
    int answer;
    int r, c;

    while (true) 
    {
        r = -1;
        c = -1;
        printf("\nВаш ход (выстрел по полю противника): ");
        printf("\n Введите строку (1-10): ");
        scanf_s("%d", &row);
        r = row - 1;

        printf("\n Введите столбик (А - К): ");
        scanf_s(" %c", &cf, 1);
        c = letter(cf);

        if (r < 0 || r >= h || c < 0 || c >= w) 
        {
            printf("Координаты выходят за границы поля!\n");
            Sleep(1000);
        }
        else if (fru[r][c] != '.') 
        {
            printf("Вы уже стреляли в эту клетку!\n");
            Sleep(1000);
        }
        else 
        {
            break;
        }
    }

    printf("\n Вы попали? (1 - да, 0 - нет): ");
    scanf_s("%d", &answer);
    while (answer != 1 && answer != 0) 
    {
        printf("Ошибка! Введите 1 или 0: ");
        scanf_s("%d", &answer);
    }

    if (answer == 1) 
    {
        fru[r][c] = '#';
        enemyCount--;
        return true;
    }
    fru[r][c] = '*';
    return false;
}

bool Enemy()
{
    char cf;
    int r, c;

    while (true) 
    {
        r = -1;
        c = -1;
        printf("\nХод противника (он стреляет по вашему полю): ");
        printf("\n Введите строку (1-10): ");
        scanf_s("%d", &row);
        r = row - 1;

        printf("\n Введите столбик (А - К): ");
        scanf_s(" %c", &cf, 1);
        c = letter(cf);

        if (r < 0 || r >= h || c < 0 || c >= w) 
        {
            printf("Координаты выходят за границы поля!\n");
            Sleep(1000);
        }
        else if (arry[r][c] == 'X' || arry[r][c] == '*') 
        {
            printf("Противник уже стрелял в эту клетку!\n");
            Sleep(1000);
        }
        else 
        {
            break;
        }
    }

    if (arry[r][c] == '#') 
    {
        arry[r][c] = 'X';
        count--;
        printf("\nПротивник попал!\n");
        Sleep(1500);
        return true;
    }
    arry[r][c] = '*';
    printf("\nПротивник промахнулся!\n");
    Sleep(1500);
    return false;
}

void logo()
{
    HANDLE с = GetStdHandle(STD_OUTPUT_HANDLE); //меняет цвет следующего выводимого в консоль текста на ярко-бирюзовый. HANDLE - из библиотеки <windows.h>, с -переменная, GetStdHandle - запрашивает ввод и вывод, STD_OUTPUT_HANDLE - стандартный вывод
    SetConsoleTextAttribute(с, 11); //устанавливает ярко-голубой цвет текста в консоли

    printf("  __  __  ____  _____   _____ _  __ ____   _   _    ____   ____   _   _ \n");
    printf(" |  \\/  |/ __ \\|  __ \\ / ____| |/ // __ \\ | \\_/ |  |_ \\ / __ \\ | \\_/ |\n");
    printf(" | \\  / | |  | | |__) | |    | ' /| |  | ||  /  |  | |_) | |  | ||  /  |\n");
    printf(" | |\\/| | |  | |  _  /| |    |  < | |  | || / / |  |  _ <| |  | || / / |\n");
    printf(" | |  | | |__| | | \\ \\| |____| . \\| |__| ||/ /| |  | |_) | |__| ||/ /| |\n");
    printf(" |_|  |_|\\____/|_|  \\_\\\\_____|_|\\_\\\\____/ |_/ |_|  |____/ \\____/ |_/ |_|\n");
    printf("========================================================================\n");

    SetConsoleTextAttribute(с, 7); // устанавливает белый цвет текста в консоли

}

void win()
{
    if (enemyCount == 0)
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

    int turn = first(); // 1 - ходит противник, 2 - ходит пользователь

    while (count > 0 && enemyCount > 0)
    {
        clear();
        draw();

        if (turn == 1)
        {
            if (!Enemy())
            {
                turn = 2; // противник промахнулся, ход переходит пользователю
            }
        }
        else
        {
            if (!Player())
            {
                turn = 1; // пользователь промахнулся, ход переходит противнику
            }
        }
    }

    clear();
    draw();
    win();

    return 0;
}
