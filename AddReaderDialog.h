#ifndef ADDREADERDIALOG_H
#define ADDREADERDIALOG_H

#include <QDialog>
#include "Reader.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class AddReaderDialog : public QDialog{
    Q_OBJECT

public:
    explicit AddReaderDialog(QWidget* parent = nullptr);

    Reader getReader() const;

private:
    QLineEdit* idEdit;
    QLineEdit* nameEdit;
    QDialogButtonBox* buttonBox;
};

#endif

