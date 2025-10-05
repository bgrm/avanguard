#pragma once

#include "ui_patherrordialog.h"

#include <QDialog>

namespace Ui
{
    class pathErrorDialog;
}

class PathErrorDialog : public QDialog
{
    Q_OBJECT

public:
    PathErrorDialog(const QString& msg, QWidget* parent = nullptr);

private:
    Ui::pathErrorDialog* ui;
};
