#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <getopt.h>
#include <ctype.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include "ft_error.h"
#include "outliner.h"
#include "renderer.h"

#define TTFONT "C:\\Windows\\Fonts\\arial.ttf"

int main(int argc, char **argv) {
    FT_Library library;
    FT_Face face;
    int error;
    int i, l;
    long int offset;
    int unicode = 0;
    char *s;
    char *ttfont = TTFONT;

    while((i = getopt(argc, argv, "udf:?")) != -1) {
        switch(i) {
        case 'd':
            debug = 1;
            break;
        case 'f':
            ttfont = optarg;
            break;
        case 'u':
            unicode = 1;
            break;
        case '?':
            fprintf(stderr, "%s [-?] [-u] [-f /some/file.ttf] 'The Text'\n", 
                    argv[0]);
        default:
            return 99;
        }
    }

    error = FT_Init_FreeType(&library);
    if(error) handle_ft_error("FT_Init_FreeType", error, __LINE__);

    error = FT_New_Face(library, ttfont, 0, &face);
    if(error) handle_ft_error("FT_New_Face", error, __LINE__);

#define MYFSIZE 64
    error = FT_Set_Pixel_Sizes(face, 0, MYFSIZE);     
    if(error) handle_ft_error("FT_Set_Pixel_Sizes", error, __LINE__);

    if(unicode) {
        setlocale(LC_CTYPE, "");
    }

    if(optind < argc)
        s = argv[optind];
    else
        s = "Hello world.";

#ifdef DXF
    printf("  0\nSECTION\n  2\nENTITIES\n");
#else
    printf("(font: %s)\n", ttfont);
    if(!unicode) {
        printf("(text: ");
        for (i = 0; i < strlen(s); i++)
            if(isalnum(s[i]))
                printf("%c", s[i]);
            else
                printf("*");
        printf(")\n");
    }
    printf("#1=0.1   (SafeHeight)\n#2=0.01  (Depth of CUT)\n#3=0.0003 (Scale)\n#4=10.0  (Feed)\n");
#endif

    offset = 0;

    l = strlen(s);
    while(*s) {
        wchar_t wc;
        int r = mbtowc(&wc, s, l);
        if(r == -1) { s++; continue; }

#ifndef DXF
        if(!unicode) {
            if(iswalnum(wc))
                printf("(start of symbol %c)\n", wc);
            else
                printf("(start of symbol 0x%02X)\n", wc);
        }
#endif
        offset += render_char(face, wc, offset);
        s += r; l -= r;
    }

#ifdef DXF
    printf("  0\nSEQEND\n");
    printf("  0\nENDSEC\n  0\nEOF\n");
#else
    printf("G00 Z #1\nM02\n");
#endif
    return 0;
}