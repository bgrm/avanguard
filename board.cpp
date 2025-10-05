#include "board.h"

#include <algorithm>
#include <cassert>

Board::Board(int k, int n, int m, const Table& T)
    : coins(k), T(T)
{
    assert(T.size() == n);
    assert(T.front().size() == m);
}

Board::Board(int coins, Table&& table)
    : coins(coins)
    , T(std::move(table))
{}

int Board::height() const
{
    return T.size();
}

int Board::width() const
{
    return T.front().size();
}

int Board::totalCoinsCount() const
{
    return coins;
}

int Board::markedCoinsCount() const
{
    return std::ranges::count_if(coordinates(), [&](auto coors) {
        return isMarkedCoin(coors.first, coors.second);
    });
}

bool Board::isOpened(int i, int j)	const
{
    return T[i][j] >= 0;
}

bool Board::isClosed(int i, int j)	const
{
    return not isOpened(i, j);
}

bool Board::isMarkedCoin(int i, int j)	const
{
    return T[i][j] == CLOSED_FIELD_MARKED;
}

int Board::coinsAround(int i, int j)	const
{
    return std::max(T[i][j], 0);
}

void Board::markSafe(int i, int j)
{
    T[i][j] = CLOSED_FIELD_SAFE;
}

