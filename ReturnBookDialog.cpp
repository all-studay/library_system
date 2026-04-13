#include "ReturnBookDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

ReturnBookDialog::ReturnBookDialog(QWidget* parent)
    : QDialog(parent),
      bookIdEdit(new QLineEdit(this)),
      readerIdEdit(new QLineEdit(this)),
      returnDateEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("还书");

    bookIdEdit->setPlaceholderText("请输入图书编号");
    bookIdEdit->setValidator(new QIntValidator(1, 999999999, this));

    readerIdEdit->setPlaceholderText("请输入读者编号");
    readerIdEdit->setValidator(new QIntValidator(1, 999999999, this));

    returnDateEdit->setPlaceholderText("请输入归还日期，如 2026-04-09");

    auto* layout = new QFormLayout(this);
    layout->addRow("图书编号：", bookIdEdit);
    layout->addRow("读者编号：", readerIdEdit);
    layout->addRow("归还日期：", returnDateEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

int ReturnBookDialog::getBookId() const {
    return bookIdEdit->text().toInt();
}

int ReturnBookDialog::getReaderId() const {
    return readerIdEdit->text().toInt();
}

std::string ReturnBookDialog::getReturnDate() const {
    return returnDateEdit->text().toStdString();
}

void ReturnBookDialog::setBookId(int id) {
    if (id > 0) {
        bookIdEdit->setText(QString::number(id));

    }
}

void ReturnBookDialog::setReaderId(int id) {
    if (id > 0) {
        readerIdEdit->setText(QString::number(id));
    }
}
