#pragma once

#include <QPushButton>

class Field : public QPushButton
{
    Q_OBJECT

public:
    Field(QWidget* parent = nullptr);

    void addStyle(const QString& key, const QString& val);

    static const int FIELD_SIZE = 30;
};

class ClosedField : public Field
{
    Q_OBJECT

public:
    ClosedField(QWidget* parent = nullptr);

    void makeSafe();

protected:
    static const QString COIN_SIGN;
};

