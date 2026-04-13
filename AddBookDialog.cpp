#include "AddBookDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QIntValidator>
#include <QLineEdit>

AddBookDialog::AddBookDialog(QWidget* parent)
    : QDialog(parent),
      idEdit(new QLineEdit(this)),
      titleEdit(new QLineEdit(this)),
      authorEdit(new QLineEdit(this)),
      categoryEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    
    setWindowTitle("添加图书");

    idEdit->setPlaceholderText("请输入图书编号");
    idEdit->setValidator(new QIntValidator(1, 999999999, this));

    titleEdit->setPlaceholderText("请输入书名");
    authorEdit->setPlaceholderText("请输入作者");
    categoryEdit->setPlaceholderText("请输入分类");

    auto* layout = new QFormLayout(this);
    layout->addRow("图书编号：", idEdit);
    layout->addRow("书名：", titleEdit);
    layout->addRow("作者：", authorEdit);
    layout->addRow("分类：", categoryEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);


    
}

Book AddBookDialog::getBook() const {
    int id = idEdit->text().toInt();
    std::string title = titleEdit->text().toStdString();
    std::string author = authorEdit->text().toStdString();
    std::string category = categoryEdit->text().toStdString();

    return Book(id, title, author, category, false, -1);

}