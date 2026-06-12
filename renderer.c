#include <stdio.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
#include "outliner.h"
#include "ft_error.h"

static FT_Outline_Funcs funcs = {
    my_move_to,
    my_line_to,
    my_conic_to,
    my_cubic_to,
    0,
    0
};

long int render_char(FT_Face face, wchar_t wc, long int offset)
{
    int error;
    FT_GlyphSlot slot = face->glyph;
    FT_UInt glyph_index;

    glyph_index = FT_Get_Char_Index(face, wc);
    if (glyph_index == 0) {
        if (debug) fprintf(stderr, "(missing glyph %04X)\n", wc);
        return 0;
    }

    error = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
    if (error) {
        handle_ft_error("FT_Load_Glyph", error, __LINE__);
        return 0;
    }

    if (slot->format != FT_GLYPH_FORMAT_OUTLINE) {
        if (debug) fprintf(stderr, "(not outline glyph)\n");
        return slot->advance.x;
    }

    FT_Outline outline = slot->outline;
    error = FT_Outline_Decompose(&outline, &funcs, NULL);
    if (error) {
        handle_ft_error("FT_Outline_Decompose", error, __LINE__);
    }

    return slot->advance.x;
}