#ifndef RENDERER_H
#define RENDERER_H

#include <ft2build.h>
#include FT_FREETYPE_H

long int render_char(FT_Face face, wchar_t wc, long int offset);

#endif