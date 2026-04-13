#include "EditReaderDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>

EditReaderDialog::EditReaderDialog(QWidget* parent)
    : QDialog(parent),
      nameEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("修改读者信息");

    nameEdit->setPlaceholderText("请输入读者姓名");

    auto* layout = new QFormLayout(this);
    layout->addRow("读者姓名：", nameEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void EditReaderDialog::setReaderData(const Reader& reader) {
    nameEdit->setText(QString::fromStdString(reader.getName()));
}

Reader EditReaderDialog::getReaderData() const {
    std::string name = nameEdit->text().toStdString();
    return Reader(0, name);
}