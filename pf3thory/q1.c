#include <stdio.h>
#include <stdlib.h>
#include <math.h>

enum shapekind
{
    dotkind = 0,
    linekind = 1,
    trianglekind = 2,
    squarekind = 3,
    rectanglekind = 4
};

enum propkind
{
    proparea = 1,
    propperim = 2,
    proporigin = 3
};

typedef struct
{
    int type;
    float x;
    float y;
} dotshape;

typedef struct
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
} lineshape;

typedef struct
{
    int type;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;
} triangleshape;

typedef struct
{
    int type;
    float x;
    float y;
    float side;
} squareshape;

typedef struct
{
    int type;
    float x;
    float y;
    float width;
    float height;
} rectangleshape;

static float pointdist(float ax, float ay, float bx, float by)
{
    float dx = bx - ax;
    float dy = by - ay;
    return sqrtf(dx * dx + dy * dy);
}

float calculateProperty(void *shapePtr, int propertyType)
{
    if (shapePtr == NULL)
    {
        return 0.0f;
    }

    int kind = *(int *)shapePtr;

    switch (kind)
    {
        case dotkind:
        {
            dotshape *d = (dotshape *)shapePtr;
            if (propertyType == proparea || propertyType == propperim)
            {
                return 0.0f;
            }
            if (propertyType == proporigin)
            {
                return pointdist(d->x, d->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }

        case linekind:
        {
            lineshape *l = (lineshape *)shapePtr;
            if (propertyType == proparea)
            {
                return 0.0f;
            }
            if (propertyType == propperim)
            {
                return pointdist(l->x1, l->y1, l->x2, l->y2);
            }
            if (propertyType == proporigin)
            {
                float d1 = pointdist(l->x1, l->y1, 0.0f, 0.0f);
                float d2 = pointdist(l->x2, l->y2, 0.0f, 0.0f);
                return (d1 < d2) ? d1 : d2;
            }
            return 0.0f;
        }

        case trianglekind:
        {
            triangleshape *t = (triangleshape *)shapePtr;
            float a = pointdist(t->x1, t->y1, t->x2, t->y2);
            float b = pointdist(t->x2, t->y2, t->x3, t->y3);
            float c = pointdist(t->x3, t->y3, t->x1, t->y1);

            if (propertyType == propperim)
            {
                return a + b + c;
            }
            if (propertyType == proparea)
            {
                float s = (a + b + c) * 0.5f;
                float underroot = s * (s - a) * (s - b) * (s - c);
                return (underroot > 0.0f) ? sqrtf(underroot) : 0.0f;
            }
            if (propertyType == proporigin)
            {
                float d1 = pointdist(t->x1, t->y1, 0.0f, 0.0f);
                float d2 = pointdist(t->x2, t->y2, 0.0f, 0.0f);
                float d3 = pointdist(t->x3, t->y3, 0.0f, 0.0f);
                float smallest = (d1 < d2) ? d1 : d2;
                return (d3 < smallest) ? d3 : smallest;
            }
            return 0.0f;
        }

        case squarekind:
        {
            squareshape *sq = (squareshape *)shapePtr;
            if (propertyType == proparea)
            {
                return sq->side * sq->side;
            }
            if (propertyType == propperim)
            {
                return 4.0f * sq->side;
            }
            if (propertyType == proporigin)
            {
                return pointdist(sq->x, sq->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }

        case rectanglekind:
        {
            rectangleshape *rect = (rectangleshape *)shapePtr;
            if (propertyType == proparea)
            {
                return rect->width * rect->height;
            }
            if (propertyType == propperim)
            {
                return 2.0f * (rect->width + rect->height);
            }
            if (propertyType == proporigin)
            {
                return pointdist(rect->x, rect->y, 0.0f, 0.0f);
            }
            return 0.0f;
        }

        default:
            return 0.0f;
    }
}

int main(void)
{
    dotshape *d1 = (dotshape *)malloc(sizeof(dotshape));
    lineshape *l1 = (lineshape *)malloc(sizeof(lineshape));
    triangleshape *t1 = (triangleshape *)malloc(sizeof(triangleshape));
    squareshape *s1 = (squareshape *)malloc(sizeof(squareshape));
    rectangleshape *r1 = (rectangleshape *)malloc(sizeof(rectangleshape));

    if (!d1 || !l1 || !t1 || !s1 || !r1)
    {
        free(d1);
        free(l1);
        free(t1);
        free(s1);
        free(r1);
        return 1;
    }

    d1->type = dotkind;
    d1->x = 3.0f;
    d1->y = 4.0f;

    l1->type = linekind;
    l1->x1 = 0.0f;
    l1->y1 = 0.0f;
    l1->x2 = 6.0f;
    l1->y2 = 8.0f;

    t1->type = trianglekind;
    t1->x1 = 0.0f;
    t1->y1 = 0.0f;
    t1->x2 = 3.0f;
    t1->y2 = 0.0f;
    t1->x3 = 0.0f;
    t1->y3 = 4.0f;

    s1->type = squarekind;
    s1->x = 2.0f;
    s1->y = 2.0f;
    s1->side = 5.0f;

    r1->type = rectanglekind;
    r1->x = 1.0f;
    r1->y = 1.0f;
    r1->width = 4.0f;
    r1->height = 6.0f;

    void *shapes[5];
    shapes[0] = d1;
    shapes[1] = l1;
    shapes[2] = t1;
    shapes[3] = s1;
    shapes[4] = r1;

    const char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    for (int idx = 0; idx < 5; idx++)
    {
        float areaout = calculateProperty(shapes[idx], proparea);
        float perimout = calculateProperty(shapes[idx], propperim);
        float originout = calculateProperty(shapes[idx], proporigin);

        printf("%s -> Area: %.2f | Perimeter/Length: %.2f | Origin Dist: %.2f\n",
               names[idx], areaout, perimout, originout);
    }

    for (int idx = 0; idx < 5; idx++)
    {
        free(shapes[idx]);
    }

    return 0;
}