#include "mainwindow.h"
#include <QGuiApplication>
#include <QScreen>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QScrollArea>
#include <QSplitter>
#include <QGraphicsPathItem>
#include <QPainterPath>
#include <QDir>
#include <QFileInfo>
#include <QIcon>
#include <QRegularExpression>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_renderer(new Renderer())
{
    setWindowTitle("TypeTrace");
    setWindowIcon(QIcon::fromTheme("font"));
    setMinimumSize(1000, 600);
    setupUI();
    createMenuBar();
    loadSystemFonts();
    move(QGuiApplication::primaryScreen()->geometry().center() - rect().center());
    raise();
    activateWindow();
}

MainWindow::~MainWindow()
{
    delete m_renderer;
}

void MainWindow::setupUI()
{
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftPanel->setFixedWidth(320);

    QGroupBox* inputGroup = new QGroupBox("Input Settings");
    inputGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QFormLayout* inputLayout = new QFormLayout(inputGroup);
    inputLayout->setSpacing(8);

    m_textInput = new QLineEdit("Hello World");
    m_textInput->setPlaceholderText("Enter text to trace...");
    m_textInput->setStyleSheet("padding: 6px; border: 1px solid #ccc; border-radius: 4px;");
    inputLayout->addRow("Text:", m_textInput);

    QWidget* fontWidget = new QWidget();
    QHBoxLayout* fontLayout = new QHBoxLayout(fontWidget);
    fontLayout->setContentsMargins(0, 0, 0, 0);
    m_fontCombo = new QComboBox();
    m_fontCombo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_fontCombo->setStyleSheet("padding: 4px; border: 1px solid #ccc; border-radius: 4px;");
    QPushButton* browseBtn = new QPushButton();
    browseBtn->setIcon(QIcon::fromTheme("folder-open"));
    browseBtn->setFixedWidth(36);
    browseBtn->setStyleSheet("border: 1px solid #ccc; border-radius: 4px;");
    fontLayout->addWidget(m_fontCombo);
    fontLayout->addWidget(browseBtn);
    inputLayout->addRow("Font:", fontWidget);

    leftLayout->addWidget(inputGroup);

    QGroupBox* paramGroup = new QGroupBox("Machine Parameters");
    paramGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QFormLayout* paramLayout = new QFormLayout(paramGroup);
    paramLayout->setSpacing(8);

    m_safeHeightSpin = new QDoubleSpinBox();
    m_safeHeightSpin->setRange(0.001, 10.0);
    m_safeHeightSpin->setValue(0.1);
    m_safeHeightSpin->setDecimals(3);
    m_safeHeightSpin->setStyleSheet("padding: 4px; border: 1px solid #ccc; border-radius: 4px;");
    paramLayout->addRow("Safe Height:", m_safeHeightSpin);

    m_depthSpin = new QDoubleSpinBox();
    m_depthSpin->setRange(0.001, 10.0);
    m_depthSpin->setValue(0.01);
    m_depthSpin->setDecimals(3);
    m_depthSpin->setStyleSheet("padding: 4px; border: 1px solid #ccc; border-radius: 4px;");
    paramLayout->addRow("Cut Depth:", m_depthSpin);

    m_scaleSpin = new QDoubleSpinBox();
    m_scaleSpin->setRange(0.00001, 0.01);
    m_scaleSpin->setValue(0.0003);
    m_scaleSpin->setDecimals(5);
    m_scaleSpin->setStyleSheet("padding: 4px; border: 1px solid #ccc; border-radius: 4px;");
    paramLayout->addRow("Scale:", m_scaleSpin);

    m_feedSpin = new QDoubleSpinBox();
    m_feedSpin->setRange(1.0, 1000.0);
    m_feedSpin->setValue(10.0);
    m_feedSpin->setDecimals(1);
    m_feedSpin->setStyleSheet("padding: 4px; border: 1px solid #ccc; border-radius: 4px;");
    paramLayout->addRow("Feed Rate:", m_feedSpin);

    leftLayout->addWidget(paramGroup);

    QGroupBox* formatGroup = new QGroupBox("Output Format");
    formatGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QHBoxLayout* formatLayout = new QHBoxLayout(formatGroup);

    m_gcodeRadio = new QRadioButton("G-Code");
    m_gcodeRadio->setChecked(true);
    m_dxfRadio = new QRadioButton("DXF");
    formatLayout->addWidget(m_gcodeRadio);
    formatLayout->addWidget(m_dxfRadio);
    formatLayout->addStretch();

    leftLayout->addWidget(formatGroup);

    QWidget* btnWidget = new QWidget();
    QHBoxLayout* btnLayout = new QHBoxLayout(btnWidget);
    btnLayout->setSpacing(8);

    m_exportBtn = new QPushButton("Export");
    m_exportBtn->setIcon(QIcon::fromTheme("document-export"));
    m_exportBtn->setStyleSheet("background-color: #2196F3; color: white; padding: 8px 16px; border: none; border-radius: 4px;");
    btnLayout->addWidget(m_exportBtn);

    leftLayout->addWidget(btnWidget);
    leftLayout->addStretch();

    mainLayout->addWidget(leftPanel);

    QSplitter* splitter = new QSplitter(Qt::Vertical);

    QWidget* previewWidget = new QWidget();
    QVBoxLayout* previewLayout = new QVBoxLayout(previewWidget);

    QGroupBox* previewGroup = new QGroupBox("Preview");
    previewGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout* groupLayout = new QVBoxLayout(previewGroup);

    m_scene = new QGraphicsScene(this);
    m_scene->setBackgroundBrush(QColor(245, 245, 245));
    m_view = new QGraphicsView(m_scene);
    m_view->setRenderHint(QPainter::Antialiasing);
    m_view->setDragMode(QGraphicsView::ScrollHandDrag);
    m_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    m_view->setStyleSheet("border: 1px solid #ccc; border-radius: 4px;");
    groupLayout->addWidget(m_view);

    previewLayout->addWidget(previewGroup);
    splitter->addWidget(previewWidget);

    QWidget* outputWidget = new QWidget();
    QVBoxLayout* outputLayout = new QVBoxLayout(outputWidget);

    QGroupBox* outputGroup = new QGroupBox("Output");
    outputGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout* outputGroupLayout = new QVBoxLayout(outputGroup);

    m_outputEdit = new QTextEdit();
    m_outputEdit->setReadOnly(true);
    m_outputEdit->setFontFamily("Monospace");
    m_outputEdit->setFontPointSize(10);
    m_outputEdit->setStyleSheet("border: 1px solid #ccc; border-radius: 4px; background-color: #ffffff; color: #333333;");
    outputGroupLayout->addWidget(m_outputEdit);

    outputLayout->addWidget(outputGroup);
    splitter->addWidget(outputWidget);

    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);

    mainLayout->addWidget(splitter);

    connect(m_textInput, &QLineEdit::textChanged, this, &MainWindow::onTextChanged);
    connect(m_fontCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, &MainWindow::onFontChanged);
    connect(browseBtn, &QPushButton::clicked, this, &MainWindow::onBrowseFont);
    connect(m_safeHeightSpin, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onParamChanged);
    connect(m_depthSpin, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onParamChanged);
    connect(m_scaleSpin, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onParamChanged);
    connect(m_feedSpin, static_cast<void(QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &MainWindow::onParamChanged);
    connect(m_gcodeRadio, &QRadioButton::clicked, this, &MainWindow::onOutputFormatChanged);
    connect(m_dxfRadio, &QRadioButton::clicked, this, &MainWindow::onOutputFormatChanged);
    connect(m_exportBtn, &QPushButton::clicked, this, &MainWindow::onExport);

    onTextChanged();
}

void MainWindow::createMenuBar()
{
    QMenu* fileMenu = menuBar()->addMenu("File");
    QAction* exitAction = fileMenu->addAction(QIcon::fromTheme("application-exit"), "Exit");
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    QMenu* helpMenu = menuBar()->addMenu("Help");
    QAction* aboutAction = helpMenu->addAction(QIcon::fromTheme("help-about"), "About");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About TypeTrace",
                           "TypeTrace - Convert text to G-Code or DXF\n\n"
                           "This application converts text using TrueType fonts\n"
                           "into machine-readable G-Code for CNC machines\n"
                           "or DXF files for CAD applications.\n\n"
                           "Author: Yuming Xu\n"
                           "License: GNU GPL v2");
    });
}

void MainWindow::loadSystemFonts()
{
    QStringList fontDirs = {
        "/usr/share/fonts/truetype",
        "/usr/share/fonts/opentype",
        "/usr/local/share/fonts",
        QDir::homePath() + "/.fonts",
        "C:/Windows/Fonts"
    };

    foreach (const QString& dir, fontDirs) {
        QStringList fonts = m_renderer->listFonts(dir);
        foreach (const QString& font, fonts) {
            QString family = getFontFamily(font);
            m_fontCombo->addItem(family, font);
        }
    }

    if (m_fontCombo->count() > 0) {
        onFontChanged(0);
    }
}

QString MainWindow::getFontFamily(const QString& filePath)
{
    QFileInfo info(filePath);
    QString name = info.baseName();
    name.replace(QRegularExpression("[_-]"), " ");
    return name;
}

void MainWindow::onTextChanged()
{
    updatePreview();
}

void MainWindow::onFontChanged(int index)
{
    if (index >= 0 && index < m_fontCombo->count()) {
        m_currentFontPath = m_fontCombo->itemData(index).toString();
        if (m_renderer->loadFont(m_currentFontPath)) {
            updatePreview();
        }
    }
}

void MainWindow::onBrowseFont()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select Font File",
                                                    QString(),
                                                    "Font Files (*.ttf *.otf *.ttc *.pfb)");
    if (!filePath.isEmpty()) {
        QString family = getFontFamily(filePath);
        int index = m_fontCombo->findText(family);
        if (index >= 0) {
            m_fontCombo->setCurrentIndex(index);
        } else {
            m_fontCombo->addItem(family, filePath);
            m_fontCombo->setCurrentIndex(m_fontCombo->count() - 1);
        }
    }
}

void MainWindow::onParamChanged()
{
    updatePreview();
}

void MainWindow::onOutputFormatChanged()
{
    updatePreview();
}

void MainWindow::onExport()
{
    QString text = m_textInput->text();
    QString output;

    if (m_gcodeRadio->isChecked()) {
        output = m_renderer->generateGCode(text,
                                           m_safeHeightSpin->value(),
                                           m_depthSpin->value(),
                                           m_scaleSpin->value(),
                                           m_feedSpin->value());
    } else {
        output = m_renderer->generateDxf(text);
    }

    QString filter = m_gcodeRadio->isChecked() ? "G-Code Files (*.ngc *.nc *.gcode)"
                                               : "DXF Files (*.dxf)";
    QString defaultExt = m_gcodeRadio->isChecked() ? ".ngc" : ".dxf";

    QString filePath = QFileDialog::getSaveFileName(this, "Export File",
                                                    text + defaultExt, filter);
    if (!filePath.isEmpty()) {
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&file);
            stream << output;
            file.close();
            QMessageBox::information(this, "Export Successful",
                                    "File exported successfully!");
        } else {
            QMessageBox::warning(this, "Export Failed",
                                "Failed to save file.");
        }
    }
}

void MainWindow::updatePreview()
{
    QString text = m_textInput->text();
    if (text.isEmpty()) {
        m_scene->clear();
        m_outputEdit->clear();
        return;
    }

    QList<QList<QPointF>> paths = m_renderer->renderPreview(text, 0.5);

    m_scene->clear();

    QPainterPath combinedPath;
    foreach (const QList<QPointF>& path, paths) {
        if (path.size() < 2) continue;

        QPainterPath p;
        p.moveTo(path.first());
        for (int i = 1; i < path.size(); i++) {
            p.lineTo(path[i]);
        }
        combinedPath.addPath(p);
    }

    m_scene->addPath(combinedPath, QPen(QColor(0, 100, 200), 2));
    m_scene->setSceneRect(combinedPath.boundingRect().adjusted(-20, -20, 20, 20));
    m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);

    QString output;
    if (m_gcodeRadio->isChecked()) {
        output = m_renderer->generateGCode(text,
                                           m_safeHeightSpin->value(),
                                           m_depthSpin->value(),
                                           m_scaleSpin->value(),
                                           m_feedSpin->value());
    } else {
        output = m_renderer->generateDxf(text);
    }
    m_outputEdit->setPlainText(output);
}