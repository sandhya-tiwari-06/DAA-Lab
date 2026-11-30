#include <stdio.h>
#define INF 9999
#define MAX 20

int n, cost[MAX][MAX];

// Function to print the path
void printPath(int parent[], int j) {
    if (parent[j] == -1) return;
    printPath(parent, parent[j]);
    printf("->%d", j);
}

// Dijkstra’s Algorithm
void dijkstra(int src) {
    int dist[MAX], visited[MAX] = {0}, parent[MAX];
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int c = 1; c <= n - 1; c++) {
        int u = -1, min = INF;
        for (int i = 1; i <= n; i++)
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }

        visited[u] = 1;

        for (int v = 1; v <= n; v++)
            if (!visited[v] && cost[u][v] && cost[u][v] + dist[u] < dist[v]) {
                dist[v] = dist[u] + cost[u][v];
                parent[v] = u;
            }
    }

    printf("Source\tDestination\tCost\tPath\n");
    for (int i = 1; i <= n; i++) {
        printf("%d\t%d\t\t", src, i);
        if (dist[i] == INF) printf("INF\tNo Path\n");
        else {
            printf("%d\t", dist[i]);
            if (i == src) printf("-\n");
            else {
                printf("%d", src);
                printPath(parent, i);
                printf("\n");
            }
        }
    }
}

int main() {
    FILE *fp = fopen("inDiAdjMat1.dat", "r");
    int src;

    printf("Enter the Number of Vertices: ");
    scanf("%d", &n);
    printf("Enter the Source Vertex: ");
    scanf("%d", &src);

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            fscanf(fp, "%d", &cost[i][j]);
            if (cost[i][j] == 0 && i != j) cost[i][j] = INF;
        }
    fclose(fp);

    dijkstra(src);
    return 0;
}
