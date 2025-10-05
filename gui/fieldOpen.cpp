#include "fieldOpen.h"

const QMap <int, QString> OpenField::DIGIT_TO_COLOR  = {
    {1, "navy"},
    {2, "green"},
    {3, "red"},
    {4, "plum"},
    {5, "brown"},
    {6, "turquoise"},
    {7, "black"},
    {8, "grey"}
};

OpenField::OpenField(int digit, QWidget* parent)
    : Field(parent)
{
    addStyle("color", DIGIT_TO_COLOR[digit]);

    setEnabled(false);
    setDown(true);
    if (digit > 0)
        setText(QString::number(digit));
}