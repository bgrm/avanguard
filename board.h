#pragma once

#include "coorIterator.hpp"

#include <vector>

class Board : public CoordinateIterable
{
public:
	using Field = int;
    using Table = std::vector <std::vector <Field> >;

    Board(int k, int n, int m, const Table& T = {});
    Board(int coins, Table&& table);

    int height() const;
    int width() const;
    int totalCoinsCount() const;
    int markedCoinsCount() const;
    
    bool isOpened(int i, int j)	const;
    bool isClosed(int i, int j)	const;
    bool isMarkedCoin(int i, int j)	const;
    int coinsAround(int i, int j) const;

    void print() const;
    void markSafe(int i, int j);

    static constexpr Field OPEN_FIELD_EMPTY = 0;
    static constexpr Field CLOSED_FIELD_UNMARKED = -1;
    static constexpr Field CLOSED_FIELD_MARKED = -2;
    static constexpr Field CLOSED_FIELD_SAFE = -3;

    friend class ParsersTest;

private:
    const int coins = 0;
	Table T;
};
