#include "MainWindow.h"

#include "BaseConverter.h"
#include "ConverterResult.h"

#include <QFile>
#include <QFileDialog>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QTextStream>
#include <QVBoxLayout>
#include <QWidget>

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
    const std::string input = inputEdit_->text().toStdString();
    const std::string pText = pEdit_->text().toStdString();
    const std::string qText = qEdit_->text().toStdString();

    ConverterResult result = BaseConverter::convert(input, pText, qText);
    if (!result.ok_) {
        showError(QString::fromStdString(result.errorMessage_));
        return;
    }

    showResult(QString::fromStdString(result.output_), QString::fromStdString(result.truncationMessage_));
}

void MainWindow::onLoadFile() {
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    QStringLiteral("Открыть входной файл"),
                                                    QString(),
                                                    QStringLiteral("Text files (*.txt);;All files (*.*)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        showError(QStringLiteral("Ошибка: не удалось открыть файл для чтения."));
        return;
    }

    QTextStream in(&file);
    QString p = in.readLine();
    QString q = in.readLine();
    QString input = in.readLine();

    if (p.isNull() || q.isNull() || input.isNull()) {
        showError(QStringLiteral("Ошибка: файл должен содержать 3 строки: p, q, input."));
        return;
    }

    pEdit_->setText(p.trimmed());
    qEdit_->setText(q.trimmed());
    inputEdit_->setText(input.trimmed());

    statusLabel_->setStyleSheet(QString());
    statusLabel_->setText(QStringLiteral("Данные загружены из файла."));
}

void MainWindow::onSaveFile() {
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    QStringLiteral("Сохранить результат"),
                                                    QString(),
                                                    QStringLiteral("Text files (*.txt);;All files (*.*)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        showError(QStringLiteral("Ошибка: не удалось открыть файл для записи."));
        return;
    }

    QTextStream out(&file);
    out << outputEdit_->toPlainText() << '\n';
    if (!statusLabel_->text().trimmed().isEmpty()) {
        out << statusLabel_->text().trimmed() << '\n';
    }

    statusLabel_->setStyleSheet(QString());
    statusLabel_->setText(QStringLiteral("Результат сохранён в файл."));
}

void MainWindow::showError(const QString& message) {
    statusLabel_->setStyleSheet("color: red;");
    statusLabel_->setText(message);
    outputEdit_->clear();
}

void MainWindow::showResult(const QString& output, const QString& truncationMessage) {
    statusLabel_->setStyleSheet(QString());
    statusLabel_->setText(truncationMessage);
    outputEdit_->setPlainText(output);
}
