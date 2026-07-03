#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QAction>
#include <QComboBox>
#include <QScrollArea>
#include <QResizeEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();
    void exportToPDF();
    void closeFile();
    void exitApp();
    void textBold();
    void textItalic();
    void textUnderline();
    void fontSizeChanged(const QString &size);
    void increaseUIFontSize();
    void decreaseUIFontSize();
    void resetUIFontSize();
    void setTextDirectionLTR();
    void setTextDirectionRTL();
    void insertTable();
    void setAlignLeft();
    void setAlignCenter();
    void setAlignRight();
    void updatePageLayout();
    void zoomChanged(const QString &text);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void mergeFormatOnWordOrSelection(const QTextCharFormat &format);
    void updateUIFont();
    void saveUISettings();

private:
    Ui::MainWindow *ui;
    QTextEdit *textEdit;
    QAction *actionNew;
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionSaveAs;
    QAction *actionExportPDF;
    QAction *actionClose;
    QAction *actionExit;
    QAction *actionBold;
    QAction *actionItalic;
    QAction *actionUnderline;
    QAction *actionTextDirectionLTR;
    QAction *actionTextDirectionRTL;
    QAction *actionInsertTable;
    QAction *actionAlignLeft;
    QAction *actionAlignCenter;
    QAction *actionAlignRight;
    QAction *actionIncreaseUIFontSize;
    QAction *actionDecreaseUIFontSize;
    QAction *actionResetUIFontSize;
    QComboBox *fontSizeCombo;
    QScrollArea *scrollArea;
    QComboBox *zoomCombo;
    int baseFontSize;
    int currentZoomPercentage;
    QString currentFile;
    QString lastDirectory;
    int uiFontSize;
};
#endif // MAINWINDOW_H
