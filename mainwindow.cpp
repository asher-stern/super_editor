#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QToolBar>
#include <QMenuBar>
#include <QMenu>
#include <QFileDialog>
#include <QTextDocumentWriter>
#include <QTextDocument>
#include <QMessageBox>
#include <QFileInfo>
#include <QFile>
#include <QProcess>
#include <QTemporaryFile>
#include <QDir>
#include <QApplication>
#include <QFont>
#include <QStyle>
#include <QSettings>
#include <QPrinter>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QTextTable>
#include <QTextTableFormat>
#include <QTextTableCell>
#include <QTextTableCellFormat>
#include <QGridLayout>
#include <QAbstractTextDocumentLayout>
#include <QSignalBlocker>
#include <QImage>
#include <QKeyEvent>
#include <QEvent>
#include <QTextList>
#include <QTextListFormat>
#include <QTextBlock>
#include <QInputDialog>
#include <QToolButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    
    // Initialize UI font size
    QSettings settings("SuperEditor", "Settings");
    defaultUIFontSize = QApplication::font().pointSize();
    uiFontSize = settings.value("uiFontSize", defaultUIFontSize).toInt();
    updateUIFont();
    
    // Load last directory from settings
    lastDirectory = settings.value("lastDirectory", QDir::homePath()).toString();
    
    // Initialize font and zoom values
    baseFontSize = 12;
    currentZoomPercentage = 100;

    // Create scroll area for page view
    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea { background-color: #808080; border: none; }");
    
    QWidget *container = new QWidget(scrollArea);
    container->setStyleSheet("QWidget { background-color: #808080; }");
    
    QGridLayout *layout = new QGridLayout(container);
    layout->setContentsMargins(20, 20, 20, 20);
    
    textEdit = new QTextEdit(container);
    textEdit->setStyleSheet("QTextEdit { background-color: white; border: 1px solid #777; }");
    textEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    textEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    textEdit->installEventFilter(this);
    
    layout->addWidget(textEdit, 0, 0, Qt::AlignCenter);
    container->setLayout(layout);
    scrollArea->setWidget(container);
    
    setCentralWidget(scrollArea);
    
    // Create menu bar
    QMenuBar *menuBar = this->menuBar();
    
    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    
    actionNew = new QAction("&New", this);
    actionNew->setShortcut(QKeySequence::New);
    actionNew->setIcon(style()->standardIcon(QStyle::SP_FileIcon));
    
    actionOpen = new QAction("&Open", this);
    actionOpen->setShortcut(QKeySequence::Open);
    actionOpen->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    
    actionSave = new QAction("&Save", this);
    actionSave->setShortcut(QKeySequence::Save);
    actionSave->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    
    actionSaveAs = new QAction("Save &As", this);
    actionSaveAs->setShortcut(QKeySequence::SaveAs);
    
    actionExportPDF = new QAction("Export to &PDF", this);
    actionExportPDF->setIcon(style()->standardIcon(QStyle::SP_DriveHDIcon));
    
    actionClose = new QAction("&Close", this);
    actionClose->setShortcut(QKeySequence::Close);
    
    actionExit = new QAction("E&xit", this);
    actionExit->setShortcut(QKeySequence::Quit);
    
    fileMenu->addAction(actionNew);
    fileMenu->addAction(actionOpen);
    fileMenu->addAction(actionSave);
    fileMenu->addAction(actionSaveAs);
    fileMenu->addAction(actionExportPDF);
    fileMenu->addSeparator();
    fileMenu->addAction(actionClose);
    fileMenu->addSeparator();
    fileMenu->addAction(actionExit);
    
    // Insert menu
    QMenu *insertMenu = menuBar->addMenu("&Insert");
    actionInsertTable = new QAction("&Table...", this);
    actionInsertTable->setShortcut(QKeySequence("Ctrl+T"));
    insertMenu->addAction(actionInsertTable);

    actionInsertImage = new QAction("&Image...", this);
    actionInsertImage->setShortcut(QKeySequence("Ctrl+Shift+I"));
    insertMenu->addAction(actionInsertImage);
    
    // Options menu
    QMenu *optionsMenu = menuBar->addMenu("&Options");
    
    actionIncreaseUIFontSize = new QAction("Increase UI Size", this);
    actionIncreaseUIFontSize->setShortcut(QKeySequence("Ctrl++"));
    
    actionDecreaseUIFontSize = new QAction("Decrease UI Size", this);
    actionDecreaseUIFontSize->setShortcut(QKeySequence("Ctrl+-"));
    
    actionResetUIFontSize = new QAction("Reset UI Size", this);
    actionResetUIFontSize->setShortcut(QKeySequence("Ctrl+0"));
    
    optionsMenu->addAction(actionIncreaseUIFontSize);
    optionsMenu->addAction(actionDecreaseUIFontSize);
    optionsMenu->addSeparator();
    optionsMenu->addAction(actionResetUIFontSize);
    
    // Create toolbar
    QToolBar *toolBar = addToolBar("Format");
    
    // Format actions with icons
    actionBold = new QAction("𝐁", this);
    actionBold->setCheckable(true);
    actionBold->setShortcut(QKeySequence::Bold);
    actionBold->setToolTip("Bold (Ctrl+B)");
    
    actionItalic = new QAction("𝐼", this);
    actionItalic->setCheckable(true);
    actionItalic->setShortcut(QKeySequence::Italic);
    actionItalic->setToolTip("Italic (Ctrl+I)");
    
    actionUnderline = new QAction("U̲", this);
    actionUnderline->setCheckable(true);
    actionUnderline->setShortcut(QKeySequence::Underline);
    actionUnderline->setToolTip("Underline (Ctrl+U)");
    
    toolBar->addAction(actionBold);
    toolBar->addAction(actionItalic);
    toolBar->addAction(actionUnderline);
    toolBar->addSeparator();
    
    // Text direction actions
    actionTextDirectionLTR = new QAction("→", this);
    actionTextDirectionLTR->setCheckable(true);
    actionTextDirectionLTR->setToolTip("Left-to-Right Text Direction");
    
    actionTextDirectionRTL = new QAction("←", this);
    actionTextDirectionRTL->setCheckable(true);
    actionTextDirectionRTL->setToolTip("Right-to-Left Text Direction");
    
    toolBar->addAction(actionTextDirectionLTR);
    toolBar->addAction(actionTextDirectionRTL);
    toolBar->addSeparator();
    
    // Alignment actions
    actionAlignLeft = new QAction("◀", this);
    actionAlignLeft->setCheckable(true);
    actionAlignLeft->setShortcut(QKeySequence("Ctrl+L"));
    actionAlignLeft->setToolTip("Align Left (Ctrl+L)");
    
    actionAlignCenter = new QAction("≡", this);
    actionAlignCenter->setCheckable(true);
    actionAlignCenter->setShortcut(QKeySequence("Ctrl+E"));
    actionAlignCenter->setToolTip("Align Center (Ctrl+E)");
    
    actionAlignRight = new QAction("▶", this);
    actionAlignRight->setCheckable(true);
    actionAlignRight->setShortcut(QKeySequence("Ctrl+R"));
    actionAlignRight->setToolTip("Align Right (Ctrl+R)");
    
    toolBar->addAction(actionAlignLeft);
    toolBar->addAction(actionAlignCenter);
    toolBar->addAction(actionAlignRight);
    toolBar->addSeparator();
    
    // List actions
    QToolButton *bulletedListButton = new QToolButton(this);
    bulletedListButton->setText("•");
    bulletedListButton->setToolTip("Bulleted List");
    bulletedListButton->setStyleSheet("QToolButton { border: 1px solid #c0c0c0; border-radius: 3px; margin: 1px; padding: 2px 6px; } QToolButton:hover { background-color: #e0e0e0; } QToolButton:pressed { background-color: #d0d0d0; }");
    toolBar->addWidget(bulletedListButton);
    
    QToolButton *numberedListButton = new QToolButton(this);
    numberedListButton->setText("1.");
    numberedListButton->setToolTip("Numbered List (Default Start: 1)");
    numberedListButton->setPopupMode(QToolButton::MenuButtonPopup);
    numberedListButton->setStyleSheet("QToolButton { border: 1px solid #c0c0c0; border-radius: 3px; margin: 1px; padding: 2px 2px; } QToolButton:hover { background-color: #e0e0e0; } QToolButton:pressed { background-color: #d0d0d0; }");
    
    QMenu *numberedListMenu = new QMenu(numberedListButton);
    QAction *actionSetStartValue = new QAction("Set Start Value...", this);
    numberedListMenu->addAction(actionSetStartValue);
    numberedListButton->setMenu(numberedListMenu);
    toolBar->addWidget(numberedListButton);
    
    toolBar->addSeparator();
    
    // Font size combo
    fontSizeCombo = new QComboBox(this);
    fontSizeCombo->addItem("8");
    fontSizeCombo->addItem("9");
    fontSizeCombo->addItem("10");
    fontSizeCombo->addItem("11");
    fontSizeCombo->addItem("12");
    fontSizeCombo->addItem("14");
    fontSizeCombo->addItem("16");
    fontSizeCombo->addItem("18");
    fontSizeCombo->addItem("20");
    fontSizeCombo->addItem("22");
    fontSizeCombo->addItem("24");
    fontSizeCombo->addItem("26");
    fontSizeCombo->addItem("28");
    fontSizeCombo->addItem("36");
    fontSizeCombo->addItem("48");
    fontSizeCombo->addItem("72");
    fontSizeCombo->setCurrentText("12");
    toolBar->addWidget(fontSizeCombo);
    
    toolBar->addSeparator();

    // Zoom combo
    zoomCombo = new QComboBox(this);
    zoomCombo->setEditable(true);
    zoomCombo->addItem("25%");
    zoomCombo->addItem("50%");
    zoomCombo->addItem("75%");
    zoomCombo->addItem("100%");
    zoomCombo->addItem("125%");
    zoomCombo->addItem("150%");
    zoomCombo->addItem("200%");
    zoomCombo->addItem("Fit to Width");
    zoomCombo->addItem("Fit to Height");
    zoomCombo->setCurrentText("100%");
    toolBar->addWidget(zoomCombo);
    
    // Connect signals
    connect(actionNew, &QAction::triggered, this, &MainWindow::newFile);
    connect(actionOpen, &QAction::triggered, this, &MainWindow::openFile);
    connect(actionSave, &QAction::triggered, this, &MainWindow::saveFile);
    connect(actionSaveAs, &QAction::triggered, this, &MainWindow::saveFileAs);
    connect(actionExportPDF, &QAction::triggered, this, &MainWindow::exportToPDF);
    connect(actionInsertTable, &QAction::triggered, this, &MainWindow::insertTable);
    connect(actionInsertImage, &QAction::triggered, this, &MainWindow::insertImage);
    connect(actionClose, &QAction::triggered, this, &MainWindow::closeFile);
    connect(actionExit, &QAction::triggered, this, &MainWindow::exitApp);
    connect(actionBold, &QAction::triggered, this, &MainWindow::textBold);
    connect(actionItalic, &QAction::triggered, this, &MainWindow::textItalic);
    connect(actionUnderline, &QAction::triggered, this, &MainWindow::textUnderline);
    connect(actionTextDirectionLTR, &QAction::triggered, this, &MainWindow::setTextDirectionLTR);
    connect(actionTextDirectionRTL, &QAction::triggered, this, &MainWindow::setTextDirectionRTL);
    connect(actionAlignLeft, &QAction::triggered, this, &MainWindow::setAlignLeft);
    connect(actionAlignCenter, &QAction::triggered, this, &MainWindow::setAlignCenter);
    connect(actionAlignRight, &QAction::triggered, this, &MainWindow::setAlignRight);
    connect(bulletedListButton, &QToolButton::clicked, this, &MainWindow::textBulletedList);
    connect(numberedListButton, &QToolButton::clicked, this, &MainWindow::textNumberedList);
    connect(actionSetStartValue, &QAction::triggered, this, &MainWindow::textNumberedListWithStart);
    connect(fontSizeCombo, &QComboBox::currentTextChanged, this, &MainWindow::fontSizeChanged);
    connect(zoomCombo, &QComboBox::currentTextChanged, this, &MainWindow::zoomChanged);
    connect(textEdit->document()->documentLayout(), &QAbstractTextDocumentLayout::documentSizeChanged, this, &MainWindow::updatePageLayout);
    connect(actionIncreaseUIFontSize, &QAction::triggered, this, &MainWindow::increaseUIFontSize);
    connect(actionDecreaseUIFontSize, &QAction::triggered, this, &MainWindow::decreaseUIFontSize);
    connect(actionResetUIFontSize, &QAction::triggered, this, &MainWindow::resetUIFontSize);
    
    setWindowTitle("Super Editor");
    currentFile.clear();
    
    // Initialize page layout with default values
    updatePageLayout();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::newFile()
{
    if (textEdit->document()->isModified()) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Unsaved Changes",
                                     "The document has been modified. Save changes?",
                                     QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            saveFile();
        } else if (reply == QMessageBox::Cancel) {
            return;
        }
    }
    textEdit->clear();
    currentFile.clear();
    setWindowTitle("Super Editor - Untitled");
}

void MainWindow::closeFile()
{
    if (textEdit->document()->isModified()) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Unsaved Changes",
                                     "The document has been modified. Save changes?",
                                     QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            saveFile();
        } else if (reply == QMessageBox::Cancel) {
            return;
        }
    }
    textEdit->clear();
    currentFile.clear();
    setWindowTitle("Super Editor");
}

void MainWindow::exitApp()
{
    if (textEdit->document()->isModified()) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this, "Unsaved Changes",
                                     "The document has been modified. Save changes before exiting?",
                                     QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            saveFile();
        } else if (reply == QMessageBox::Cancel) {
            return;
        }
    }
    QApplication::quit();
}

void MainWindow::loadFile(const QString &filePath)
{
    QString fileName = filePath;
    
    // Convert relative path to absolute if needed
    QFileInfo fileInfo(fileName);
    if (fileInfo.isRelative()) {
        fileName = fileInfo.absoluteFilePath();
    }
    
    // Check if file exists
    if (!QFile::exists(fileName)) {
        QMessageBox::critical(this, "Error", "File does not exist: " + fileName);
        return;
    }
    
    // Save the directory for future use
    lastDirectory = fileInfo.absolutePath();
    QSettings settings("SuperEditor", "Settings");
    settings.setValue("lastDirectory", lastDirectory);
    
    if (fileName.endsWith(".txt", Qt::CaseInsensitive)) {
        // Handle plain text files
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            QMessageBox::critical(this, "Error", "Could not open file for reading");
            return;
        }
        
        QByteArray data = file.readAll();
        file.close();
        
        QString content = QString::fromUtf8(data);
        textEdit->setPlainText(content);
        currentFile = fileName;
        setWindowTitle("Super Editor - " + QFileInfo(fileName).fileName());
        return;
    }
    
    if (fileName.endsWith(".odt", Qt::CaseInsensitive)) {
        // Check if pandoc is installed
        QProcess checkPandoc;
        checkPandoc.start("pandoc", QStringList() << "--version");
        checkPandoc.waitForFinished();
        
        if (checkPandoc.exitCode() != 0) {
            QMessageBox::warning(this, "Pandoc Not Installed",
                               "To open and read ODT files, Pandoc must be installed on your system.\n\n"
                               "Pandoc is a lightweight, high-quality document converter required to parse ODT documents.\n\n"
                               "How to install:\n"
                               "- On Debian/Ubuntu/Mint: run 'sudo apt install pandoc'\n"
                               "- On Fedora/RHEL: run 'sudo dnf install pandoc'\n"
                               "- On macOS: run 'brew install pandoc'\n"
                               "- On Windows: download from pandoc.org\n\n"
                               "For now, please load HTML files or install Pandoc.");
            return;
        }
        
        // Convert ODT to HTML using Pandoc
        QProcess pandoc;
        QTemporaryFile tempHtml;
        tempHtml.setFileTemplate(QDir::tempPath() + "/super_editor_XXXXXX.html");
        if (!tempHtml.open()) {
            QMessageBox::critical(this, "Error", "Could not create temporary file");
            return;
        }
        QString tempHtmlPath = tempHtml.fileName();
        tempHtml.close();
        
        // Convert
        QStringList args;
        args << fileName;
        args << "-o" << tempHtmlPath;
        args << "-t" << "html";
        
        pandoc.start("pandoc", args);
        pandoc.waitForFinished(30000); // 30 second timeout
        
        if (pandoc.exitCode() != 0) {
            QString errorOutput = pandoc.readAllStandardError();
            QMessageBox::critical(this, "Conversion Error", 
                                 "Failed to convert ODT file to HTML.\n\n"
                                 "The ODT file may be corrupted or in an unsupported format.\n\n"
                                 "Error: " + errorOutput);
            return;
        }
        
        // Read the converted HTML
        QFile htmlFile(tempHtmlPath);
        if (!htmlFile.open(QIODevice::ReadOnly)) {
            QMessageBox::critical(this, "Error", "Could not read converted file");
            return;
        }
        
        QString content = QString::fromUtf8(htmlFile.readAll());
        htmlFile.close();
        
        if (content.isEmpty()) {
            QMessageBox::critical(this, "Error", "Converted file is empty");
            return;
        }
        
        textEdit->setHtml(content);
        currentFile = fileName;
        setWindowTitle("Super Editor - " + QFileInfo(fileName).fileName());
        return;
    }
    
    // Handle HTML files
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, "Error", "Could not open file for reading");
        return;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QString content = QString::fromUtf8(data);
    textEdit->setHtml(content);
    currentFile = fileName;
    setWindowTitle("Super Editor - " + QFileInfo(fileName).fileName());
}

void MainWindow::openFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Open File", lastDirectory, 
                                                   "ODT Files (*.odt);;HTML Files (*.html);;Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) {
        return;
    }
    
    loadFile(fileName);
}

void MainWindow::saveFile()
{
    if (currentFile.isEmpty()) {
        saveFileAs();
        return;
    }
    
    if (currentFile.endsWith(".odt", Qt::CaseInsensitive)) {
        // Check if pandoc is installed to do standard conversion
        QProcess checkPandoc;
        checkPandoc.start("pandoc", QStringList() << "--version");
        checkPandoc.waitForFinished();
        
        if (checkPandoc.exitCode() != 0) {
            QMessageBox::warning(this, "Pandoc Not Installed",
                               "To save ODT files with standard formatting, Pandoc must be installed on your system.\n\n"
                               "Saving without Pandoc can cause compatibility issues and prevent the file from being opened later.\n\n"
                               "How to install:\n"
                               "- On Debian/Ubuntu/Mint: run 'sudo apt install pandoc'\n"
                               "- On Fedora/RHEL: run 'sudo dnf install pandoc'\n"
                               "- On macOS: run 'brew install pandoc'\n"
                               "- On Windows: download from pandoc.org\n\n"
                               "For now, please save as HTML or install Pandoc.");
            return;
        }
        
        // Write to temp HTML first
        QTemporaryFile tempHtml;
        tempHtml.setFileTemplate(QDir::tempPath() + "/super_editor_XXXXXX.html");
        if (!tempHtml.open()) {
            QMessageBox::critical(this, "Error", "Could not create temporary file");
            return;
        }
        QString tempHtmlPath = tempHtml.fileName();
        QString html = textEdit->toHtml();
        tempHtml.write(html.toUtf8());
        tempHtml.close();
        
        // Convert HTML to ODT with Pandoc
        QProcess pandoc;
        QStringList args;
        args << tempHtmlPath << "-o" << currentFile;
        
        pandoc.start("pandoc", args);
        pandoc.waitForFinished(30000);
        
        if (pandoc.exitCode() != 0) {
            QString errorOutput = pandoc.readAllStandardError();
            QMessageBox::critical(this, "Save Error", 
                                 "Failed to convert document to standard ODT via Pandoc.\n\n"
                                 "Error: " + errorOutput);
            return;
        }
    } else if (currentFile.endsWith(".txt", Qt::CaseInsensitive)) {
        // Handle plain text files
        QFile file(currentFile);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::critical(this, "Error", "Could not save file");
            return;
        }
        QString text = textEdit->toPlainText();
        file.write(text.toUtf8());
        file.close();
    } else {
        QFile file(currentFile);
        if (!file.open(QIODevice::WriteOnly)) {
            QMessageBox::critical(this, "Error", "Could not save file");
            return;
        }
        QString html = textEdit->toHtml();
        file.write(html.toUtf8());
        file.close();
    }
    
    textEdit->document()->setModified(false);
    setWindowTitle("Super Editor - " + QFileInfo(currentFile).fileName());
}

void MainWindow::saveFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Save File", lastDirectory, 
                                                   "ODT Files (*.odt);;HTML Files (*.html);;Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) {
        return;
    }
    
    // Save the directory for future use
    QFileInfo fileInfo(fileName);
    lastDirectory = fileInfo.absolutePath();
    QSettings settings("SuperEditor", "Settings");
    settings.setValue("lastDirectory", lastDirectory);
    
    currentFile = fileName;
    saveFile();
}

void MainWindow::exportToPDF()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Export to PDF", lastDirectory, 
                                                   "PDF Files (*.pdf);;All Files (*)");
    if (fileName.isEmpty()) {
        return;
    }
    
    // Save the directory for future use
    QFileInfo fileInfo(fileName);
    lastDirectory = fileInfo.absolutePath();
    QSettings settings("SuperEditor", "Settings");
    settings.setValue("lastDirectory", lastDirectory);
    
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    
    // Save current zoom percentage
    int savedZoom = currentZoomPercentage;
    
    // Set to 100% for PDF export layout
    currentZoomPercentage = 100;
    updatePageLayout();
    
    textEdit->document()->print(&printer);
    
    // Restore preferred zoom
    currentZoomPercentage = savedZoom;
    updatePageLayout();
}

void MainWindow::insertImage()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Insert Image", lastDirectory,
                                                   "Images (*.png *.jpg *.jpeg);;PNG Files (*.png);;JPEG Files (*.jpg *.jpeg)");
    if (fileName.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(fileName);
    lastDirectory = fileInfo.absolutePath();
    QSettings settings("SuperEditor", "Settings");
    settings.setValue("lastDirectory", lastDirectory);

    QImage image(fileName);
    if (image.isNull()) {
        QMessageBox::warning(this, "Error", "Could not load the selected image.");
        return;
    }

    // Scale the image to fit within the page margins if it's too wide
    qreal maxWidth = textEdit->document()->pageSize().width() - 2 * textEdit->document()->documentMargin();
    if (maxWidth > 0 && image.width() > maxWidth) {
        image = image.scaledToWidth(qRound(maxWidth), Qt::SmoothTransformation);
    }

    QTextCursor cursor = textEdit->textCursor();
    cursor.insertImage(image);
    textEdit->setTextCursor(cursor);
}

void MainWindow::insertTable()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Insert Table");
    
    QFormLayout form(&dialog);
    
    QSpinBox *rowsSpinBox = new QSpinBox(&dialog);
    rowsSpinBox->setRange(1, 100);
    rowsSpinBox->setValue(3);
    form.addRow("Rows:", rowsSpinBox);
    
    QSpinBox *colsSpinBox = new QSpinBox(&dialog);
    colsSpinBox->setRange(1, 20);
    colsSpinBox->setValue(3);
    form.addRow("Columns:", colsSpinBox);
    
    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    form.addRow(&buttonBox);
    
    QObject::connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    
    if (dialog.exec() == QDialog::Accepted) {
        int rows = rowsSpinBox->value();
        int cols = colsSpinBox->value();
        QTextCursor cursor = textEdit->textCursor();
        QTextTableFormat tableFormat;
        tableFormat.setBorder(1);
        tableFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
        tableFormat.setBorderBrush(QBrush(Qt::black));
        tableFormat.setWidth(QTextLength(QTextLength::PercentageLength, 100));
        tableFormat.setCellSpacing(0);
        tableFormat.setCellPadding(4);
        tableFormat.setBorderCollapse(true);
        
        QTextTable *table = cursor.insertTable(rows, cols, tableFormat);
        if (table) {
            applyTableBorders(table);
            textEdit->setTextCursor(table->cellAt(0, 0).firstCursorPosition());
            textEdit->setFocus();
        }
    }
}

void MainWindow::applyTableBorders(QTextTable *table)
{
    if (!table) {
        return;
    }
    for (int r = 0; r < table->rows(); ++r) {
        for (int c = 0; c < table->columns(); ++c) {
            QTextTableCell cell = table->cellAt(r, c);
            QTextTableCellFormat cellFormat = cell.format().toTableCellFormat();
            cellFormat.setBorder(1);
            cellFormat.setBorderBrush(QBrush(Qt::black));
            cellFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
            cell.setFormat(cellFormat);
        }
    }
}

void MainWindow::textBulletedList()
{
    toggleList(QTextListFormat::ListDisc, 1);
}

void MainWindow::textNumberedList()
{
    toggleList(QTextListFormat::ListDecimal, 1);
}

void MainWindow::textNumberedListWithStart()
{
    bool ok;
    int startValue = QInputDialog::getInt(this, "Set Numbered List Start",
                                         "Start value:", 1, 1, 9999, 1, &ok);
    if (ok) {
        toggleList(QTextListFormat::ListDecimal, startValue);
    }
}

void MainWindow::toggleList(int style, int startValue)
{
    QTextCursor cursor = textEdit->textCursor();
    QTextList *list = cursor.currentList();
    
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
    bool isSameStart = (style != QTextListFormat::ListDecimal || list->format().start() == startValue);
#else
    bool isSameStart = true;
#endif

    if (list && list->format().style() == style && isSameStart) {
        // Toggle OFF: convert all selected blocks back to regular paragraphs
        cursor.beginEditBlock();
        QTextBlock startBlock = textEdit->document()->findBlock(cursor.selectionStart());
        QTextBlock endBlock = textEdit->document()->findBlock(cursor.selectionEnd());
        
        QTextBlock block = startBlock;
        while (block.isValid()) {
            QTextList *blockList = block.textList();
            if (blockList) {
                blockList->remove(block);
            }
            if (block == endBlock)
                break;
            block = block.next();
        }
        cursor.endEditBlock();
    } else {
        // Toggle ON / Change Style: format as requested list style
        cursor.beginEditBlock();
        QTextListFormat format;
        format.setStyle(static_cast<QTextListFormat::Style>(style));
        if (style == QTextListFormat::ListDecimal) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
            format.setStart(startValue);
#endif
            format.setNumberSuffix(QString(QChar(0x200E)) + ". ");
        }
        cursor.createList(format);
        cursor.endEditBlock();
    }
}

void MainWindow::setAlignLeft()
{
    QTextCursor cursor = textEdit->textCursor();
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setAlignment(Qt::AlignLeft);
    cursor.setBlockFormat(blockFormat);
    textEdit->setTextCursor(cursor);
    
    // Update button states
    actionAlignLeft->setChecked(true);
    actionAlignCenter->setChecked(false);
    actionAlignRight->setChecked(false);
}

void MainWindow::setAlignCenter()
{
    QTextCursor cursor = textEdit->textCursor();
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setAlignment(Qt::AlignCenter);
    cursor.setBlockFormat(blockFormat);
    textEdit->setTextCursor(cursor);
    
    // Update button states
    actionAlignLeft->setChecked(false);
    actionAlignCenter->setChecked(true);
    actionAlignRight->setChecked(false);
}

void MainWindow::setAlignRight()
{
    QTextCursor cursor = textEdit->textCursor();
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setAlignment(Qt::AlignRight);
    cursor.setBlockFormat(blockFormat);
    textEdit->setTextCursor(cursor);
    
    // Update button states
    actionAlignLeft->setChecked(false);
    actionAlignCenter->setChecked(false);
    actionAlignRight->setChecked(true);
}

void MainWindow::textBold()
{
    QTextCharFormat fmt;
    fmt.setFontWeight(actionBold->isChecked() ? QFont::Bold : QFont::Normal);
    mergeFormatOnWordOrSelection(fmt);
}

void MainWindow::textItalic()
{
    QTextCharFormat fmt;
    fmt.setFontItalic(actionItalic->isChecked());
    mergeFormatOnWordOrSelection(fmt);
}

void MainWindow::textUnderline()
{
    QTextCharFormat fmt;
    fmt.setFontUnderline(actionUnderline->isChecked());
    mergeFormatOnWordOrSelection(fmt);
}

void MainWindow::fontSizeChanged(const QString &size)
{
    baseFontSize = size.toInt();
    updatePageLayout();
    
    QTextCharFormat fmt;
    fmt.setFontPointSize(baseFontSize);
    mergeFormatOnWordOrSelection(fmt);
}

void MainWindow::mergeFormatOnWordOrSelection(const QTextCharFormat &format)
{
    QTextCursor cursor = textEdit->textCursor();
    if (!cursor.hasSelection()) {
        cursor.select(QTextCursor::WordUnderCursor);
    }
    cursor.mergeCharFormat(format);
    textEdit->setTextCursor(cursor);
}

void MainWindow::setTextDirectionLTR()
{
    QTextCursor cursor = textEdit->textCursor();
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setLayoutDirection(Qt::LeftToRight);
    cursor.setBlockFormat(blockFormat);
    textEdit->setTextCursor(cursor);
    
    // Update button states
    actionTextDirectionLTR->setChecked(true);
    actionTextDirectionRTL->setChecked(false);
}

void MainWindow::setTextDirectionRTL()
{
    QTextCursor cursor = textEdit->textCursor();
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setLayoutDirection(Qt::RightToLeft);
    cursor.setBlockFormat(blockFormat);
    textEdit->setTextCursor(cursor);
    
    // Update button states
    actionTextDirectionLTR->setChecked(false);
    actionTextDirectionRTL->setChecked(true);
}

void MainWindow::increaseUIFontSize()
{
    uiFontSize += 1;
    if (uiFontSize > 24) {
        uiFontSize = 24;
    }
    updateUIFont();
    saveUISettings();
}

void MainWindow::decreaseUIFontSize()
{
    uiFontSize -= 1;
    if (uiFontSize < 8) {
        uiFontSize = 8;
    }
    updateUIFont();
    saveUISettings();
}

void MainWindow::resetUIFontSize()
{
    uiFontSize = defaultUIFontSize;
    updateUIFont();
    saveUISettings();
}

void MainWindow::updateUIFont()
{
    QFont font = QApplication::font();
    font.setPointSize(uiFontSize);
    QApplication::setFont(font);
}

void MainWindow::saveUISettings()
{
    QSettings settings("SuperEditor", "Settings");
    settings.setValue("uiFontSize", uiFontSize);
}

void MainWindow::zoomChanged(const QString &text)
{
    QString t = text.trimmed();
    if (t == "Fit to Width") {
        int availableWidth = scrollArea->viewport()->width() - 40;
        qreal zoomFactor = availableWidth / 793.7;
        currentZoomPercentage = qBound(10, qRound(zoomFactor * 100.0), 500);
    } else if (t == "Fit to Height") {
        int availableHeight = scrollArea->viewport()->height() - 40;
        qreal zoomFactor = availableHeight / 1122.5;
        currentZoomPercentage = qBound(10, qRound(zoomFactor * 100.0), 500);
    } else {
        if (t.endsWith("%")) {
            t.chop(1);
        }
        bool ok;
        int val = t.toInt(&ok);
        if (ok) {
            currentZoomPercentage = qBound(10, val, 500);
        }
    }
    updatePageLayout();
}

void MainWindow::updatePageLayout()
{
    // Block signals during layout update to avoid recursion if layout changes trigger documentSizeChanged
    QSignalBlocker blocker(textEdit->document()->documentLayout());

    qreal zoomFactor = currentZoomPercentage / 100.0;
    int scaledWidth = qRound(793.7 * zoomFactor);
    int scaledHeight = qRound(1122.5 * zoomFactor);

    // Apply scaling to default fonts
    QFont font = textEdit->document()->defaultFont();
    font.setPointSizeF(baseFontSize * zoomFactor);
    textEdit->document()->setDefaultFont(font);
    
    // Scale widget font as well
    QFont widgetFont = textEdit->font();
    widgetFont.setPointSizeF(baseFontSize * zoomFactor);
    textEdit->setFont(widgetFont);

    // Set page size and margin
    textEdit->document()->setPageSize(QSizeF(scaledWidth, scaledHeight));
    textEdit->document()->setDocumentMargin(75.0 * zoomFactor); // 20mm in standard resolution

    // Get number of pages
    int pageCount = textEdit->document()->pageCount();
    if (pageCount < 1) pageCount = 1;

    // Set fixed width and set height to match the page count
    textEdit->setFixedWidth(scaledWidth);
    textEdit->setFixedHeight(pageCount * scaledHeight);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (zoomCombo) {
        QString zoomText = zoomCombo->currentText();
        if (zoomText == "Fit to Width" || zoomText == "Fit to Height") {
            zoomChanged(zoomText);
        }
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == textEdit && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->key() == Qt::Key_Tab && keyEvent->modifiers() == Qt::NoModifier) {
            QTextCursor cursor = textEdit->textCursor();
            QTextTable *table = cursor.currentTable();
            if (table) {
                QTextTableCell cell = table->cellAt(cursor);
                int currentRow = cell.row();
                int currentCol = cell.column();
                int nextRow = currentRow;
                int nextCol = currentCol + 1;
                if (nextCol >= table->columns()) {
                    nextCol = 0;
                    nextRow = currentRow + 1;
                }
                if (nextRow >= table->rows()) {
                    table->appendRows(1);
                    applyTableBorders(table);
                    nextRow = table->rows() - 1;
                    nextCol = 0;
                }
                textEdit->setTextCursor(table->cellAt(nextRow, nextCol).firstCursorPosition());
                return true;
            }
        }
    }
    return QMainWindow::eventFilter(obj, event);
}
