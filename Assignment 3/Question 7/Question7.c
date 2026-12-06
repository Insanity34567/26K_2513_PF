/*
 * CS1002: Programming Fundamentals
 * Question 7: Geometric Convex Hull Engine
 * Author: AMAN KUMAR
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SHAPE_DOT  0
#define SHAPE_LINE 1

#define PROP_AREA      0
#define PROP_PERIMETER 1
#define PROP_DISTANCE  2

typedef struct {
    int type;
    double x;
    double y;
} Dot;

typedef struct {
    int type;
    double x1, y1;
    double x2, y2;
} Line;

double calculateProperty(void *shapePtr, int propertyType) {
    int shapeType;

    if (shapePtr == NULL) return -1.0;
    shapeType = *(int *)shapePtr;

    switch (shapeType) {
        case SHAPE_DOT: {
            Dot *d = (Dot *)shapePtr;
            if (propertyType == PROP_AREA || propertyType == PROP_PERIMETER) return 0.0;
            if (propertyType == PROP_DISTANCE) return sqrt(d->x * d->x + d->y * d->y);
            break;
        }
        case SHAPE_LINE: {
            Line *l = (Line *)shapePtr;
            if (propertyType == PROP_AREA) return 0.0;
            if (propertyType == PROP_PERIMETER) {
                double dx = l->x2 - l->x1;
                double dy = l->y2 - l->y1;
                return sqrt(dx * dx + dy * dy);
            }
            if (propertyType == PROP_DISTANCE) {
                double mx = (l->x1 + l->x2) / 2.0;
                double my = (l->y1 + l->y2) / 2.0;
                return sqrt(mx * mx + my * my);
            }
            break;
        }
        default:
            fprintf(stderr, "Error: Unsupported shape type %d.\n", shapeType);
            return -1.0;
    }
    return -1.0;
}

int compareDots(const void *a, const void *b) {
    const Dot *p1 = (const Dot *)a;
    const Dot *p2 = (const Dot *)b;
    if (p1->x < p2->x) return -1;
    if (p1->x > p2->x) return 1;
    if (p1->y < p2->y) return -1;
    if (p1->y > p2->y) return 1;
    return 0;
}

double crossProduct(Dot O, Dot A, Dot B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    Dot *sorted, *hull;
    Line *edges;
    int i, t, k = 0;

    if (n < 3) {
        *hullEdgeCount = 0;
        return NULL;
    }

    sorted = (Dot *)malloc(n * sizeof(Dot));
    hull = (Dot *)malloc(2 * n * sizeof(Dot));
    if (sorted == NULL || hull == NULL) {
        fprintf(stderr, "Error: Convex hull memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < n; i++) {
        sorted[i] = points[i];
    }
    qsort(sorted, n, sizeof(Dot), compareDots);

    for (i = 0; i < n; i++) {
        while (k >= 2 && crossProduct(hull[k - 2], hull[k - 1], sorted[i]) <= 0.0) {
            k--;
        }
        hull[k++] = sorted[i];
    }

    for (i = n - 2, t = k + 1; i >= 0; i--) {
        while (k >= t && crossProduct(hull[k - 2], hull[k - 1], sorted[i]) <= 0.0) {
            k--;
        }
        hull[k++] = sorted[i];
    }

    k--;
    *hullEdgeCount = k;

    edges = (Line *)malloc(k * sizeof(Line));
    if (edges == NULL) {
        fprintf(stderr, "Error: Line array allocation failed.\n");
        free(sorted);
        free(hull);
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < k; i++) {
        int next = (i + 1) % k;
        edges[i].type = SHAPE_LINE; /* Mandatory type = 1 */
        edges[i].x1 = hull[i].x;
        edges[i].y1 = hull[i].y;
        edges[i].x2 = hull[next].x;
        edges[i].y2 = hull[next].y;
    }

    free(sorted);
    free(hull);
    return edges;
}

int main(int argc, char *argv[]) {
    const char *filename = (argc >= 2) ? argv[1] : "points.txt";
    FILE *fp;
    int N, i, hullEdgeCount = 0;
    Dot *points;
    Line *hullEdges;
    double totalPerimeter = 0.0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open '%s'.\n", filename);
        return EXIT_FAILURE;
    }

    if (fscanf(fp, "%d", &N) != 1 || N < 3) {
        fprintf(stderr, "Error: Number of points N must be >= 3.\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    points = (Dot *)malloc(N * sizeof(Dot));
    if (points == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for Dot array.\n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    for (i = 0; i < N; i++) {
        points[i].type = SHAPE_DOT; /* Initialize type = 0 */
        if (fscanf(fp, "%lf,%lf", &points[i].x, &points[i].y) != 2) {
            fprintf(stderr, "Error: Failed to parse coordinates at line %d.\n", i + 2);
            free(points);
            fclose(fp);
            return EXIT_FAILURE;
        }
    }
    fclose(fp);

    hullEdges = computeConvexHull(points, N, &hullEdgeCount);

    printf("Convex Hull Edges (%d edges):\n", hullEdgeCount);
    printf("\n");
    for (i = 0; i < hullEdgeCount; i++) {
        double edgeLength = calculateProperty(&hullEdges[i], PROP_PERIMETER);
        totalPerimeter += edgeLength;

        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f) | Length: %.4f\n",
               i + 1,
               hullEdges[i].x1, hullEdges[i].y1,
               hullEdges[i].x2, hullEdges[i].y2,
               edgeLength);
    }
    printf("\n");
    printf("Total Convex Hull Perimeter: %.4f\n", totalPerimeter);

    free(points);
    free(hullEdges);

    return EXIT_SUCCESS;
}



