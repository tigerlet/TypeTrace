#include <stdio.h>
#include "outliner.h"

FT_Vector last_point;
int debug = 0;

#ifdef DXF
static int bootstrap = 1;
#endif

int my_move_to(const FT_Vector* to, void* user)
{
#ifdef DXF
    if(bootstrap == 0) printf("  0\nSEQEND\n");
    bootstrap = 0;
    printf("  0\nPOLYLINE\n  8\n0\n 66\n     1\n 10\n0.0\n 20\n0.0\n 30\n0.0\n");
    printf("  0\nVERTEX\n  8\n0\n 10\n%ld.000\n 20\n%ld.000\n 30\n0.0\n",
           to->x, to->y);
#else
    if (debug) printf("(moveto %ld,%ld)\n", to->x, to->y);
    printf("G00 Z #1\n");
    printf("G00 X [%ld*#3] Y [%ld*#3]\n", to->x, to->y);
    printf("G01 Z [0-#2] F#4\n");
#endif
    last_point.x = to->x;
    last_point.y = to->y;

    return 0;
}

int my_line_to(const FT_Vector* to, void* user)
{
#ifdef DXF
    printf("  0\nVERTEX\n  8\n0\n 10\n%ld.000\n 20\n%ld.000\n 30\n0.0\n",
           to->x, to->y);
#else
    if (debug) printf("(lineto %ld,%ld)\n", to->x, to->y);
    printf("G01 X [%ld*#3] Y [%ld*#3]\n", to->x, to->y);
#endif
    last_point.x = to->x;
    last_point.y = to->y;

    return 0;
}

int my_conic_to(const FT_Vector* control, const FT_Vector* to, void* user)
{
    int t;
    double x, y;

#ifndef DXF
    if (debug) printf("(conicto %ld,%ld via %ld,%ld)\n",
                       to->x, to->y, control->x, control->y);
#endif
    for(t = 1; t <= CSTEPS; t++) {
        float tf = (float)t / (float)CSTEPS;
        x = SQ(1 - tf) * last_point.x + 2 * tf * (1 - tf) * control->x + SQ(tf) * to->x;
        y = SQ(1 - tf) * last_point.y + 2 * tf * (1 - tf) * control->y + SQ(tf) * to->y;
#ifdef DXF
        printf("  0\nVERTEX\n  8\n0\n 10\n%f\n 20\n%f\n 30\n0.0\n", x, y);
#else
        printf("G01 X [%.2f*#3] Y [%.2f*#3]\n", x, y);
#endif
    }

    last_point.x = to->x;
    last_point.y = to->y;
    return 0;
}

int my_cubic_to(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user)
{
    int t;
    double x, y;

#ifndef DXF
    if (debug) printf("(cubicto %ld,%ld via %ld,%ld and %ld,%ld)\n",
                       to->x, to->y, control1->x, control1->y,
                       control2->x, control2->y);
#endif

    for(t = 1; t <= CSTEPS; t++) {
        float tf = (float)t / (float)CSTEPS;
        x = CUBE(1 - tf) * last_point.x +
            SQ(1 - tf) * 3 * tf * control1->x +
            SQ(tf) * (1 - tf) * 3 * control2->x +
            CUBE(tf) * to->x;
        y = CUBE(1 - tf) * last_point.y +
            SQ(1 - tf) * 3 * tf * control1->y +
            SQ(tf) * (1 - tf) * 3 * control2->y +
            CUBE(tf) * to->y;
#ifdef DXF
        printf("  0\nVERTEX\n  8\n0\n 10\n%f\n 20\n%f\n 30\n0.0\n", x, y);
#else
        printf("G01 X [%.2f*#3] Y [%.2f*#3]\n", x, y);
#endif
    }

    last_point.x = to->x;
    last_point.y = to->y;

    return 0;
}