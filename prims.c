#include <stdio.h>
#define INF 9999
#define MAX 20

int main() {
    int n, i, j, start;
    int cost[MAX][MAX], visited[MAX] = {0}, ne = 1, min, u, v, total = 0, T[MAX][MAX] = {0};
    FILE *fp = fopen("inUnAdjMat.dat", "r");

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);
    printf("Enter the Starting Vertex: ");
    scanf("%d", &start);

    // Read cost adjacency matrix from file
    for (i = 1; i <= n; i++)
        for (j = 1; j <= n; j++) {
            fscanf(fp, "%d", &cost[i][j]);
            if (cost[i][j] == 0) cost[i][j] = INF;
        }
    fclose(fp);

    visited[start] = 1;

    while (ne < n) {
        min = INF;
        for (i = 1; i <= n; i++)
            for (j = 1; j <= n; j++)
                if (visited[i] && cost[i][j] < min) {
                    min = cost[i][j];
                    u = i; v = j;
                }
        if (!visited[v]) {
            visited[v] = 1;
            T[u][v] = T[v][u] = cost[u][v];
            total += cost[u][v];
            ne++;
        }
        cost[u][v] = cost[v][u] = INF;
    }

    printf("\nCost adjacency matrix of MST:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++)
            printf("%d ", (T[i][j] == 0 ? 0 : T[i][j]));
        printf("\n");
    }

    printf("Total Weight of the Spanning Tree: %d\n", total);
    return 0;
}
