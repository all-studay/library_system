#include "ReaderHistoryDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

ReaderHistoryDialog::ReaderHistoryDialog(QWidget* parent)
    : QDialog(parent),
    readerIdEdit(new QLineEdit(this)),
    buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
        setWindowTitle("查询读者借阅历史");

        readerIdEdit->setPlaceholderText("请输入读者编号");
        readerIdEdit->setValidator(new QIntValidator(1, 999999999, this));

        auto* layout = new QFormLayout(this);
        layout->addRow("读者编号：", readerIdEdit);
        layout->addWidget(buttonBox);

        connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

}

int ReaderHistoryDialog::getReaderId() const {
    return readerIdEdit->text().toInt();
} 

void ReaderHistoryDialog::setReaderId(int id) {
    if (id > 0) {
        readerIdEdit->setText(QString::number(id));
    }
}