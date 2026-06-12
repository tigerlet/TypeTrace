#include "renderer.h"
#include <QDir>
#include <QFileInfo>
#include FT_OUTLINE_H

Renderer::Renderer() : m_initialized(false)
{
    FT_Error error = FT_Init_FreeType(&m_library);
    if (error == 0) {
        m_initialized = true;
    }
}

Renderer::~Renderer()
{
    if (m_face) {
        FT_Done_Face(m_face);
    }
    if (m_library) {
        FT_Done_FreeType(m_library);
    }
}

bool Renderer::loadFont(const QString& fontPath)
{
    if (!m_initialized) return false;

    if (m_face) {
        FT_Done_Face(m_face);
        m_face = nullptr;
    }

    FT_Error error = FT_New_Face(m_library, fontPath.toUtf8().constData(), 0, &m_face);
    if (error != 0) return false;

    error = FT_Set_Pixel_Sizes(m_face, 0, 64);
    return error == 0;
}

QStringList Renderer::listFonts(const QString& dirPath)
{
    QStringList fonts;
    QDir dir(dirPath);
    if (!dir.exists()) return fonts;

    QStringList filters;
    filters << "*.ttf" << "*.otf" << "*.ttc" << "*.pfb";
    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);

    foreach (QFileInfo file, files) {
        fonts.append(file.absoluteFilePath());
    }
    return fonts;
}

int Renderer::ftMoveTo(const FT_Vector* to, void* user)
{
    Renderer* renderer = reinterpret_cast<Renderer*>(user);
    renderer->moveTo(const_cast<FT_Vector*>(to), user);
    return 0;
}

int Renderer::ftLineTo(const FT_Vector* to, void* user)
{
    Renderer* renderer = reinterpret_cast<Renderer*>(user);
    renderer->lineTo(const_cast<FT_Vector*>(to), user);
    return 0;
}

int Renderer::ftConicTo(const FT_Vector* control, const FT_Vector* to, void* user)
{
    Renderer* renderer = reinterpret_cast<Renderer*>(user);
    renderer->conicTo(const_cast<FT_Vector*>(control), const_cast<FT_Vector*>(to), user);
    return 0;
}

int Renderer::ftCubicTo(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user)
{
    Renderer* renderer = reinterpret_cast<Renderer*>(user);
    renderer->cubicTo(const_cast<FT_Vector*>(control1), const_cast<FT_Vector*>(control2), const_cast<FT_Vector*>(to), user);
    return 0;
}

void Renderer::moveTo(FT_Vector* to, void* user)
{
    Q_UNUSED(user);
    GlyphPath path;
    path.isClosed = false;
    path.points.append(QPointF(to->x, to->y));
    m_currentPaths->append(path);
    m_lastPoint = *to;
}

void Renderer::lineTo(FT_Vector* to, void* user)
{
    Q_UNUSED(user);
    if (!m_currentPaths->isEmpty()) {
        m_currentPaths->last().points.append(QPointF(to->x, to->y));
    }
    m_lastPoint = *to;
}

void Renderer::conicTo(FT_Vector* control, FT_Vector* to, void* user)
{
    Q_UNUSED(user);
    if (m_currentPaths->isEmpty()) return;

    for (int t = 1; t <= CSTEPS; t++) {
        float tf = static_cast<float>(t) / static_cast<float>(CSTEPS);
        double x = (1-tf)*(1-tf) * m_lastPoint.x + 2*tf*(1-tf) * control->x + tf*tf * to->x;
        double y = (1-tf)*(1-tf) * m_lastPoint.y + 2*tf*(1-tf) * control->y + tf*tf * to->y;
        m_currentPaths->last().points.append(QPointF(x, y));
    }
    m_lastPoint = *to;
}

void Renderer::cubicTo(FT_Vector* control1, FT_Vector* control2, FT_Vector* to, void* user)
{
    Q_UNUSED(user);
    if (m_currentPaths->isEmpty()) return;

    for (int t = 1; t <= CSTEPS; t++) {
        float tf = static_cast<float>(t) / static_cast<float>(CSTEPS);
        double x = (1-tf)*(1-tf)*(1-tf) * m_lastPoint.x +
                   3*(1-tf)*(1-tf)*tf * control1->x +
                   3*(1-tf)*tf*tf * control2->x +
                   tf*tf*tf * to->x;
        double y = (1-tf)*(1-tf)*(1-tf) * m_lastPoint.y +
                   3*(1-tf)*(1-tf)*tf * control1->y +
                   3*(1-tf)*tf*tf * control2->y +
                   tf*tf*tf * to->y;
        m_currentPaths->last().points.append(QPointF(x, y));
    }
    m_lastPoint = *to;
}

long int Renderer::renderChar(wchar_t c, long int offset, QList<GlyphPath>& paths)
{
    if (!m_face) return 0;

    m_currentPaths = &paths;

    FT_UInt glyph_index = FT_Get_Char_Index(m_face, static_cast<FT_ULong>(c));
    if (glyph_index == 0) return 0;

    FT_Error error = FT_Load_Glyph(m_face, glyph_index, FT_LOAD_NO_BITMAP);
    if (error != 0) return 0;

    FT_Outline outline = m_face->glyph->outline;

    FT_Outline_Funcs func_interface;
    func_interface.shift = 0;
    func_interface.delta = 0;
    func_interface.move_to = ftMoveTo;
    func_interface.line_to = ftLineTo;
    func_interface.conic_to = ftConicTo;
    func_interface.cubic_to = ftCubicTo;

    FT_Outline_Translate(&outline, offset, 0L);

    error = FT_Outline_Decompose(&outline, &func_interface, this);
    if (error != 0) return 0;

    return m_face->glyph->advance.x;
}

QString Renderer::generateGCode(const QString& text, double safeHeight,
                                double depth, double scale, double feed)
{
    QString gcode;
    QTextStream stream(&gcode);

    stream << QString("(font: %1)\n").arg(m_face ? QString::fromUtf8(m_face->family_name) : "unknown");
    stream << QString("(text: %1)\n").arg(text);
    stream << QString("#1=%1   (SafeHeight)\n").arg(safeHeight, 0, 'f', 3);
    stream << QString("#2=%1  (Depth of CUT)\n").arg(depth, 0, 'f', 3);
    stream << QString("#3=%1 (Scale)\n").arg(scale, 0, 'e', 4);
    stream << QString("#4=%1  (Feed)\n").arg(feed, 0, 'f', 1);

    QList<GlyphPath> allPaths;
    long int offset = 0;

    foreach (QChar ch, text) {
        wchar_t wc = ch.unicode();
        offset += renderChar(wc, offset, allPaths);
    }

    foreach (const GlyphPath& path, allPaths) {
        if (path.points.isEmpty()) continue;

        QPointF start = path.points.first();
        stream << QString("G00 Z #1\n");
        stream << QString("G00 X [%1*#3] Y [%2*#3]\n").arg(start.x()).arg(start.y());
        stream << QString("G01 Z [0-#2] F#4\n");

        for (int i = 1; i < path.points.size(); i++) {
            QPointF pt = path.points[i];
            stream << QString("G01 X [%1*#3] Y [%2*#3]\n").arg(pt.x()).arg(pt.y());
        }
    }

    stream << "G00 Z #1\n";
    stream << "M02\n";

    return gcode;
}

QString Renderer::generateDxf(const QString& text)
{
    QString dxf;
    QTextStream stream(&dxf);

    stream << "  0\nSECTION\n  2\nENTITIES\n";

    QList<GlyphPath> allPaths;
    long int offset = 0;

    foreach (QChar ch, text) {
        wchar_t wc = ch.unicode();
        offset += renderChar(wc, offset, allPaths);
    }

    foreach (const GlyphPath& path, allPaths) {
        if (path.points.isEmpty()) continue;

        stream << "  0\nPOLYLINE\n  8\n0\n 66\n     1\n 10\n0.0\n 20\n0.0\n 30\n0.0\n";

        foreach (const QPointF& pt, path.points) {
            stream << QString("  0\nVERTEX\n  8\n0\n 10\n%1\n 20\n%2\n 30\n0.0\n")
                      .arg(pt.x()).arg(pt.y());
        }

        stream << "  0\nSEQEND\n";
    }

    stream << "  0\nENDSEC\n  0\nEOF\n";

    return dxf;
}

QList<QList<QPointF>> Renderer::renderPreview(const QString& text, double scale)
{
    QList<QList<QPointF>> result;
    QList<GlyphPath> allPaths;
    long int offset = 0;

    foreach (QChar ch, text) {
        wchar_t wc = ch.unicode();
        offset += renderChar(wc, offset, allPaths);
    }

    foreach (const GlyphPath& path, allPaths) {
        QList<QPointF> scaledPath;
        foreach (const QPointF& pt, path.points) {
            scaledPath.append(QPointF(pt.x() * scale, -pt.y() * scale));
        }
        result.append(scaledPath);
    }

    return result;
}