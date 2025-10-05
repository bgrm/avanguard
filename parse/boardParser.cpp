#include "boardParser.h"

#include <algorithm>
#include <stdexcept>

namespace
{
    bool isMajorPartOf(int segment, int total)
    {
        static const auto ACC_FRACTION = 10;

        return segment * ACC_FRACTION > total;
    }

    const std::vector <ImageParser::Color> COUNTER_COLORS {
        ColorUtils::black,
        ColorUtils::red,
        ColorUtils::redDark,
        ColorUtils::brown
    };

}

BoardParser::BoardParser(Image&& image)
: ImageParser(std::move(image))
{}

Board BoardParser::parseBoard(std::pair <int, int> size, int coins) const
{
    Vector pixelIter = getTableCorner();

    auto table = getTable(pixelIter, size);
    
    coins = getCoins(pixelIter, table, coins);

    return Board { coins, std::move(table) };   
}

bool BoardParser::isTableCorner(const Vector& p) const
{
    auto d = getRectDiameter(p, ColorUtils::greyDark);
    return  isMajorPartOf(d.y, image.height()) and isMajorPartOf(d.x, image.width());
}

Vector BoardParser::getTableCorner() const
{
    for (auto [y, x] : image.coordinates())
    {
        if (isTableCorner({y, x}))
            return {y, x};
    }

    throw std::runtime_error("Failed to recognize the board\n");
}

Board::Table BoardParser::getTable(const Vector& tableCorner, std::pair <int, int> size) const
{
    Image&& tableImage = getTableSubimage(tableCorner);

    TableParser parser(std::move(tableImage));

    return parser.parseTable(size);
}

Image BoardParser::getTableSubimage(Vector tableCorner) const
{
    static const auto TOP_LEFT_FRAME_COLOR { ColorUtils::greyDark };
    static const auto BOTTOM_RIGHT_FRAME_COLOR { ColorUtils::white };

    Vector diameter = getRectDiameter(tableCorner, TOP_LEFT_FRAME_COLOR);

    cropFrames(tableCorner, diameter, {
        TOP_LEFT_FRAME_COLOR,
        TOP_LEFT_FRAME_COLOR,
        BOTTOM_RIGHT_FRAME_COLOR,
        BOTTOM_RIGHT_FRAME_COLOR
     });

    return getSubimage(tableCorner, diameter);
}

void BoardParser::cropFrames(Vector& corner, Vector& diameter, std::array <Color, 4> frames) const
{
    const auto& [topFrame, leftFrame, rightFrame, bottomFrame] = frames;

    int frameH = diameter.y;
    int frameW = diameter.x;

    Vector upMiddle = corner + Vector { 0, frameW / 2 };
    Vector downMiddle = corner + Vector { frameH - 1, frameW / 2 };
    Vector leftMiddle = corner + Vector { frameH / 2, 0 };
    Vector rightMiddle = corner + Vector { frameH / 2, frameW - 1 };

    int upDy = offsetThroughColor(upMiddle, Vector::down(), topFrame).y;
    int downDy = offsetThroughColor(downMiddle, Vector::up(), bottomFrame).y;
    int leftDx = offsetThroughColor(leftMiddle, Vector::right(), leftFrame).x;
    int rightDx = offsetThroughColor(rightMiddle, Vector::left(), rightFrame).x;

    Vector offsetPositive { upDy, leftDx };
    Vector offsetNegative { downDy, rightDx };

    corner += offsetPositive;
    diameter -= offsetPositive;
    diameter += offsetNegative;
}

int BoardParser::getCoins(const Vector& tableCorner, const Board::Table& table, int coins) const
{
    if (coins <= 0)
    {
        Vector counterCorner = getCounterCornerFromTableCorner(tableCorner);
            
        int coinsMarked = getCoinsMarked(table);
        int coinsLeft = getCoinsLeft(counterCorner);
        coins = coinsMarked + coinsLeft;
    }
    return coins;
}

Vector BoardParser::getCounterCornerFromTableCorner(Vector p) const
{
    progressUntilColor(p, {-1, 1}, COUNTER_COLORS);
    progressThroughColor(p, Vector::left(), COUNTER_COLORS);
    p += Vector::right();
    progressThroughColor(p, Vector::up(), COUNTER_COLORS);
    p += Vector::down();
    return p;
}

int BoardParser::getCoinsMarked(const Board::Table& T) const
{
    int ret = 0;
    for (const auto& row : T)
        ret += std::ranges::count(row, Board::CLOSED_FIELD_MARKED);
    return ret;
}

int BoardParser::getCoinsLeft(const Vector& counterCorner) const
{
    auto diameter = getRectDiameter(counterCorner, COUNTER_COLORS);

    Image counterImage = getSubimage(counterCorner, diameter);
    CounterParser parser(std::move(counterImage));

    return parser.parseCounter();
}
