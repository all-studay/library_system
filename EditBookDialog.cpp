#include "EditBookDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>

EditBookDialog::EditBookDialog(QWidget* parent)
    : QDialog(parent),
      titleEdit(new QLineEdit(this)),
      authorEdit(new QLineEdit(this)),
      categoryEdit(new QLineEdit(this)),
      buttonBox(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this)) {
    setWindowTitle("修改图书信息");

    titleEdit->setPlaceholderText("请输入书名");
    authorEdit->setPlaceholderText("请输入作者");
    categoryEdit->setPlaceholderText("请输入分类");

    auto* layout = new QFormLayout(this);
    layout->addRow("书名：", titleEdit);
    layout->addRow("作者：", authorEdit);
    layout->addRow("分类：", categoryEdit);
    layout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void EditBookDialog::setBookData(const Book& book) {
    titleEdit->setText(QString::fromStdString(book.getTitle()));
    authorEdit->setText(QString::fromStdString(book.getAuthor()));
    categoryEdit->setText(QString::fromStdString(book.getCategory()));
}

Book EditBookDialog::getBookData() const {
    std::string title = titleEdit->text().toStdString();
    std::string author = authorEdit->text().toStdString();
    std::string category = categoryEdit->text().toStdString();

    return Book(0, title, author, category, false, -1);
}