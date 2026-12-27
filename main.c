#include <stdio.h>
//костюка
int S[21], Q[21]; // S - занята ли строка i; Q - строка ферзя в столбце j
int R[39]; //20+19 // занята ли диагональ j−i = const
int L[41]; // занята ли диагональ j+i = const
int n; // размер доски
long long ch; // счётчик решений Костюка
//матрицы
int board[21][21]; //стоит ли ферзь в клетке (i,j)
long long ch_matrix = 0; // счётчик решений матричного метода
//flag
int showRisovka;
/*--------------------------*/
/*      СПОСОБ матрицами         */
/*--------------------------*/
void risovkaBoardMatrix() {   // ПОКАЗ ВИЗУАЛЬНО ГДЕ СТОЯТ ФЕРЗИ
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (board[i][j] == 1) {
                printf("Q ");
            }
            else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}
int isSafe(int stroka, int stolb) {   // ПРОВЕРКА КЛЕТКИ
    for (int i = 1; i < stroka; i++) {   // вверх по столбцу
        if (board[i][stolb] == 1) {
            return 0;
        }
    }
    for (int i=stroka-1, j=stolb-1; i >= 1 && j >= 1; i--, j--) { // диагональ вверх-влево
        if (board[i][j] == 1) {
            return 0;
        }
    }
    for (int i=stroka-1, j=stolb+1; i >= 1 && j <= n; i--, j++) { // диагональ вверх-вправо
        if (board[i][j] == 1) {
            return 0;
        }
    }
    return 1; // если клетка безопасная
}
void QueenMatrix(int stroka) {
    if (stroka > n) {
        ch_matrix = ch_matrix + 1;
        if (showRisovka  == 1) {
        risovkaBoardMatrix();
        }
        return;
    }
    for (int stolb = 1; stolb <= n; stolb++) {
        if (isSafe(stroka, stolb)) {
        board[stroka][stolb] = 1;
        QueenMatrix(stroka + 1);
        board[stroka][stolb] = 0;
        }
    }
 }

void solveMatrix() {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            board[i][j] = 0;
        }
    }
    ch_matrix = 0;
    QueenMatrix(1);
    printf("variants = %lld\n", ch_matrix);
}


/*--------------------------*/
/* СПОСОБ по лекции КОСТЮКА */
/*--------------------------*/
void Queen(int j) {
    int i;
    for (i = 1; i <= n; i++) {
        if ((S[i]==0) && (R[j-i + 19]==0) && (L[j+i]==0)) {
            S[i] = 1;
            R[j-i + 19] = 1;
            L[j+i] = 1;
            Q[j] = i;
            if (j == n) {
                ch = ch + 1;
                if (showRisovka == 1) {
                for (int k = 1; k <= n; k++) {
                    printf("%3d", Q[k]);
                }
                printf("\n");
                }
                }
                else{
                    Queen(j+1);
                }
                S[i] = 0;
                R[j-i + 19] = 0;
                L[j+i] = 0;
            }
        }
    }

void solveKostyuk() {
    int i;
    for (i = 1; i <= n; i++) {
        S[i] = 0;
    }
    for (i = 1 - n; i <= n - 1; i++) {
        R[i + 19] = 0; // сдвиг +19
    }
    for (i = 2; i <= 2 * n; i++) {
        L[i] = 0;
    }
    ch = 0;
    Queen(1);
    printf("variants = %lld\n", ch);
}
int main()
{
    printf("Enter N:\n");   // n <= 20
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        printf("N Error\n");
        return 0;
    }
    printf("Show solutions? 1 or 0\n");
    if (scanf("%d", &showRisovka) != 1 || (showRisovka != 0 && showRisovka != 1)) {
        printf("Error 0/1 solutions\n");
        return 0;
    }
    solveMatrix(); // cпособ матрицы
    solveKostyuk(); // способ костюка
    return 0;
}


/*
1)  1  -> matrix: 1   | kostyak: 1   -> OK
2)  2  -> matrix: 0   | kostyak: 0   -> OK
3)  3  -> matrix: 0   | kostyak: 0   -> OK
4)  4  -> matrix: 2   | kostyak: 2   -> OK
5)  5  -> matrix: 10  | kostyak: 10  -> OK
6)  6  -> matrix: 4   | kostyak: 4   -> OK
7)  7  -> matrix: 40  | kostyak: 40  -> OK
8)  8  -> matrix: 92  | kostyak: 92  -> OK
9)  9  -> matrix: 352 | kostyak: 352 -> OK
10) 10 -> matrix: 724 | kostyak: 724 -> OK
11) 11 -> matrix: 2680 | kostyak: 2680 -> OK
12) 12 -> matrix: 14200 | kostyak: 14200 -> OK
13) 0    -> N Error -> OK
14) -1   -> N Error -> OK
15) 21   -> N Error -> OK
16) 100  -> N Error -> OK
17) abc  -> N Error -> OK
18) showrisovka = 2 -> Error 0/1 solutions -> ok
18) showrisovka = -1 -> Error 0/1 solutions -> ok
*/
