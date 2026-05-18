#include "MainWindow.h"

#include "BaseConverter.h"
#include "ConverterResult.h"

#include <QFile>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

// =============================================================================
// MainWindow — ТВОЯ ЗАДАЧА: Qt UI(§14–15 ТЗ)
// =============================================================================
//
// setupUi:
// - Поля: input, p, q(QLineEdit)
// - Кнопка «Конвертировать» -> onConvert
// - QTextEdit или QLineEdit для output(длинный результат)
// - statusLabel_ для ошибок и сообщения об обрезке
// - Кнопки загрузки/сохранения файла
//
// onConvert:
// - Конвертация ТОЛЬКО по нажатию кнопки
// - QString -> std::string(toStdString / utf8)
// - ConverterResult r = BaseConverter::convert(input, p, q);
// - if (!r.ok_) showError; else showResult
//
// onLoadFile:
// - Формат файла (3 строки): p, q, input(§15)
// - Заполнить поля pEdit_, qEdit_, inputEdit_
//
// onSaveFile:
// - Записать output + при truncated — truncationMessage_
//
// Не используй float/double. Backend только через BaseConverter.

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("Universal Converter"));
    resize(720, 480);
    setupUi();
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* grid = new QGridLayout();
    inputEdit_ = new QLineEdit(central);
    pEdit_ = new QLineEdit(central);
    qEdit_ = new QLineEdit(central);

    grid->addWidget(new QLabel(QStringLiteral("Число (input):"), central), 0, 0);
    grid->addWidget(inputEdit_, 0, 1);
    grid->addWidget(new QLabel(QStringLiteral("Основание p:"), central), 1, 0);
    grid->addWidget(pEdit_, 1, 1);
    grid->addWidget(new QLabel(QStringLiteral("Основание q:"), central), 2, 0);
    grid->addWidget(qEdit_, 2, 1);
    layout->addLayout(grid);

    convertBtn_ = new QPushButton(QStringLiteral("Конвертировать"), central);
    loadBtn_ = new QPushButton(QStringLiteral("Загрузить из файла"), central);
    saveBtn_ = new QPushButton(QStringLiteral("Сохранить результат"), central);
    layout->addWidget(convertBtn_);
    layout->addWidget(loadBtn_);
    layout->addWidget(saveBtn_);

    outputEdit_ = new QTextEdit(central);
    outputEdit_->setReadOnly(true);
    layout->addWidget(new QLabel(QStringLiteral("Результат:"), central));
    layout->addWidget(outputEdit_);

    statusLabel_ = new QLabel(central);
    statusLabel_->setWordWrap(true);
    layout->addWidget(statusLabel_);

    setCentralWidget(central);

    connect(convertBtn_, &QPushButton::clicked, this, &MainWindow::onConvert);
    connect(loadBtn_, &QPushButton::clicked, this, &MainWindow::onLoadFile);
    connect(saveBtn_, &QPushButton::clicked, this, &MainWindow::onSaveFile);
}

void MainWindow::onConvert() {
    // TODO: вызов BaseConverter, showError / showResult
    showError(QStringLiteral("MainWindow::onConvert: не реализовано"));
}

void MainWindow::onLoadFile() {
    // TODO: QFileDialog, разбор 3 строк
    showError(QStringLiteral("MainWindow::onLoadFile: не реализовано"));
}

void MainWindow::onSaveFile() {
    // TODO: сохранить outputEdit_ + сообщение об обрезке
    showError(QStringLiteral("MainWindow::onSaveFile: не реализовано"));
}

void MainWindow::showError(const QString& message) {
    statusLabel_->setStyleSheet("color: red;");
    statusLabel_->setText(message);
    outputEdit_->clear();
}

void MainWindow::showResult(const QString& output, const QString& truncationMessage) {
    statusLabel_->setStyleSheet("");
    statusLabel_->setText(truncationMessage);
    outputEdit_->setPlainText(output);
}
