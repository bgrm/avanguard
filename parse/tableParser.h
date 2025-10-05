#pragma once

#include "imageParser.h"
#include "../board.h"

class TableParser : public ImageParser
{
public:
    using ImageParser::ImageParser;

    Board::Table parseTable(std::pair <int, int> size);

private:
    int tableHeight() const;
    int tableWidth() const;

    int heightOfIthField(int i) const;
    int widthOfIthField(int i) const;

    void computeSize();
    void setSize(int height, int width);
    
    int parseField(const Vector& corner, const Vector& diameter)    const;

    Board::Table T;
};
