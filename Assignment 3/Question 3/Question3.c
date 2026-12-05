/*
 * CS1002: Programming Fundamentals
 * Question 3: Polymorphic Geometry Engine using void* and Tagged Structs
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SHAPE_DOT       0
#define SHAPE_LINE      1
#define SHAPE_TRIANGLE  2
#define SHAPE_SQUARE    3
#define SHAPE_RECTANGLE 4

#define PROP_AREA       0
#define PROP_PERIMETER  1
#define PROP_DISTANCE   2

typedef struct {
    int type; /* 0 */
    float x, y;
} Dot;

typedef struct {
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct {
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct {
    int type;
    float x, y, side;
} Square;

typedef struct {
    int type;
    float x, y, width, height;
} Rectangle;

float dist2D(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

float calculateProperty(void *shapePtr, int propertyType) {
    int shapeType;

    if (shapePtr == NULL) {
        return -1.0f;
    }

    shapeType = *(int *)shapePtr;

    switch (shapeType) {
        case SHAPE_DOT: {
            Dot *d = (Dot *)shapePtr;
            if (propertyType == PROP_AREA) return 0.0f;
            if (propertyType == PROP_PERIMETER) return 0.0f;
            if (propertyType == PROP_DISTANCE) return dist2D(d->x, d->y, 0.0f, 0.0f);
            break;
        }
        case SHAPE_LINE: {
            Line *l = (Line *)shapePtr;
            if (propertyType == PROP_AREA) return 0.0f;
            if (propertyType == PROP_PERIMETER) return dist2D(l->x1, l->y1, l->x2, l->y2);
            if (propertyType == PROP_DISTANCE) {
                float midX = (l->x1 + l->x2) / 2.0f;
                float midY = (l->y1 + l->y2) / 2.0f;
                return dist2D(midX, midY, 0.0f, 0.0f);
            }
            break;
        }
        case SHAPE_TRIANGLE: {
            Triangle *t = (Triangle *)shapePtr;
            if (propertyType == PROP_AREA) {
                return 0.5f * fabsf(t->x1 * (t->y2 - t->y3) +
                                    t->x2 * (t->y3 - t->y1) +
                                    t->x3 * (t->y1 - t->y2));
            }
            if (propertyType == PROP_PERIMETER) {
                return dist2D(t->x1, t->y1, t->x2, t->y2) +
                       dist2D(t->x2, t->y2, t->x3, t->y3) +
                       dist2D(t->x3, t->y3, t->x1, t->y1);
            }
            if (propertyType == PROP_DISTANCE) {
                float cx = (t->x1 + t->x2 + t->x3) / 3.0f;
                float cy = (t->y1 + t->y2 + t->y3) / 3.0f;
                return dist2D(cx, cy, 0.0f, 0.0f);
            }
            break;
        }
        case SHAPE_SQUARE: {
            Square *s = (Square *)shapePtr;
            if (propertyType == PROP_AREA) return s->side * s->side;
            if (propertyType == PROP_PERIMETER) return 4.0f * s->side;
            if (propertyType == PROP_DISTANCE) return dist2D(s->x, s->y, 0.0f, 0.0f);
            break;
        }
        case SHAPE_RECTANGLE: {
            Rectangle *r = (Rectangle *)shapePtr;
            if (propertyType == PROP_AREA) return r->width * r->height;
            if (propertyType == PROP_PERIMETER) return 2.0f * (r->width + r->height);
            if (propertyType == PROP_DISTANCE) return dist2D(r->x, r->y, 0.0f, 0.0f);
            break;
        }
        default:
            fprintf(stderr, "Error: Unknown shape type %d.\n", shapeType);
            return -1.0f;
    }

    return -1.0f;
}

int main(void) {
    void *shapes[5];
    const char *shapeNames[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};
    int i;

    Dot *d = (Dot *)malloc(sizeof(Dot));
    Line *l = (Line *)malloc(sizeof(Line));
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    Square *s = (Square *)malloc(sizeof(Square));
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));

    d->type = SHAPE_DOT; d->x = 3.0f; d->y = 4.0f;
    l->type = SHAPE_LINE; l->x1 = 0.0f; l->y1 = 0.0f; l->x2 = 6.0f; l->y2 = 8.0f;
    t->type = SHAPE_TRIANGLE; t->x1 = 0.0f; t->y1 = 0.0f; t->x2 = 4.0f; t->y2 = 0.0f; t->x3 = 0.0f; t->y3 = 3.0f;
    s->type = SHAPE_SQUARE; s->x = 2.0f; s->y = 2.0f; s->side = 5.0f;
    r->type = SHAPE_RECTANGLE; r->x = 1.0f; r->y = 1.0f; r->width = 4.0f; r->height = 6.0f;

    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    printf("%-12s | %-10s | %-18s | %-18s\n",
           "Shape", "Area", "Perimeter/Length", "Dist from Origin");
    printf("\n");

    for (i = 0; i < 5; i++) {
        float area = calculateProperty(shapes[i], PROP_AREA);
        float perim = calculateProperty(shapes[i], PROP_PERIMETER);
        float dist = calculateProperty(shapes[i], PROP_DISTANCE);

        printf("%-12s | %10.2f | %18.2f | %18.2f\n",
               shapeNames[i], area, perim, dist);
    }

    for (i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return EXIT_SUCCESS;
}




