/*
 * CS1002: Programming Fundamentals
 * Question 5: Hollow 5-Pointed Star Pattern Printing
 * Author: AMAN KUMAR
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int N, width, center;
    int r, c, k, m;

    printf("Enter an odd integer N (N >= 3): ");
    if (scanf("%d", &N) != 1 || N < 3 || N % 2 == 0) {
        fprintf(stderr, "Error: Please enter a valid odd integer >= 3.\n");
        return EXIT_FAILURE;
    }

    width = 4 * N - 3;
    center = 2 * N - 2;

    printf("\nStar Pattern for N = %d:\n\n", N);

    for (r = 0; r < N - 1; r++) {
        for (c = 0; c <= center + r; c++) {
            if (c == center - r || c == center + r) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (c = 0; c < width; c++) {
        if (c < N || c >= width - N) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");

    for (k = 1; k <= N - 1; k++) {
        int leftCol = k;
        int rightCol = (width - 1) - k;
        for (c = 0; c <= rightCol; c++) {
            if (c == leftCol || c == rightCol) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (m = 1; m <= N - 2; m++) {
        int leftOuter = (N - 1) - m;
        int leftInner = center - (2 * m - 1);
        int rightInner = center + (2 * m - 1);
        int rightOuter = (3 * N - 3) + m;

        for (c = 0; c <= rightOuter; c++) {
            if (c == leftOuter || c == leftInner ||
                c == rightInner || c == rightOuter) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (c = 0; c < width; c++) {
        if (c == 0 || c == width - 1) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");

    return EXIT_SUCCESS;
}




