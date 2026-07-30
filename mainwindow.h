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

class QTextTable;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void loadFile(const QString &filePath);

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
    void insertImage();
    void setAlignLeft();
    void setAlignCenter();
    void setAlignRight();
    void textBulletedList();
    void textNumberedList();
    void textNumberedListWithStart();
    void updatePageLayout();
    void zoomChanged(const QString &text);

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    void mergeFormatOnWordOrSelection(const QTextCharFormat &format);
    void updateUIFont();
    void saveUISettings();
    void applyTableBorders(QTextTable *table);
    void toggleList(int style, int startValue);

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
    QAction *actionInsertImage;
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
    int defaultUIFontSize;
};
#endif // MAINWINDOW_H
