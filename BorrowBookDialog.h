#ifndef BORROWBOOKDIALOG_H
#define BORROWBOOKDIALOG_H

#include <QDialog>
#include <string>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class BorrowBookDialog : public QDialog {
    Q_OBJECT

public:
    explicit BorrowBookDialog(QWidget* parent = nullptr);

    int getBookId() const;
    int getReaderId() const;
    std::string getBorrowDate() const;

    void setBookId(int id);
    void setReaderId(int id);

private:
    QLineEdit* bookIdEdit;
    QLineEdit* readerIdEdit;
    QLineEdit* borrowDateEdit;
    QDialogButtonBox* buttonBox;
};

#endif