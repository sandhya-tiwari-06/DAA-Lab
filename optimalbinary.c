#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    printf("Enter number of keys: ");
    scanf("%d", &n);

    int key[n+1];
    float p[n+1];

    printf("Enter keys in sorted order:\n");
    for (int i = 1; i <= n; i++)
        scanf("%d", &key[i]);

    printf("Enter probabilities for each key:\n");
    for (int i = 1; i <= n; i++)
        scanf("%f", &p[i]);

    float cost[n+2][n+2] = {0};   // cost[i][j] = min cost of keys i to j
    float sum[n+2][n+2] = {0};    // sum[i][j] = sum of probabilities from i to j

    for (int i = 1; i <= n; i++) {
        cost[i][i] = p[i];
        sum[i][i] = p[i];
    }

    for (int L = 2; L <= n; L++) {          // L = chain length
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            cost[i][j] = INT_MAX;
            sum[i][j] = sum[i][j-1] + p[j];
            for (int r = i; r <= j; r++) {
                float c = ((r > i) ? cost[i][r-1] : 0) +
                          ((r < j) ? cost[r+1][j] : 0) +
                          sum[i][j];
                if (c < cost[i][j])
                    cost[i][j] = c;
            }
        }
    }

    printf("\nOptimal cost of BST = %.2f\n", cost[1][n]);
    return 0;
}
