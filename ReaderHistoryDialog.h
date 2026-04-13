#ifndef READERHISTORYDIALOG_H
#define READERHISTORYDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class ReaderHistoryDialog : public QDialog{
    Q_OBJECT
public:
    ReaderHistoryDialog(QWidget* parent=nullptr);

    int getReaderId() const;
    void setReaderId(int id);

private:
    QLineEdit* readerIdEdit;
    QDialogButtonBox* buttonBox;
};

#endif