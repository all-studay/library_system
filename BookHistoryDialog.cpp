#include "BookHistoryDialog.h"


#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

BookHistoryDialog::BookHistoryDialog(QWidget* parent)
    : QDialog(parent),
      bookIdEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("查询图书借阅历史");
    
    bookIdEdit->setPlaceholderText("请输入图书编号");
    bookIdEdit->setValidator(new QIntValidator(1, 999999999, this));

    auto* layout = new QFormLayout(this);
    layout->addRow("图书编号：", bookIdEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);


}

int BookHistoryDialog::getBookId() const {
    return bookIdEdit->text().toInt();
}

void BookHistoryDialog::setBookId(int id) {
    if (id > 0) {
        bookIdEdit->setText(QString::number(id));
    }
}