#ifndef EDITBOOKDIALOG_H
#define EDITBOOKDIALOG_H

#include <QDialog>
#include "Book.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class EditBookDialog : public QDialog {
    Q_OBJECT

public:
    explicit EditBookDialog(QWidget* parent = nullptr);

    void setBookData(const Book& book);
    Book getBookData() const;

private:
    QLineEdit* titleEdit;
    QLineEdit* authorEdit;
    QLineEdit* categoryEdit;
    QDialogButtonBox* buttonBox;
};

#endif