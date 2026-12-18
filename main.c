#include <stdio.h>

int S[21], Q[21];
int R[39]; // 19
int L[41];
int n, ch;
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

int main()
{
    printf("Enter N:\n");   // n <= 20
    scanf("%d", &n);
    int i;
    for (i = 1; i <= n; i++) {
        S[i] = 0;
    }
    for (i = 1 - n; i <= n - 1; i++) {
        R[i + 19] = 0; // сдвиг +19!
    }
    for (i = 2; i <= 2 * n; i++) {
        L[i] = 0;
    }
    ch = 0;
    Queen(1);
    printf("variants = %d", ch);
    return 0;
}
