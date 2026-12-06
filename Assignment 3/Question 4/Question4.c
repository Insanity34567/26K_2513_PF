/*
 * CS1002: Programming Fundamentals
 * Question 4: Hollow Pentagon Pattern Printing
 * Author: AMAN KUMAR
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int N, r, k, s;

    printf("Enter an odd integer N (N >= 3): ");
    if (scanf("%d", &N) != 1 || N < 3 || N % 2 == 0) {
        fprintf(stderr, "Error: Please enter a valid odd integer >= 3.\n");
        return EXIT_FAILURE;
    }

    printf("\nPentagon Pattern for N = %d:\n\n", N);

    for (r = 0; r < N; r++) {
        for (s = 0; s < 2 * (N - 1 - r); s++) {
            printf(" ");
        }

        if (r == 0) {
            printf("*\n");
        } else {
            printf("*");
            for (s = 0; s < 4 * r - 1; s++) {
                printf(" ");
            }
            printf("*\n");
        }
    }

    for (k = 1; k < N - 1; k++) {
        for (s = 0; s < k; s++) {
            printf(" ");
        }

        printf("*");
        for (s = 0; s < (4 * N - 5) - 2 * k; s++) {
            printf(" ");
        }
        printf("*\n");
    }

    for (s = 0; s < N - 1; s++) {
        printf(" ");
    }
    for (k = 0; k < N; k++) {
        printf("*");
        if (k < N - 1) {
            printf(" ");
        }
    }
    printf("\n");

    return EXIT_SUCCESS;
}




