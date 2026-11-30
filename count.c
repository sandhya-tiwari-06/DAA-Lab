#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to perform insertion sort and count comparisons
int insertion_sort(int arr[], int size) {
    int count = 0;  // To count comparisons
    for (int i = 1; i < size; i++) {
        count++;  // Comparison for loop entry
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            count++;  // Comparison inside while
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;  // Breaks out if no more shifts are needed
            }
        }
        arr[j + 1] = key;
    }
    return count;
}

int main() {
    int size;
    printf("Enter number of elements to generate: ");
    scanf("%d", &size);

    int* arr = (int*)malloc(size * sizeof(int));  // Dynamically allocate array

    srand(time(NULL));  // Seed random number generator

    printf("Generated Array:\n");
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;  // Generate numbers between 0 and 99
        printf("%d ", arr[i]);
    }

    int comparisons = insertion_sort(arr, size);

    printf("\nSorted Array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nNumber of Comparisons (Frequency Count): %d\n", comparisons);

    free(arr);  // Free dynamically allocated memory

    return 0;
}
