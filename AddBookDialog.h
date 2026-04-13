#ifndef ADDBOOKDIALOG_H
#define ADDBOOKDIALOG_H

#include <QDialog>
#include "Book.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class AddBookDialog : public QDialog{
    Q_OBJECT

public:
    explicit AddBookDialog(QWidget* parent = nullptr);

    Book getBook() const;

private:
    QLineEdit* idEdit;
    QLineEdit* titleEdit;
    QLineEdit* authorEdit;
    QLineEdit* categoryEdit;
    QDialogButtonBox* buttonBox;
};

#endif