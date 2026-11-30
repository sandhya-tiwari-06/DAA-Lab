#include <stdio.h>
#include <stdlib.h>

// Recursive function to find GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *inFile = fopen(argv[1], "r");
    if (!inFile) {
        perror("Error opening input file");
        return 1;
    }

    FILE *outFile = fopen(argv[2], "w");
    if (!outFile) {
        perror("Error opening output file");
        fclose(inFile);
        return 1;
    }

    int a, b;
    while (fscanf(inFile, "%d %d", &a, &b) == 2) {
        int result = gcd(a, b);
        fprintf(outFile, "The GCD of %d and %d is %d\n", a, b, result);
    }

    fclose(inFile);
    fclose(outFile);

    // Display the contents of the output file
    outFile = fopen(argv[2], "r");
    if (!outFile) {
        perror("Error reading output file");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), outFile)) {
        printf("%s", line);
    }

    fclose(outFile);
    return 0;
}
