#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Linear search function
int linear_search(int arr[], int size, int key) {
    int comparisons = 0;
    for (int i = 0; i < size; i++) {
        comparisons++;
        if (arr[i] == key) {
            printf("Key found at index: %d\n", i);
            printf("Number of comparisons (frequency count): %d\n", comparisons);
            return i;
        }
    }
    printf("Key not found.\n");
    printf("Number of comparisons (frequency count): %d\n", comparisons);
    return -1;
}

int main() {
    int size, key;

    printf("Enter number of elements to generate (e.g., 20): ");
    scanf("%d", &size);

    int* arr = (int*)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    srand(time(NULL));  // Seed for random number generation

    printf("Generated array:\n");
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;  // Generate numbers between 0 and 99
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Enter the key to search: ");
    scanf("%d", &key);

    linear_search(arr, size, key);

    free(arr);  // Free allocated memory
    return 0;
}
