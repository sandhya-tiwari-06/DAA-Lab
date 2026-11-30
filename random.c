#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define SEARCH_COUNT 5
#define LOWER_BOUND 1
#define UPPER_BOUND 10

// Generate random list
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

// Linear search implementation: returns count of found positions and stores positions in found_positions
int linear_search(int arr[], int size, int target, int found_positions[]) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            found_positions[count++] = i;
        }
    }
    return count;
}

// Frequency count
void frequency_count(int arr[], int size) {
    int freq[UPPER_BOUND + 1] = {0}; // Assuming numbers are within LOWER_BOUND to UPPER_BOUND
    
    for (int i = 0; i < size; i++) {
        freq[arr[i]]++;
    }
    
    printf("Frequency count of each number:\n");
    for (int i = LOWER_BOUND; i <= UPPER_BOUND; i++) {
        if (freq[i] > 0) {
            printf("Number %d: %d times\n", i, freq[i]);
        }
    }
}

int main() {
    srand(time(NULL));  // Seed random number generator
    
    int random_list[SIZE];
    generate_random_list(random_list, SIZE, LOWER_BOUND, UPPER_BOUND);
    
    printf("Original List: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", random_list[i]);
    }
    printf("\n");
    
    insertion_sort(random_list, SIZE);
    
    printf("Sorted List: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", random_list[i]);
    }
    printf("\n");
    
    int search_targets[SEARCH_COUNT];
    generate_random_list(search_targets, SEARCH_COUNT, LOWER_BOUND, UPPER_BOUND);
    
    printf("Search Targets: ");
    for (int i = 0; i < SEARCH_COUNT; i++) {
        printf("%d ", search_targets[i]);
    }
    printf("\n");
    
    for (int i = 0; i < SEARCH_COUNT; i++) {
        int found_positions[SIZE];  // To hold indices where target is found
        int count = linear_search(random_list, SIZE, search_targets[i], found_positions);
        
        if (count > 0) {
            printf("Number %d found at positions: ", search_targets[i]);
            for (int j = 0; j < count; j++) {
                printf("%d ", found_positions[j]);
            }
            printf("\n");
        } else {
            printf("Number %d not found in the list.\n", search_targets[i]);
        }
    }
    
    frequency_count(random_list, SIZE);
    
    return 0;
}
