#include <stdio.h>
#define MAX 30

int parent[MAX];

// Find parent
int find(int i) {
    while (parent[i]) i = parent[i];
    return i;
}

// Union of sets
int uni(int i, int j) {
    if (i != j) { parent[j] = i; return 1; }
    return 0;
}

int main() {
    int n, m, i, u, v, w, total = 0, count = 0;
    printf("Enter number of vertices and edges: ");
    scanf("%d %d", &n, &m);

    int edges[m][3];
    for (i = 0; i < m; i++)
        scanf("%d %d %d", &edges[i][0], &edges[i][1], &edges[i][2]);

    // Sort edges by weight (simple bubble sort)
    for (i = 0; i < m - 1; i++)
        for (int j = 0; j < m - i - 1; j++)
            if (edges[j][2] > edges[j + 1][2]) {
                int t0 = edges[j][0], t1 = edges[j][1], t2 = edges[j][2];
                edges[j][0] = edges[j + 1][0];
                edges[j][1] = edges[j + 1][1];
                edges[j][2] = edges[j + 1][2];
                edges[j + 1][0] = t0; edges[j + 1][1] = t1; edges[j + 1][2] = t2;
            }

    printf("Edge\tCost\n");
    for (i = 0; i < m && count < n - 1; i++) {
        u = find(edges[i][0]);
        v = find(edges[i][1]);
        w = edges[i][2];
        if (uni(u, v)) {
            printf("%d--%d\t%d\n", edges[i][0], edges[i][1], w);
            total += w;
            count++;
        }
    }

    printf("Total Weight of the Spanning Tree: %d\n", total);
    return 0;
}
