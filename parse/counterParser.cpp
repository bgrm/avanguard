#include "counterParser.h"

#include <cassert>
#include <ranges>

const int ALL_BARS_MASK = (1 << 7) - 1;

const int TOP_BAR_MASK = 1 << 0;
const int TOPLEFT_BAR_MASK = 1 << 1;
const int TOPRIGHT_BAR_MASK = 1 << 2;
const int MIDDLE_BAR_MASK = 1 << 3;
const int BOTTOMLEFT_BAR_MASK = 1 << 4;
const int BOTTOMRIGHT_BAR_MASK = 1 << 5;
const int BOTTOM_BAR_MASK = 1 << 6;

const int ZERO_MASK = ALL_BARS_MASK ^ MIDDLE_BAR_MASK;
const int ONE_MASK = TOPRIGHT_BAR_MASK ^ BOTTOMRIGHT_BAR_MASK;
const int TWO_MASK = ALL_BARS_MASK ^ TOPLEFT_BAR_MASK ^ BOTTOMRIGHT_BAR_MASK;
const int THREE_MASK = ALL_BARS_MASK ^ TOPLEFT_BAR_MASK ^ BOTTOMLEFT_BAR_MASK;
const int FOUR_MASK = ONE_MASK ^ MIDDLE_BAR_MASK ^ TOPLEFT_BAR_MASK;
const int FIVE_MASK = ALL_BARS_MASK ^ TOPRIGHT_BAR_MASK ^ BOTTOMLEFT_BAR_MASK;
const int SIX_MASK = ALL_BARS_MASK ^ TOPRIGHT_BAR_MASK;
const int SEVEN_MASK = ONE_MASK ^ TOP_BAR_MASK;
const int EIGHT_MASK = ALL_BARS_MASK;
const int NINE_MASK = ALL_BARS_MASK ^ BOTTOMLEFT_BAR_MASK;
const int MINUS_MASK = MIDDLE_BAR_MASK;

static const std::map <int, int> MASK_DECODE {
    { ZERO_MASK, 0 },
    { ONE_MASK, 1 },
    { TWO_MASK, 2 },
    { THREE_MASK, 3 },
    { FOUR_MASK, 4 },
    { FIVE_MASK, 5 },
    { SIX_MASK, 6 },
    { SEVEN_MASK, 7 },
    { EIGHT_MASK, 8 },
    { NINE_MASK, 9 },
    { MINUS_MASK, -1 }
};

int CounterParser::parseCounter() const
{
    Vector digitCorner;
    int counterValue = 0, sgn = 1;

    for (int i : std::views::iota(0, 3))
    {
        Vector digitDiameter = getDigitDiameter(i);
    
        int d = parseDigit(digitCorner, digitDiameter);
        if (d < 0)
            sgn = -1;
        else
            counterValue = counterValue * 10 + d;
            
        digitCorner.x += digitDiameter.x;
    }
    
    return counterValue * sgn;
}

int CounterParser::parseDigit(const Vector& digitCorner, const Vector& digitDiameter) const
{
    static const auto ACTIVE_BAR_COLOR { ColorUtils::red };

    const int searchRange = digitDiameter.x / 3;
    auto barOffset = getBarOffsets(digitDiameter);
    int barsMask = 0, barIndex = 0;
    
    for (const auto& [offset, direction] : barOffset)
    {
        Vector searchCorner = digitCorner + offset;
        Vector searchDiameter = direction * searchRange;
        
        if (recognizeColor(searchCorner, searchDiameter, ACTIVE_BAR_COLOR))
            barsMask |= 1 << barIndex;
        ++barIndex;
    }
    
    return MASK_DECODE.at(barsMask);
}

std::vector <std::pair <Vector, Vector> > CounterParser::getBarOffsets(const Vector& diameter) const
{
    auto [h, w] = diameter;
    
    return {
        { { 0, w / 2 }, Vector::down() },
        { { h / 4, 0 }, Vector::right() },
        { { h / 4, w - 1 }, Vector::left() },
        { { h / 2, w / 2 }, Vector::up() },
        { { h * 3/4, 0 }, Vector::right() },
        { { h * 3/4, w - 1 }, Vector::left() },
        { { h - 1, w / 2 }, Vector::up() }
    };
}

Vector CounterParser::getDigitDiameter(int i) const
{
    return Vector { image.height(), widthOfIthField(i) };
}

int CounterParser::widthOfIthField(int i) const
{
    return lengthOfIthField(image.width(), 3, i);
}
