#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define LOWER_BOUND 1
#define UPPER_BOUND 10

// Generate random numbers
void generate_random_list(int arr[], int size, int lower, int upper) {
    for (int i = 0; i < size; i++) {
        arr[i] = (rand() % (upper - lower + 1)) + lower;
    }
}

// Insertion sort implementation
void insertion_sort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

// Print frequency count of sorted array
void frequency_count(int arr[], int size) {
    int count = 1;
    printf("Frequency count:\n");
    for (int i = 1; i <= size; i++) {
        if (i < size && arr[i] == arr[i-1]) {
            count++;
        } else {
            printf("Number %d: %d times\n", arr[i-1], count);
            count = 1;
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for random numbers

    int arr[SIZE];

    generate_random_list(arr, SIZE, LOWER_BOUND, UPPER_BOUND);

    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    insertion_sort(arr, SIZE);

    printf("Sorted array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    frequency_count(arr, SIZE);

    return 0;
}
