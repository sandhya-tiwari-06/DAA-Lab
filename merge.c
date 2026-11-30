    

    // L#include <stdio.h>
#include <stdlib.h>

// Binary search to find insertion point for key in arr[l..r]
int binarySearch(int arr[], int l, int r, int key) {
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] <= key)
            l = m + 1;
        else
            r = m - 1;
    }
    return l;
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int *left = (int *)malloc(n1 * sizeof(int));
    
    // Copy left half to temp array
    for (int i = 0; i < n1; i++)
        left[i] = arr[l + i];
    
    int leftIndex = 0;
    int rightIndex = m + 1;
    int currentRightEnd = r;oop over left half elements
    for (; leftIndex < n1; leftIndex++) {
        // Find position to insert left[leftIndex] in right half arr[rightIndex..currentRightEnd]
        int pos = binarySearch(arr, rightIndex, currentRightEnd, left[leftIndex]);
        
        // Shift elements in right half to right to make room for insertion
        for (int j = currentRightEnd; j >= pos; j--) {
            arr[j + 1] = arr[j];
        }
        
        // Insert element from left half into correct position
        arr[pos] = left[leftIndex];
        
        // Update right half end due to shifting
        currentRightEnd++;
    }
    
    free(left);
}
