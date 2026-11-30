#include <stdio.h>

typedef struct {
    int weight, profit;
    float ratio;
} Item;

int main() {
    int n, i, j, W;
    printf("Enter number of items: ");
    scanf("%d", &n);
    Item a[n];
    printf("Enter profit and weight of each item:\n");
    for (i = 0; i < n; i++) {
        scanf("%d %d", &a[i].profit, &a[i].weight);
        a[i].ratio = (float)a[i].profit / a[i].weight;
    }
    printf("Enter capacity of knapsack: ");
    scanf("%d", &W);

    // sort by ratio (descending)
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[i].ratio < a[j].ratio) {
                Item t = a[i]; a[i] = a[j]; a[j] = t;
            }

    float totalProfit = 0.0;
    for (i = 0; i < n && W > 0; i++) {
        if (a[i].weight <= W) {
            totalProfit += a[i].profit;
            W -= a[i].weight;
        } else {
            totalProfit += a[i].ratio * W;
            W = 0;
        }
    }

    printf("Maximum profit: %.2f\n", totalProfit);
    return 0;
}
