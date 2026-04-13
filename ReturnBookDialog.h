#ifndef RETURNBOOKDIALOG_H
#define RETURNBOOKDIALOG_H

#include <QDialog>
#include <string>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class ReturnBookDialog : public QDialog {
    Q_OBJECT

public:
    explicit ReturnBookDialog(QWidget* parent = nullptr);

    int getBookId() const;
    int getReaderId() const;
    std::string getReturnDate() const;

    void setBookId(int id);
    void setReaderId(int id);

private:
    QLineEdit* bookIdEdit;
    QLineEdit* readerIdEdit;
    QLineEdit* returnDateEdit;
    QDialogButtonBox* buttonBox;
};

#endif