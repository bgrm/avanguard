#pragma once

#include "basicFields.h"

#include <QMap>
#include <QString>

class OpenField : public Field
{
    Q_OBJECT
    static const QMap <int, QString> DIGIT_TO_COLOR;

public:
    OpenField(int digit, QWidget* parent = nullptr);
};
