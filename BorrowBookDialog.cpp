#include "BorrowBookDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

BorrowBookDialog::BorrowBookDialog(QWidget* parent)
    : QDialog(parent),
      bookIdEdit(new QLineEdit(this)),
      readerIdEdit(new QLineEdit(this)),
      borrowDateEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("借书");

    bookIdEdit->setPlaceholderText("请输入图书编号");
    bookIdEdit->setValidator(new QIntValidator(1, 999999999, this));

    readerIdEdit->setPlaceholderText("请输入读者编号");
    readerIdEdit->setValidator(new QIntValidator(1, 999999999, this));

    borrowDateEdit->setPlaceholderText("请输入借阅日期，如 2026-04-09");

    auto* layout = new QFormLayout(this);
    layout->addRow("图书编号：", bookIdEdit);
    layout->addRow("读者编号：", readerIdEdit);
    layout->addRow("借阅日期：", borrowDateEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

int BorrowBookDialog::getBookId() const {
    return bookIdEdit->text().toInt();
}

int BorrowBookDialog::getReaderId() const {
    return readerIdEdit->text().toInt();
}

std::string BorrowBookDialog::getBorrowDate() const {
    return borrowDateEdit->text().toStdString();
}

void BorrowBookDialog::setBookId(int id) {
    if (id > 0) {
        bookIdEdit->setText(QString::number(id));
    }
}

void BorrowBookDialog::setReaderId(int id) {
    if (id > 0) {
        readerIdEdit->setText(QString::number(id));
    }
}