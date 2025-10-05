#pragma once

#include "imageParser.h"

class CounterParser : public ImageParser
{
    std::vector <std::pair <Vector, Vector> > getBarOffsets(const Vector& diameter) const;

    int parseDigit(const Vector& digitCorner, const Vector& diameter) const;

    Vector getDigitDiameter(int i) const;

    int widthOfIthField(int i) const;

public:

    using ImageParser::ImageParser;

    int parseCounter() const;
};
