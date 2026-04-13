#ifndef BOOKHISTORY_H
#define BOOKHISTORY_H

#include <QDialog>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class BookHistoryDialog : public QDialog {
    Q_OBJECT

public:
    explicit BookHistoryDialog(QWidget* parent = nullptr);

    int getBookId() const;
    void setBookId(int id);

private:
    QLineEdit* bookIdEdit;
    QDialogButtonBox* buttonBox;
};

#endif


