#include "patherrordialog.h"
#include "ui_patherrordialog.h"

PathErrorDialog::PathErrorDialog(const QString& msg, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::pathErrorDialog)
{
    ui->setupUi(this);
    ui->label->setText(msg);
}
