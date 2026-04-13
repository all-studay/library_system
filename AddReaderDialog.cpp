#include "AddReaderDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

AddReaderDialog::AddReaderDialog(QWidget* parent)
    : QDialog(parent),
      idEdit(new QLineEdit(this)),
      nameEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("添加读者");

    idEdit->setPlaceholderText("请输入读者编号");
    idEdit->setValidator(new QIntValidator(1, 999999999, this));

    nameEdit->setPlaceholderText("请输入读者姓名");

    auto* layout = new QFormLayout(this);
    layout->addRow("读者编号：", idEdit);
    layout->addRow("读者姓名：", nameEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

Reader AddReaderDialog::getReader() const {
    int id = idEdit->text().toInt();
    std::string name = nameEdit->text().toStdString();

    return Reader(id, name);
}