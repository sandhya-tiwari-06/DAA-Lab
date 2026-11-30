#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define LOWER_BOUND 1
#define UPPER_BOUND 10

// Generate random numbers in arr[]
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

// Frequency count of numbers in sorted arr[]
void frequency_count(int arr[], int size) {
    printf("Frequency count of each number:\n");
    int count = 1;
    for (int i = 1; i <= size; i++) {
        // Check if next element is same as current
        if (i < size && arr[i] == arr[i - 1]) {
            count++;
        } else {
            printf("Number %d: %d times\n", arr[i - 1], count);
            count = 1;  // reset count for new number
        }
    }
}

int main() {
    srand(time(NULL));  // Initialize random seed

    int arr[SIZE];

    generate_random_list(arr, SIZE, LOWER_BOUND, UPPER_BOUND);

    printf("Original Array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    insertion_sort(arr, SIZE);

    printf("Sorted Array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    frequency_count(arr, SIZE);

    return 0;
}
