#include <stdio.h>
#include <limits.h>

#define V 5

int main() {
    int cost[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    int selected[V] = {0}, edge = 0, x, y, i, j, min;
    selected[0] = 1;

    printf("Edge : Weight\n");
    while (edge < V - 1) {
        min = INT_MAX;
        for (i = 0; i < V; i++)
            if (selected[i])
                for (j = 0; j < V; j++)
                    if (!selected[j] && cost[i][j] && cost[i][j] < min) {
                        min = cost[i][j];
                        x = i;
                        y = j;
                    }
        printf("%d - %d : %d\n", x, y, cost[x][y]);
        selected[y] = 1;
        edge++;
    }
    return 0;
}
