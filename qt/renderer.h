#ifndef RENDERER_H
#define RENDERER_H

#include <QString>
#include <QList>
#include <QPointF>
#include <ft2build.h>
#include FT_FREETYPE_H

struct GlyphPath {
    QList<QPointF> points;
    bool isClosed;
};

class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool loadFont(const QString& fontPath);
    QStringList listFonts(const QString& dirPath);
    QString generateGCode(const QString& text, double safeHeight = 0.1,
                          double depth = 0.01, double scale = 0.0003, double feed = 10.0);
    QString generateDxf(const QString& text);
    QList<QList<QPointF>> renderPreview(const QString& text, double scale = 1.0);

private:
    FT_Library m_library;
    FT_Face m_face;
    bool m_initialized;

    long int renderChar(wchar_t c, long int offset, QList<GlyphPath>& paths);
    void moveTo(FT_Vector* to, void* user);
    void lineTo(FT_Vector* to, void* user);
    void conicTo(FT_Vector* control, FT_Vector* to, void* user);
    void cubicTo(FT_Vector* control1, FT_Vector* control2, FT_Vector* to, void* user);

    static int ftMoveTo(const FT_Vector* to, void* user);
    static int ftLineTo(const FT_Vector* to, void* user);
    static int ftConicTo(const FT_Vector* control, const FT_Vector* to, void* user);
    static int ftCubicTo(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user);

    FT_Vector m_lastPoint;
    QList<GlyphPath>* m_currentPaths;
    const int CSTEPS = 10;
};

#endif // RENDERER_H