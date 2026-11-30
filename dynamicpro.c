#include <stdio.h>
#define INF 9999
#define MAX 20

int dist[MAX][MAX], next[MAX][MAX];

void printPath(int u, int v) {
    if (next[u][v] == -1) {
        printf("No path");
        return;
    }
    printf("%d", u);
    while (u != v) {
        u = next[u][v];
        printf("-->%d", u);
    }
}

int main() {
    int n, i, j, k;
    FILE *fp;
    fp = fopen("inDiAdjMat2.dat", "r");
    if (fp == NULL) {
        printf("File not found!\n");
        return 0;
    }

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    // Reading adjacency matrix from file
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            fscanf(fp, "%d", &dist[i][j]);
            if (dist[i][j] == 0 && i != j)
                dist[i][j] = INF;
            if (i == j)
                dist[i][j] = 0;
            next[i][j] = (dist[i][j] != INF && i != j) ? j : -1;
        }
    }
    fclose(fp);

    // Floyd–Warshall algorithm
    for (k = 1; k <= n; k++)
        for (i = 1; i <= n; i++)
            for (j = 1; j <= n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }

    // Print shortest-path weight matrix
    printf("\nShortest Path Weight Matrix:\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }

    int u, v;
    printf("\nEnter the source and destination vertex: ");
    scanf("%d %d", &u, &v);

    printf("Shortest Path from vertex %d to vertex %d: ", u, v);
    printPath(u, v);

    if (dist[u][v] != INF)
        printf("\nPath weight: %d\n", dist[u][v]);
    else
        printf("\nNo path exists.\n");

    return 0;
}
