#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BITS 16

// Recursive function to convert a number to binary (16-bit padded)
void toBinary(int num, char *binary, int index) {
    if (index >= 0) {
        binary[index] = (num % 2) + '0';
        toBinary(num / 2, binary, index - 1);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <n> <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    char *inputFile = argv[2];
    char *outputFile = argv[3];

    FILE *inFile = fopen(inputFile, "r");
    if (inFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *outFile = fopen(outputFile, "w");
    if (outFile == NULL) {
        perror("Error opening output file");
        fclose(inFile);
        return 1;
    }

    int number, count = 0;
    while (count < n && fscanf(inFile, "%d", &number) == 1) {
        char binary[BITS + 1] = {0};
        toBinary(number, binary, BITS - 1);
        fprintf(outFile, "The binary equivalent of %d is %s\n", number, binary);
        printf("The binary equivalent of %d is %s\n", number, binary);
        count++;
    }

    fclose(inFile);
    fclose(outFile);

    return 0;
}
