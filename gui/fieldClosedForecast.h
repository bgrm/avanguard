#pragma once

#include "basicFields.h"

#include <QMap>
#include <QString>

class ClosedFieldWithForecast : public ClosedField
{
    Q_OBJECT
    static const QMap <int, QString> PBB_TO_COLOR;
    static QString colorForPbb(int p);
    static QString fontForPbb(int p);

public:
    ClosedFieldWithForecast(int p, bool greyout = false, QWidget* parent = nullptr);

    QString getFieldText();
    QString getTextColor();

    int p = 0;
    bool greyout = false;
};
