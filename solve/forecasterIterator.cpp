#include "forecasterIterator.h"
#include "diagnoser.h"

Forecaster::iterator::iterator(const Forecaster& fc)
    : board(fc.diagnoser.getBoard())
    , diagnoser(fc.diagnoser)
    , lockedPbb(fc.lockedPbb)
    , forecIterator(fc.forecastables.begin())
{}

void Forecaster::iterator::nextField()
{
    if (++j == board.width())
    {
        j = 0;
        ++i;
    }
}

int Forecaster::iterator::operator++(int)
{
    while (board.isOpened(i, j))
        nextField();

    int pbb = 0;

    if (diagnoser.isCertainCoin(i, j))
        pbb = 100;
    else if (diagnoser.isClosedLocked(i, j))
        pbb = lockedPbb;
    else
        pbb = (*forecIterator++).pbb;

    nextField();
    return pbb;
}

bool Forecaster::iterator::operator()()
{
    return i < board.height();
}