#include <stdio.h>
//костюка
int S[21], Q[21];
int R[39]; //20+19
int L[41];
int n;
long long ch;
//матрицы
int board[21][21];
long long ch_matrix = 0;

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
        risovkaBoardMatrix();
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
                for (int k = 1; k <= n; k++) {
                    printf("%3d", Q[k]);
                }
                printf("\n");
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
    scanf("%d", &n);
    if (n < 1 || n > 20) {
        printf("N Error");
        return 0;
    }
    solveMatrix(); // cпособ матрицы
    solveKostyuk(); // способ костюка
    return 0;
}
