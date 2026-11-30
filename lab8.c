#include <stdio.h>
#define INF 9999
#define MAX 10

int n;
int dist[MAX][MAX];
int next[MAX][MAX];

void floydWarshall() {
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }
}

void printPath(int u, int v) {
    if (next[u][v] == -1) {
        printf("No path\n");
        return;
    }
    printf("Shortest Path from vertex %d to vertex %d: %d", u + 1, v + 1, u + 1);
    while (u != v) {
        u = next[u][v];
        printf("-->%d", u + 1);
    }
    printf("\nPath weight: %d\n", dist[next[u][v]][v]);
}

int main() {
    FILE *fp;
    fp = fopen("inDiAdjMat2.dat", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    fscanf(fp, "%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(fp, "%d", &dist[i][j]);
            if (dist[i][j] == 0 && i != j)
                dist[i][j] = INF;
            if (dist[i][j] != INF)
                next[i][j] = j;
            else
                next[i][j] = -1;
        }
    }
    fclose(fp);

    floydWarshall();

    printf("All Pair Shortest Path Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (dist[i][j] == INF)
                printf("%4s", "INF");
            else
                printf("%4d", dist[i][j]);
        }
        printf("\n");
    }

    int src, dest;
    printf("\nEnter the source and destination vertex: ");
    scanf("%d %d", &src, &dest);
    printPath(src - 1, dest - 1);

    return 0;
}
