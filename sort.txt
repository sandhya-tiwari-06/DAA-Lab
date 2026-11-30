#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000

int comparisons = 0;

// Merge Function
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0; 
    j = 0;
    k = l;

    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

// Merge Sort Function
void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Function to read data from file
int readFile(char *filename, int arr[]) {
    FILE *fp = fopen(filename, "r");
    int n = 0;
    if (fp == NULL) {
        printf("Unable to open file %s\n", filename);
        return -1;
    }
    while (fscanf(fp, "%d", &arr[n]) == 1) {
        n++;
    }
    fclose(fp);
    return n;
}

// Function to write data to file
void writeFile(char *filename, int arr[], int n) {
    FILE *fp = fopen(filename, "w");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d ", arr[i]);
    }
    fclose(fp);
}

// Function to print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Main Function
int main() {
    int option;
    int arr[MAX];
    int n;
    clock_t start, end;
    long nanoseconds;

    while (1) {
        printf("\nMAIN MENU (MERGE SORT)\n");
        printf("1. Ascending Data\n");
        printf("2. Descending Data\n");
        printf("3. Random Data\n");
        printf("4. ERROR (EXIT)\n");
        printf("Enter option: ");
        scanf("%d", &option);

        comparisons = 0;

        switch (option) {
            case 1:
                n = readFile("inAsce.dat", arr);
                if (n <= 0) break;

                printf("Before Sorting:\n");
                printArray(arr, n);

                start = clock();
                mergeSort(arr, 0, n - 1);
                end = clock();

                nanoseconds = (end - start) * (1000000000 / CLOCKS_PER_SEC);

                printf("After Sorting:\n");
                printArray(arr, n);
                writeFile("outMergeAsce.dat", arr, n);

                printf("Number of Comparisons: %d\n", comparisons);
                printf("Execution Time: %ld nanoseconds\n", nanoseconds);
                break;

            case 2:
                n = readFile("inDesc.dat", arr);
                if (n <= 0) break;

                printf("Before Sorting:\n");
                printArray(arr, n);

                start = clock();
                mergeSort(arr, 0, n - 1);
                end = clock();

                nanoseconds = (end - start) * (1000000000 / CLOCKS_PER_SEC);

                printf("After Sorting:\n");
                printArray(arr, n);
                writeFile("outMergeDesc.dat", arr, n);

                printf("Number of Comparisons: %d\n", comparisons);
                printf("Execution Time: %ld nanoseconds\n", nanoseconds);
                break;

            case 3:
                n = readFile("inRand.dat", arr);
                if (n <= 0) break;

                printf("Before Sorting:\n");
                printArray(arr, n);

                start = clock();
                mergeSort(arr, 0, n - 1);
                end = clock();

                nanoseconds = (end - start) * (1000000000 / CLOCKS_PER_SEC);

                printf("After Sorting:\n");
                printArray(arr, n);
                writeFile("outMergeRand.dat", arr, n);

                printf("Number of Comparisons: %d\n", comparisons);
                printf("Execution Time: %ld nanoseconds\n", nanoseconds);
                break;

            case 4:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}
