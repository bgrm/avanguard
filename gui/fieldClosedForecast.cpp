#include "fieldClosedForecast.h"

const QMap <int, QString> ClosedFieldWithForecast::PBB_TO_COLOR  = {
    {20, "lime"},
    {40, "yellow"},
    {60, "orange"},
    {80, "darkOrange"},
    {100, "red"},
    {101, "black"}
};

QString ClosedFieldWithForecast::colorForPbb(int p)
{
    return *PBB_TO_COLOR.upperBound(p);
}

QString ClosedFieldWithForecast::fontForPbb(int p)
{
    return p == 100 ? "bold" : "italic 9px";
}

ClosedFieldWithForecast::ClosedFieldWithForecast(int p, bool greyout, QWidget* parent)
    : ClosedField(parent)
    , p(p)
    , greyout(greyout)
{
    addStyle("color", getTextColor());
    addStyle("font", fontForPbb(p));
    setText(getFieldText());
//    setEnabled(false);
}


QString ClosedFieldWithForecast::getFieldText()
{
    if (p == 100)
        return COIN_SIGN;
    if (p >= 10)
        return QString::number(p);
    return "0" + QString::number(p);
}

QString ClosedFieldWithForecast::getTextColor()
{
    return greyout ? "grey" : colorForPbb(p);
}
