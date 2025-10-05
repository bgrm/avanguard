#include "basicFields.h"

Field::Field(QWidget* parent)
    : QPushButton(parent)
{
    setFixedSize(QSize(FIELD_SIZE, FIELD_SIZE));
    setFocusPolicy(Qt::NoFocus);
}

void Field::addStyle(const QString& key, const QString& val)
{
    QString current = styleSheet();
    setStyleSheet(QString("%0 %1: %2;").arg(current, key, val));
}


const QString ClosedField::COIN_SIGN = "#";

ClosedField::ClosedField(QWidget* parent)
    : Field(parent)
{}

void ClosedField::makeSafe()
{
    addStyle("background-color", "yellow");
}
