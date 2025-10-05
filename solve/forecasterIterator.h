#include "forecaster.h"

struct Forecaster::iterator
{
    iterator(const Forecaster& f);
    int operator++(int);
    bool operator()();

private:
    void nextField();

    const Board& board;
    const Diagnoser& diagnoser;
    int lockedPbb;
    int i = 0;
    int j = 0;
    decltype(forecastables) :: const_iterator forecIterator;
};