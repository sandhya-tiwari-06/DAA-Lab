#include <stdio.h>

// Function to swap two integers
void EXCHANGE(int *p, int *q) {
    int temp = *p;
    *p = *q;
    *q = temp;
}

// Function to rotate first p2 elements of array to the right by 1
void ROTATE_RIGHT(int *p1, int p2) {
    int i;
    for (i = p2 - 1; i > 0; i--) {
        EXCHANGE(&p1[i], &p1[i - 1]);
    }
}

int main() {
    int A[9] = {11, 22, 33, 44, 55, 66, 77, 88, 99};
    int i;

    printf("Before ROTATE: ");
    for (i = 0; i < 9; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");

    ROTATE_RIGHT(A, 5);

    printf("After ROTATE: ");
    for (i = 0; i < 9; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");

    return 0;
}
