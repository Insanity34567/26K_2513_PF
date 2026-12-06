/*
 * CS1002: Programming Fundamentals
 * Question 6: First N Ramanujan-Hardy Taxicab Numbers
 * Author: AMAN KUMAR
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} CubePair;

typedef struct {
    CubePair *data;
    size_t size;
    size_t capacity;
} MinHeap;

unsigned long long cube(unsigned long long x) {
    return x * x * x;
}

void initHeap(MinHeap *h, size_t initialCap) {
    h->data = (CubePair *)malloc(initialCap * sizeof(CubePair));
    if (h->data == NULL) {
        fprintf(stderr, "Error: Initial heap allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    h->size = 0;
    h->capacity = initialCap;
}

void pushHeap(MinHeap *h, CubePair item) {
    size_t idx, parent;
    CubePair temp;

    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->data = (CubePair *)realloc(h->data, h->capacity * sizeof(CubePair));
        if (h->data == NULL) {
            fprintf(stderr, "Error: Heap realloc failed.\n");
            exit(EXIT_FAILURE);
        }
    }

    idx = h->size++;
    h->data[idx] = item;

    while (idx > 0) {
        parent = (idx - 1) / 2;
        if (h->data[idx].sum < h->data[parent].sum) {
            temp = h->data[idx];
            h->data[idx] = h->data[parent];
            h->data[parent] = temp;
            idx = parent;
        } else {
            break;
        }
    }
}

CubePair popHeap(MinHeap *h) {
    CubePair minItem = h->data[0];
    CubePair temp;
    size_t idx = 0, left, right, smallest;

    h->data[0] = h->data[--h->size];

    while (1) {
        left = 2 * idx + 1;
        right = 2 * idx + 2;
        smallest = idx;

        if (left < h->size && h->data[left].sum < h->data[smallest].sum) {
            smallest = left;
        }
        if (right < h->size && h->data[right].sum < h->data[smallest].sum) {
            smallest = right;
        }
        if (smallest != idx) {
            temp = h->data[idx];
            h->data[idx] = h->data[smallest];
            h->data[smallest] = temp;
            idx = smallest;
        } else {
            break;
        }
    }

    return minItem;
}

int main(int argc, char *argv[]) {
    long N;
    long foundCount = 0;
    MinHeap heap;
    CubePair seed, curr, firstMatch;
    unsigned long long prevSum = 0;
    int matchCount = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <N>\n", argv[0]);
        return EXIT_FAILURE;
    }

    N = strtol(argv[1], NULL, 10);
    if (N < 1) {
        fprintf(stderr, "Error: N must be an integer >= 1.\n");
        return EXIT_FAILURE;
    }

    initHeap(&heap, 64);

    seed.a = 1;
    seed.b = 1;
    seed.sum = cube(1) + cube(1);
    pushHeap(&heap, seed);

    while (foundCount < N && heap.size > 0) {
        curr = popHeap(&heap);

        if (curr.a == 1) {
            CubePair nextRow;
            nextRow.a = 1;
            nextRow.b = curr.b + 1;
            nextRow.sum = cube(nextRow.a) + cube(nextRow.b);
            pushHeap(&heap, nextRow);
        }

        if (curr.a + 1 <= curr.b) {
            CubePair nextCol;
            nextCol.a = curr.a + 1;
            nextCol.b = curr.b;
            nextCol.sum = cube(nextCol.a) + cube(nextCol.b);
            pushHeap(&heap, nextCol);
        }

        if (curr.sum == prevSum) {
            matchCount++;
            if (matchCount == 2) {
                foundCount++;
                printf("%ld. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                       foundCount,
                       curr.sum,
                       firstMatch.a, firstMatch.b,
                       curr.a, curr.b);
            }
        } else {
            prevSum = curr.sum;
            firstMatch = curr;
            matchCount = 1;
        }
    }

    free(heap.data);
    return EXIT_SUCCESS;
}



