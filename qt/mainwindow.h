#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QRadioButton>
#include <QPushButton>
#include <QTextEdit>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "renderer.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onTextChanged();
    void onFontChanged(int index);
    void onBrowseFont();
    void onParamChanged();
    void onOutputFormatChanged();
    void onExport();

private:
    void setupUI();
    void createMenuBar();
    void loadSystemFonts();
    QString getFontFamily(const QString& filePath);
    void updatePreview();

    Renderer* m_renderer;
    QLineEdit* m_textInput;
    QComboBox* m_fontCombo;
    QDoubleSpinBox* m_safeHeightSpin;
    QDoubleSpinBox* m_depthSpin;
    QDoubleSpinBox* m_scaleSpin;
    QDoubleSpinBox* m_feedSpin;
    QRadioButton* m_gcodeRadio;
    QRadioButton* m_dxfRadio;
    QPushButton* m_exportBtn;
    QGraphicsScene* m_scene;
    QGraphicsView* m_view;
    QTextEdit* m_outputEdit;
    QString m_currentFontPath;
};

#endif // MAINWINDOW_H