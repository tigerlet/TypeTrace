#ifndef OUTLINER_H
#define OUTLINER_H

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H

#define CSTEPS 10
#define NEQ(a,b) ((a).x != (b).x || (a).y != (b).y)
#define SQ(a) ((a)*(a))
#define CUBE(a) ((a)*(a)*(a))

extern FT_Vector last_point;
extern int debug;

int my_move_to(const FT_Vector* to, void* user);
int my_line_to(const FT_Vector* to, void* user);
int my_conic_to(const FT_Vector* control, const FT_Vector* to, void* user);
int my_cubic_to(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user);

#endif