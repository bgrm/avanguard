#include "fieldClosedMarkable.h"
#include <QMouseEvent>

QString ClosedFieldMarkable::colorForMarkedCoin(bool coinCertain)
{
    return coinCertain ? "black" : "red";
}

QString ClosedFieldMarkable::tooltipTextForMarkedCoin(bool coinCertain)
{
    return coinCertain ? "This coin is marked correctly." : "The coin here is not certain.";
}

ClosedFieldMarkable::ClosedFieldMarkable(bool coinMarked, bool coinCertain, bool fieldSafe, QWidget* parent)
    : ClosedField(parent)
    , coinCertain(coinCertain)
    , tooltipText(tooltipTextForMarkedCoin(coinCertain))
{
    addStyle("color", colorForMarkedCoin(coinCertain));
    addStyle("font", "bold");

    if (coinMarked)
    {
        remark();
        markModified = false;
    }

    if (fieldSafe)
        makeSafe();
}

void ClosedFieldMarkable::remark()
{
    marked ^= true;
    setText(marked ? COIN_SIGN : "");
    setToolTip(marked ? tooltipText : "");
    emit coinsNumberChanged(marked ? -1 : 1);
    markModified ^= true;
}

bool ClosedFieldMarkable::isMarked()
{
    return marked;
}

bool ClosedFieldMarkable::isMarkModified()
{
    return markModified;
}

bool ClosedFieldMarkable::isCoinCertain()
{
    return coinCertain;
}

void ClosedFieldMarkable::mousePressEvent(QMouseEvent* event)
{
    event->accept();
}

void ClosedFieldMarkable::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::RightButton)
        remark();
    event->accept();
}
