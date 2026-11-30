#include <stdio.h>
#include <limits.h>

#define MAX 10

int m[MAX][MAX];
int s[MAX][MAX];

void printOptimalParenthesis(int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");
        printOptimalParenthesis(i, s[i][j]);
        printOptimalParenthesis(s[i][j] + 1, j);
        printf(")");
    }
}

int main() {
    int n, p[MAX];
    int row, col;

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    // Read dimensions
    for (int i = 1; i <= n; i++) {
        printf("Enter row and col size of A%d: ", i);
        scanf("%d %d", &row, &col);
        if (i == 1)
            p[0] = row;
        p[i] = col;
    }

    // Initialize tables
    for (int i = 1; i <= n; i++)
        m[i][i] = 0;

    // Matrix Chain Multiplication
    for (int L = 2; L <= n; L++) { // chain length
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nM Table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i > j)
                printf("%5d", 0);
            else
                printf("%5d", m[i][j]);
        }
        printf("\n");
    }

    printf("\nS Table:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i >= j)
                printf("%5d", 0);
            else
                printf("%5d", s[i][j]);
        }
        printf("\n");
    }

    printf("\nOptimal parenthesization: ");
    printOptimalParenthesis(1, n);
    printf("\nThe optimal ordering of the given matrices requires %d scalar multiplications.\n", m[1][n]);

    return 0;
}
