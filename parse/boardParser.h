#pragma once

#include "tableParser.h"
#include "counterParser.h"

class BoardParser : public ImageParser
{
    bool isTableCorner(const Vector& p) const;

    Vector getTableCorner() const;
    Vector getCounterCornerFromTableCorner(Vector p) const;
    Board::Table getTable(const Vector& TableCorner, std::pair <int, int> size) const;
    Image getTableSubimage(Vector TableCorner) const;

    void cropFrames(Vector& corner, Vector& diameter, std::array <Color, 4> frames) const;

    int getCoins(const Vector& tableCorner, const Board::Table& table, int coins) const;
    int getCoinsMarked(const Board::Table& T) const;
    int getCoinsLeft(const Vector& counterCorner) const;

public:

    BoardParser(Image&& image);
    Board parseBoard(std::pair <int, int> size = {0, 0}, int coins = 0) const;
};
