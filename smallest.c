#include <stdio.h>
#include <limits.h>

int main() {
    int n, i;
    FILE *fp;
    
    // Open the file for reading
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the size of the array
    fscanf(fp, "%d", &n);

    if (n < 2) {
        printf("Array must have at least two elements.\n");
        return 1;
    }

    int arr[n];

    // Read elements into the array
    for (i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
    }

    fclose(fp);

    int smallest = INT_MAX, second_smallest = INT_MAX;
    int largest = INT_MIN, second_largest = INT_MIN;

    for (i = 0; i < n; i++) {
        // For smallest
        if (arr[i] < smallest) {
            second_smallest = smallest;
            smallest = arr[i];
        } else if (arr[i] < second_smallest && arr[i] != smallest) {
            second_smallest = arr[i];
        }

        // For largest
        if (arr[i] > largest) {
            second_largest = largest;
            largest = arr[i];
        } else if (arr[i] > second_largest && arr[i] != largest) {
            second_largest = arr[i];
        }
    }

    if (second_smallest == INT_MAX)
        printf("No second smallest element.\n");
    else
        printf("Second smallest element: %d\n", second_smallest);

    if (second_largest == INT_MIN)
        printf("No second largest element.\n");
    else
        printf("Second largest element: %d\n", second_largest);

    return 0;
}
