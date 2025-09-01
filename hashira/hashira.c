#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_ROOTS 50
#define MAX_DIGITS 1000

// Convert a character digit to its integer value
int charToDigit(char c) {
    if (isdigit(c)) return c - '0';
    if (isalpha(c)) return toupper(c) - 'A' + 10;
    return -1; // invalid character
}

// Convert number string in base to decimal (long long)
long long convertToDecimal(const char *numStr, int base) {
    long long result = 0;
    int len = strlen(numStr);
    for (int i = 0; i < len; i++) {
        int digit = charToDigit(numStr[i]);
        if (digit < 0 || digit >= base) {
            printf("Invalid digit '%c' for base %d\n", numStr[i], base);
            exit(1);
        }
        result = result * base + digit;
    }
    return result;
}

// Gaussian elimination solver for double matrix (size x size)
void gaussianElimination(double matrix[MAX_ROOTS][MAX_ROOTS], double rhs[MAX_ROOTS], double solution[MAX_ROOTS], int size) {
    int i, j, k, maxRow;
    double tmp, factor;

    for (i = 0; i < size; i++) {
        // Partial pivot
        maxRow = i;
        for (k = i + 1; k < size; k++) {
            if (fabs(matrix[k][i]) > fabs(matrix[maxRow][i]))
                maxRow = k;
        }

        // Swap rows in matrix
        for (j = 0; j < size; j++) {
            tmp = matrix[i][j];
            matrix[i][j] = matrix[maxRow][j];
            matrix[maxRow][j] = tmp;
        }
        // Swap rhs
        tmp = rhs[i];
        rhs[i] = rhs[maxRow];
        rhs[maxRow] = tmp;

        if (fabs(matrix[i][i]) < 1e-14) {
            printf("Matrix is singular or near-singular.\n");
            exit(1);
        }

        // Eliminate below
        for (k = i + 1; k < size; k++) {
            factor = matrix[k][i] / matrix[i][i];
            for (j = i; j < size; j++) {
                matrix[k][j] -= factor * matrix[i][j];
            }
            rhs[k] -= factor * rhs[i];
        }
    }

    // Back substitution
    for (i = size - 1; i >= 0; i--) {
        tmp = rhs[i];
        for (j = i + 1; j < size; j++) {
            tmp -= matrix[i][j] * solution[j];
        }
        solution[i] = tmp / matrix[i][i];
    }
}

int main() {
    FILE *file = fopen("input.json", "r");
    if (!file) {
        printf("Could not open input.json\n");
        return 1;
    } else {
        printf("File opened successfully\n");
    }

    // Read entire file into buffer
    char buffer[10000];
    size_t bytesRead = fread(buffer, 1, sizeof(buffer)-1, file);
    buffer[bytesRead] = '\0';
    fclose(file);

    // Parse n and k
    int totalRoots = 0, minRootsNeeded = 0;
    char *p = strstr(buffer, "\"keys\"");
    if (!p) {
        printf("Invalid JSON: no keys\n");
        return 1;
    }
    p = strstr(p, "\"n\"");
    if (!p) { printf("No n found\n"); return 1; }
    sscanf(p, "\"n\": %d", &totalRoots);

    p = strstr(p, "\"k\"");
    if (!p) { printf("No k found\n"); return 1; }
    sscanf(p, "\"k\": %d", &minRootsNeeded);

    printf("Total roots (n) = %d\n", totalRoots);
    printf("Minimum roots needed (k) = %d\n", minRootsNeeded);

    if (minRootsNeeded > totalRoots) {
        printf("Error: k cannot be greater than n\n");
        return 1;
    }

    // Arrays to hold roots and values
    long long xRoots[MAX_ROOTS];
    long long yValues[MAX_ROOTS];
    int count = 0;

    for (int i = 1; i <= totalRoots; i++) {
        char keyStr[10];
        sprintf(keyStr, "\"%d\"", i);
        char *rootStart = strstr(buffer, keyStr);
        if (!rootStart) {
            printf("Root %d data missing\n", i);
            return 1;
        }
        // Extract base
        char *baseStart = strstr(rootStart, "\"base\"");
        if (!baseStart) {
            printf("Base missing for root %d\n", i);
            return 1;
        }
        int base = 0;
        sscanf(baseStart, "\"base\": \"%d\"", &base);

        // Extract value
        char *valueStart = strstr(rootStart, "\"value\"");
        if (!valueStart) {
            printf("Value missing for root %d\n", i);
            return 1;
        }
        char valStr[MAX_DIGITS];
        sscanf(valueStart, "\"value\": \"%[^\"]\"", valStr);

        long long valDec = convertToDecimal(valStr, base);

        printf("Root %d: base = %d, value = %s (decimal = %lld)\n", i, base, valStr, valDec);

        xRoots[count] = i;  // x = index of root
        yValues[count] = valDec;
        count++;
    }

    // Build Vandermonde matrix and solve for first k roots
    double matrix[MAX_ROOTS][MAX_ROOTS];
    double rhs[MAX_ROOTS];
    double coeffs[MAX_ROOTS];

    printf("\nBuilding matrix for solving polynomial coefficients...\n");
    for (int row = 0; row < minRootsNeeded; row++) {
        double val = 1.0;
        for (int col = 0; col < minRootsNeeded; col++) {
            matrix[row][col] = val;
            val *= xRoots[row];
        }
        rhs[row] = (double)yValues[row];
    }

    gaussianElimination(matrix, rhs, coeffs, minRootsNeeded);

    printf("\nPolynomial coefficients (a0, a1, ..., a%d):\n", minRootsNeeded - 1);
    for (int i = 0; i < minRootsNeeded; i++) {
        printf("a[%d] = %.6lf\n", i, coeffs[i]);
    }

    return 0;
}
