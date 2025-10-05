#pragma once

#include "basicFields.h"

#include <QString>

class ClosedFieldMarkable : public ClosedField
{
    Q_OBJECT
    static QString colorForMarkedCoin(bool coinCertain);
    static QString tooltipTextForMarkedCoin(bool coinCertain);

public:
    ClosedFieldMarkable(bool coinMarked, bool coinCertain, bool fieldSafe, QWidget* parent = nullptr);

    void remark();
    bool isMarked();
    bool isMarkModified();
    bool isCoinCertain();

private:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

signals:
    void coinsNumberChanged(int);

private:
    bool marked = false;
    bool markModified = false;
    bool coinCertain = false;
    QString tooltipText;
};
