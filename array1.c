#include <stdio.h>

int main() {
    FILE *fp;
    int n, i, j;

    printf("Enter how many numbers you want to read from file: ");
    scanf("%d", &n);

    int arr[n];
    int count[n];  // to keep track of frequency

    // Open the file in read mode
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read numbers from the file into the array
    for (i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
        count[i] = 1; // initialize count
    }

    fclose(fp); // Close the file

    // Print the content of the array
    printf("The content of the array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Count duplicates
    int duplicateCount = 0;
    for (i = 0; i < n; i++) {
        if (arr[i] == -1) continue;
        for (j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                count[i]++;
                arr[j] = -1; // mark as visited
            }
        }
        if (count[i] > 1)
            duplicateCount++;
    }

    // Find the most repeating element
    int max = 0, maxIndex = 0;
    for (i = 0; i < n; i++) {
        if (arr[i] != -1 && count[i] > max) {
            max = count[i];
            maxIndex = i;
        }
    }

    printf("Total number of duplicate values = %d\n", duplicateCount);
    printf("The most repeating element in the array = %d\n", arr[maxIndex]);

    return 0;
}
