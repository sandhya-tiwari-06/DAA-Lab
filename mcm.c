#include <stdio.h>
#define INF 999999
#define MAX 20

int m[MAX][MAX], s[MAX][MAX];
int p[MAX];

// Function to print optimal parenthesization
void printOptParens(int i, int j) {
    if (i == j)
        printf("A%d", i);
    else {
        printf("(");
        printOptParens(i, s[i][j]);
        printOptParens(s[i][j] + 1, j);
        printf(")");
    }
}

int main() {
    int n, i, j, k, q;
    printf("Enter number of matrices: ");
    scanf("%d", &n);

    int row[MAX], col[MAX];
    for (i = 1; i <= n; i++) {
        printf("Enter row and col size of A%d: ", i);
        scanf("%d %d", &row[i], &col[i]);
        if (i > 1 && row[i] != col[i - 1]) {
            printf("Incompatible dimensions between A%d and A%d!\n", i - 1, i);
            return 0;
        }
    }

    for (i = 1; i <= n; i++) p[i - 1] = row[i];
    p[n] = col[n];

    for (i = 1; i <= n; i++) m[i][i] = 0;

    for (int L = 2; L <= n; L++) {
        for (i = 1; i <= n - L + 1; i++) {
            j = i + L - 1;
            m[i][j] = INF;
            for (k = i; k < j; k++) {
                q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }

    // Print M-table
    printf("\nM Table:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++)
            printf("%d ", (i > j) ? 0 : m[i][j]);
        printf("\n");
    }

    // Print S-table
    printf("\nS Table:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++)
            printf("%d ", (i >= j) ? 0 : s[i][j]);
        printf("\n");
    }

    printf("\nOptimal parenthesization: ");
    printOptParens(1, n);

    printf("\nThe optimal ordering of the given matrices requires %d scalar multiplications.\n", m[1][n]);

    return 0;
}
