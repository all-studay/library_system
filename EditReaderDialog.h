#ifndef EDITREADERDIALOG_H
#define EDITREADERDIALOG_H

#include <QDialog>
#include "Reader.h"

QT_BEGIN_NAMESPACE
class QLineEdit;
class QDialogButtonBox;
QT_END_NAMESPACE

class EditReaderDialog : public QDialog {
    Q_OBJECT

public:
    explicit EditReaderDialog(QWidget* parent = nullptr);

    void setReaderData(const Reader& reader);
    Reader getReaderData() const;

private:
    QLineEdit* nameEdit;
    QDialogButtonBox* buttonBox;
};

#endif