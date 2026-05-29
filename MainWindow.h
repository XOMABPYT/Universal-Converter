#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qt_arm_yield_fix.h"
#include <QMainWindow>
#include <QString>

class QLineEdit;
class QPushButton;
class QLabel;
class QTextEdit;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onConvert();
    void onLoadFile();
    void onSaveFile();

private:
    void setupUi();
    void showError(const QString& message);
    void showResult(const QString& output, const QString& truncationMessage);

    QLineEdit* inputEdit_ = nullptr;
    QLineEdit* pEdit_ = nullptr;
    QLineEdit* qEdit_ = nullptr;
    QTextEdit* outputEdit_ = nullptr;
    QLabel* statusLabel_ = nullptr;

    QPushButton* convertBtn_ = nullptr;
    QPushButton* loadBtn_ = nullptr;
    QPushButton* saveBtn_ = nullptr;
};

#endif
