#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <time.h>
const int SIZE1 = 12;
char t[SIZE1][SIZE1];  
char m[SIZE1][SIZE1];  
int myShips = 0;    
int myHits = 0;       
int enemyHits = 0;    
int gameExit = 0;    
const int vsegoFlota = 20;

const char stolby[10] = { 'А', 'Б', 'В', 'Г', 'Д', 'Е', 'Ж', 'З', 'И', 'К' };

const int limitFlota[5] = { 0, 4, 3, 2, 1 };

void set_color(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void simvoly(void)
{
    int a, b;
    for (a = 0; a < SIZE1; a++)
        for (b = 0; b < SIZE1; b++)
        {
            if (b == 0 || b == SIZE1 - 1) { t[a][b] = '|'; m[a][b] = '|'; }
            else if (a == 0 || a == SIZE1 - 1) { t[a][b] = '-'; m[a][b] = '-'; }
            else { t[a][b] = '.'; m[a][b] = '.'; }
        }
}

void shapka(void)
{
    int b;
    printf("     ");
    for (b = 1; b <= SIZE1 - 2; b++) printf("%c ", stolby[b - 1]);
    printf("            ");
    for (b = 1; b <= SIZE1 - 2; b++) printf("%c ", stolby[b - 1]);
    printf("\n");
}

void vyvodLegendi(void)
{
    set_color(15);
    printf("\n--- УСЛОВНЫЕ ОБОЗНАЧЕНИЯ ---\n");
    set_color(10);
    printf("Левое поле:  O — мой корабль, # — промах противника, %% — мой корабль поражён\n");
    printf("Правое поле: X — моё попадание, # — мой промах, . — ещё не стрелял\n");
    set_color(11);
    printf("Столбцы — А..К (без Й), строки — 1..10. S — пропуск хода, E — выход из игры.\n");
    set_color(15);
}

void vyvod(void)
{
    int i, b;
    system("cls");
    printf("\n   ВАШЕ ПОЛЕ                     ПОЛЕ ПРОТИВНИКА (мои выстрелы)\n");
    shapka();
    for (i = 0; i < SIZE1; i++)
    {
        if (i >= 1 && i <= SIZE1 - 2) printf("%2d ", i); else printf("   ");
        for (b = 0; b < SIZE1; b++) printf("%c ", t[i][b]);
        printf("    ");
        if (i >= 1 && i <= SIZE1 - 2) printf("%2d ", i); else printf("   ");
        for (b = 0; b < SIZE1; b++) printf("%c ", m[i][b]);
        printf("\n");
    }
    vyvodLegendi();
}

int perevodStolbca(char c)
{
    int i;
    unsigned char u = (unsigned char)c;
   
    if (u >= 0xE0 && u <= 0xFF) u -= 32;         
    else if (u >= 0xA0 && u <= 0xAF) u += 0x20;  
    else if (u >= 0x80 && u <= 0x9F) u += 0x40;  

    for (i = 0; i < 10; i++)
        if (u == (unsigned char)stolby[i]) return i + 1;
    return -1;
}
int mozhnoLi(char pole[SIZE1][SIZE1], int a, int b, int razmer, char orient)
{
    int k, ra, rb, da, db;

    for (k = 0; k < razmer; k++)
    {
        ra = (orient == 'H') ? a : a + k;
        rb = (orient == 'H') ? b + k : b;

        if (ra < 1 || ra > SIZE1 - 2 || rb < 1 || rb > SIZE1 - 2) return 0;
       
        for (da = -1; da <= 1; da++)
            for (db = -1; db <= 1; db++)
                if (pole[ra + da][rb + db] == 'O') return 0;
    }
    return 1;
}

int udalitKorabl(char pole[SIZE1][SIZE1], int a, int b, int* vsego)
{
    int stA[4], stB[4];
    int top = 0, razmer = 0;
    int da, db, ra, rb;

    if (pole[a][b] != 'O') return 0;

    stA[top] = a; stB[top] = b; top++;

    while (top > 0)
    {
        top--;
        ra = stA[top]; rb = stB[top];
        if (pole[ra][rb] != 'O') continue;

        pole[ra][rb] = '.';
        (*vsego)--;
        razmer++;
        
        for (da = -1; da <= 1; da++)
            for (db = -1; db <= 1; db++)
            {
                if (da != 0 && db != 0) continue;        
                if (pole[ra + da][rb + db] == 'O' && top < 4)
                {
                    stA[top] = ra + da; stB[top] = rb + db; top++;
                }
            }
    }
    return razmer;
}

int sprositVykhod(void)
{
    char otvet;
    printf("Точно выйти из игры? (Y - да / N - нет): ");
    scanf_s(" %c", &otvet, 1);
    while (getchar() != '\n');   
    if (otvet == 'Y' || otvet == 'y') { gameExit = 1; return 1; }
    return 0;
}

void avtoRazmestit(char pole[SIZE1][SIZE1], int* vsego, int kolVo[5])
{
    int razmer, k, i, popytka;
    int a, b, orient, postavleno, vseOk;

    while (1)
    {
    
        for (a = 1; a <= SIZE1 - 2; a++)
            for (b = 1; b <= SIZE1 - 2; b++)
                pole[a][b] = '.';
        *vsego = 0;
        for (i = 1; i <= 4; i++) kolVo[i] = 0;

        vseOk = 1;
     
        for (razmer = 4; razmer >= 1 && vseOk; razmer--)
        {
            for (k = 0; k < limitFlota[razmer] && vseOk; k++)
            {
                postavleno = 0;
                for (popytka = 0; popytka < 1000 && !postavleno; popytka++)
                {
                    orient = (rand() % 2 == 0) ? 'H' : 'V';
                    if (orient == 'H')
                    {
                        a = rand() % (SIZE1 - 2) + 1;
                        b = rand() % (SIZE1 - 1 - razmer) + 1;
                    }
                    else
                    {
                        a = rand() % (SIZE1 - 1 - razmer) + 1;
                        b = rand() % (SIZE1 - 2) + 1;
                    }

                    if (mozhnoLi(pole, a, b, razmer, orient))
                    {
                        for (i = 0; i < razmer; i++)
                        {
                            if (orient == 'H') pole[a][b + i] = 'O';
                            else               pole[a + i][b] = 'O';
                        }
                        *vsego += razmer;
                        kolVo[razmer]++;
                        postavleno = 1;
                    }
                }
                if (!postavleno) vseOk = 0;   
            }
        }

        if (vseOk) return;   
    }
}

void razmestit(char pole[SIZE1][SIZE1], const char* chyaRasstanovka, int* vsego)
{
    int a, b, razmer, k;
    int kolVo[5] = { 0, 0, 0, 0, 0 };   
    int i, udal, kolVseh = 0;
    char bChar, orient;
    char stroka[100];
    
    int hA[10], hB[10], hR[10];
    char hO[10];

    set_color(11);
    printf("\n%s: введите строку (1-10), столбец (А-К), размер (1-4) и ориентацию.\n", chyaRasstanovka);
    printf("Пример: 5 Б 3 H  (корабль из 3 клеток горизонтально от Б5)\n");
    printf("H - горизонтально, V - вертикально (латинские буквы).\n");
    printf("-            — отменить последний поставленный корабль\n");
    printf("Удалить корабль по клетке: строка столбец 0, напр. 3 Б 0\n");
    printf("E            — выйти из игры\n");
    printf("A            — расставить все корабли автоматически (по англ.)\n");
    printf("Закончить расстановку: 0 0 0 X\n");
    printf("Флот: 4-палубных - 1, 3-палубных - 2, 2-палубных - 3, 1-палубных - 4\n");
    printf("----------------------------\n\n");
    set_color(15);
    while (1)
    {
        printf("Ввод: ");
        if (fgets(stroka, sizeof(stroka), stdin) == NULL) continue;
        
        i = 0;
        while (stroka[i] == ' ' || stroka[i] == '\t') i++;
        
        if (stroka[i] == 'E' || stroka[i] == 'e')
        {
            if (sprositVykhod()) return;
            vyvod();
            continue;
        }
        
        if (stroka[i] == '-' && (stroka[i + 1] == '\n' || stroka[i + 1] == '\0'))
        {
            if (kolVseh == 0)
            {
                printf("Отменять нечего — корабли ещё не ставились.\n");
                continue;
            }
            kolVseh--;
            razmer = hR[kolVseh];
            for (k = 0; k < razmer; k++)
            {
                if (hO[kolVseh] == 'H') pole[hA[kolVseh]][hB[kolVseh] + k] = '.';
                else                    pole[hA[kolVseh] + k][hB[kolVseh]] = '.';
            }
            *vsego -= razmer;
            kolVo[razmer]--;
            printf("Удалён последний поставленный корабль (%d клеток).\n", razmer);
            vyvod();
            continue;
        }
        
        if (stroka[i] == 'A' || stroka[i] == 'a' ||
            stroka[i] == 0x94 || stroka[i] == 0xB4)      
        {
            avtoRazmestit(pole, vsego, kolVo);
            kolVseh = 0;  
            vyvod();
            printf("Корабли расставлены автоматически.\n");
            printf("Расставлено: 4-палубных %d/1, 3-палубных %d/2, 2-палубных %d/3, 1-палубных %d/4\n",
                kolVo[4], kolVo[3], kolVo[2], kolVo[1]);
            break;
        }
      
        i = sscanf_s(stroka, "%d %c %d %c", &a, &bChar, 1, &razmer, &orient, 1);

        if (i != 4 && i != 3)
        {
            printf("Ошибка: неверный ввод\n");
            continue;
        }
       
        if (a == 0 && bChar == '0' && razmer == 0)
        {
            if (*vsego == 0) { printf("Нужен хотя бы один корабль!\n"); continue; }
            printf("Расставлено: 4-палубных %d/1, 3-палубных %d/2, 2-палубных %d/3, 1-палубных %d/4\n",
                kolVo[4], kolVo[3], kolVo[2], kolVo[1]);
            break;
        }

        b = perevodStolbca(bChar);
        if (b == -1) { printf("Ошибка: столбец должен быть от А до К.\n"); continue; }

        if (a < 1 || a > SIZE1 - 2 || b < 1 || b > SIZE1 - 2)
        {
            printf("Ошибка: строка 1-10, столбец А-К.\n");
            continue;
        }
       
        if (razmer == 0)
        {
            udal = udalitKorabl(pole, a, b, vsego);
            if (udal == 0) printf("Ошибка: в этой клетке нет корабля.\n");
            else { kolVo[udal]--; printf("Корабль из %d клеток убран.\n", udal); vyvod(); }
            continue;
        }

        if (razmer < 1 || razmer > 4) { printf("Ошибка: размер от 1 до 4.\n"); continue; }
       
        if (orient >= 'a' && orient <= 'z') orient = (char)(orient - 32);
        if (orient != 'H' && orient != 'V')
        {
            printf("Ошибка: ориентация H (горизонтально) или V (вертикально).\n");
            continue;
        }

        if (kolVo[razmer] >= limitFlota[razmer])
        {
            printf("Ошибка: кораблей из %d клеток уже максимум (%d).\n", razmer, limitFlota[razmer]);
            continue;
        }

        if (!mozhnoLi(pole, a, b, razmer, orient))
        {
            printf("Ошибка: корабль не помещается или касается другого (даже по диагонали).\n");
            continue;
        }

        for (i = 0; i < razmer; i++)
        {
            if (orient == 'H') pole[a][b + i] = 'O';
            else               pole[a + i][b] = 'O';
        }
        (*vsego) += razmer;
        kolVo[razmer]++;
       
        hA[kolVseh] = a;
        hB[kolVseh] = b;
        hR[kolVseh] = razmer;
        hO[kolVseh] = orient;
        kolVseh++;

        vyvod();
    }
}

int vashVystrel(void)
{
    int a, b, j;
    char bChar, otvet;
    char stroka[100];

    while (1)
    {
        printf("Ваш выстрел (строка и столбец, напр. 3 Б). ");
        printf("S — пропуск хода, E — выйти из игры: ");

        if (fgets(stroka, sizeof(stroka), stdin) == NULL) continue;

        j = 0;
        while (stroka[j] == ' ' || stroka[j] == '\t') j++;
        
        if (stroka[j] == 'E' || stroka[j] == 'e')
        {
            if (sprositVykhod()) return -1;
            continue;
        }
       
        if (stroka[j] == 'S' || stroka[j] == 's')
        {
            printf("Вы пропустили свой выстрел.\n");
            return 0;
        }

        if (sscanf_s(stroka, "%d %c", &a, &bChar, 1) != 2)
        {
            printf("Ошибка: неверный ввод\n");
            continue;
        }

        b = perevodStolbca(bChar);
        if (b == -1) { printf("Ошибка: столбец должен быть от А до К.\n"); continue; }

        if (a >= 1 && a <= SIZE1 - 2 && b >= 1 && b <= SIZE1 - 2)
        {
            if (m[a][b] != '.') { printf("Здесь уже стреляли! Введите другую клетку.\n"); continue; }

            printf("Что в клетке %d %c? (X — попадание, П — промах): ", a, stolby[b - 1]);
            scanf_s(" %c", &otvet, 1);
            while (getchar() != '\n');   

            if (otvet == 'X' || otvet == 'x' || otvet == 'Х' || otvet == 'х')   
            {
                m[a][b] = 'X';      
                myHits++;
                printf("Отмечено попадание! Осталось у противника: %d клеток.\n",
                    vsegoFlota - myHits);
            }
            else if (otvet == 'П' || otvet == 'п' || otvet == 'M' || otvet == 'm') 
            {
                m[a][b] = '#';      
                printf("Отмечен промах.\n");
            }
            else
            {
                printf("Не понял ответ. Введите выстрел заново.\n");
                continue;
            }
            return 1;
        }
        printf("Ошибка: строка 1-10, столбец А-К.\n");
    }
}

int hodProtivnika(void)
{
    int a, b, j;
    char bChar, otvet;
    char stroka[100];

    while (1)
    {
        printf("Ход противника: куда он выстрелил (напр. 3 Б)? ");
        printf("S — противник пропустил ход, E — выйти из игры: ");

        if (fgets(stroka, sizeof(stroka), stdin) == NULL) continue;

        j = 0;
        while (stroka[j] == ' ' || stroka[j] == '\t') j++;

        if (stroka[j] == 'E' || stroka[j] == 'e')
        {
            if (sprositVykhod()) return -1;
            continue;
        }
   
        if (stroka[j] == 'S' || stroka[j] == 's')
        {
            printf("Противник пропустил ход.\n");
            return 0;
        }

        if (sscanf_s(stroka, "%d %c", &a, &bChar, 1) != 2)
        {
            printf("Ошибка: неверный ввод\n");
            continue;
        }

        b = perevodStolbca(bChar);
        if (b == -1) { printf("Ошибка: столбец должен быть от А до К.\n"); continue; }

        if (a < 1 || a > SIZE1 - 2 || b < 1 || b > SIZE1 - 2)
        {
            printf("Ошибка: строка 1-10, столбец А-К.\n");
            continue;
        }
        if (t[a][b] == '#' || t[a][b] == '%')
        {
            printf("Сюда уже стреляли! Введите другую клетку.\n");
            continue;
        }
        printf("Что в клетке %d %c? (X — попали в мой корабль, П — промах): ",
            a, stolby[b - 1]);
        scanf_s(" %c", &otvet, 1);
        while (getchar() != '\n');

        if (otvet == 'X' || otvet == 'x' || otvet == 'Х' || otvet == 'х')
        {
            if (t[a][b] != 'O')
            {
                printf("На вашем поле в этой клетке нет корабля — отмечаю как промах.\n");
                t[a][b] = '#';
                printf("Противник: %d %c — мимо.\n", a, stolby[b - 1]);
            }
            else
            {
                t[a][b] = '%';
                enemyHits++;
                printf("Противник: %d %c — ПОПАДАНИЕ в ваш корабль!\n", a, stolby[b - 1]);
            }
        }
        else if (otvet == 'П' || otvet == 'п' || otvet == 'M' || otvet == 'm' ||
            otvet == 'М' || otvet == 'м')
        {
            if (t[a][b] == 'O')
            {
                printf("На вашем поле в этой клетке стоит корабль — отмечаю как попадание.\n");
                t[a][b] = '%';
                enemyHits++;
                printf("Противник: %d %c — ПОПАДАНИЕ в ваш корабль!\n", a, stolby[b - 1]);
            }
            else
            {
                t[a][b] = '#';
                printf("Противник: %d %c — мимо.\n", a, stolby[b - 1]);
            }
        }
        else
        {
            printf("Не понял ответ. Введите выстрел противника заново.\n");
            continue;
        }
        return 1;
    }
}

int main(void)
{
    char otvet;
    system("chcp 1251 > nul");      
    setlocale(LC_ALL, "Russian");  
    srand((unsigned)time(NULL));    
    set_color(15);
    simvoly();
    vyvod();
    set_color(11);
       printf("Как играть:\n");
    printf("1. Слева — ваше поле. Расставьте свои корабли (автоматически или вручную).\n");
    printf("2. Корабли противника программе не видны: расставляет ваш напарник на бумаге.\n");
    printf("3. Стреляя, вы сами говорите программе: попадание (X) или промах (П) —\n");
    printf("   результат вам сообщает напарник по его бумажному полю.\n");
    printf("4. Ходы противника вводите вы: куда выстрелил напарник и попал ли он\n");
    printf("   (X — попали в ваш корабль, П — промах). Счёт считает программа.\n"); printf("\nКак расставить ваши корабли?\n");
    printf("A — автоматически, R — вручную (введите букву на английской раскладке): ");
    set_color(15);
    set_color(11);
    scanf_s(" %c", &otvet, 1);
    while (getchar() != '\n');   

    if (otvet == 'A' || otvet == 'a' || otvet == 0x94 || otvet == 0xB4)
    {
        int kolVoMy[5] = { 0, 0, 0, 0, 0 };
        avtoRazmestit(t, &myShips, kolVoMy);
        printf("Ваши корабли расставлены автоматически.\n");
        printf("Расставлено: 4-палубных %d/1, 3-палубных %d/2, 2-палубных %d/3, 1-палубных %d/4\n",
            kolVoMy[4], kolVoMy[3], kolVoMy[2], kolVoMy[1]);
        vyvod();
    }
    else
    {
        razmestit(t, "Ваши корабли", &myShips);
        if (gameExit) { printf("\nИгра прервана по вашему требованию.\n"); return 0; }
    }

    printf("\nБой! Ваш напарник расставил свои корабли на бумаге? Начинаем.\n");
    printf("После каждого выстрела сообщайте программе: X — попал, П — промазал.\n");
    vyvod();

    while (myHits < vsegoFlota && enemyHits < myShips)
    {
        int res = vashVystrel();

        if (res == -1) break;  

        if (res == 0)
            printf("Противник стреляет, пока вы пропускаете ход!\n");

        res = hodProtivnika();
        if (res == -1) break;   

        vyvod();
        printf("Счёт: вы попали %d из %d, противник %d из %d\n",
            myHits, vsegoFlota, enemyHits, myShips);
    }
    if (gameExit)
        printf("\nИгра прервана по вашему требованию.\n");
    else if (myHits >= vsegoFlota)
        printf("\nПобеда! Вы отметили попадания по всем кораблям противника!\n");
    else
        printf("\nПоражение. Противник потопил все ваши корабли.\n");

    return 0;
}
