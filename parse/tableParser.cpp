#include "tableParser.h"

#include <cassert>
#include <optional>
#include <ranges>

using Marker = std::pair <ImageParser::Color, std::optional<ImageParser::Color> >;
using std::views::iota;

bool DBGG = false;

namespace
{
    const std::vector <Marker> MARKERS_OPEN {
        { ColorUtils::greyLight, std::nullopt },
        { ColorUtils::blue, ColorUtils::green },
        { ColorUtils::green, std::nullopt },
        { ColorUtils::red, ColorUtils::black },
        { ColorUtils::purple, std::nullopt },
        { ColorUtils::brown, std::nullopt },
        { ColorUtils::turq, std::nullopt },
        { ColorUtils::black, ColorUtils::brown }
    };

    Marker MARKER_CLOSED_MARKED = { ColorUtils::black, std::nullopt };

    const std::vector <ImageParser::Color> BORDER_COLORS {
        ColorUtils::greyDark,
        ColorUtils::white
    };

    bool counterSatisfiesMarker(const ImageParser::ColorCounter& counter, const Marker& marker)
    {
        static const auto OPTIONAL_COND_ACCEPTANCE_PBB { 1 };

        bool mainCondition = ColorUtils::recognizeColor(counter, marker.first);

        bool optionalCondition = marker.second
                                     ? not ColorUtils::recognizeColor(counter, marker.second.value(), OPTIONAL_COND_ACCEPTANCE_PBB)
                                     : true;

        return mainCondition and optionalCondition;
    }
}

Board::Table TableParser::parseTable(std::pair <int, int> size)
{
    if (size.first <= 0 or size.second <= 0)
        computeSize();
    else
        setSize(size.first, size.second);
        
    int y0 = 0;

    for (int i : iota(0, tableHeight()))
    {
        int lenVertical = heightOfIthField(i);
        int x0 = 0;

        for (int j : iota(0, tableWidth()))
        {
            int lenHorizontal = widthOfIthField(j);

            T[i][j] = parseField({y0, x0}, {lenVertical, lenHorizontal});

            x0 += lenHorizontal;
        }
        y0 += lenVertical;
    }

    return T; 
}

void TableParser::computeSize()
{
    int height = 0, width = 0;

    Vector epsilon = offsetThroughColor({0, 0}, {1, 1}, BORDER_COLORS);

    for (Vector iter = epsilon; validPixelCoors(iter); ++height)
    {
        progressUntilColor(iter, Vector::down(), BORDER_COLORS);
        progressThroughColor(iter, Vector::down(), BORDER_COLORS);
    }

    for (Vector iter = epsilon; validPixelCoors(iter); ++width)
    {
        progressUntilColor(iter, Vector::right(), BORDER_COLORS);
        progressThroughColor(iter, Vector::right(), BORDER_COLORS);
    }

    setSize(height, width);
}

int TableParser::parseField(const Vector& corner, const Vector& diameter)    const
{
    auto colorCounter = getColorsCounter(corner, diameter);

    for (int i : std::views::iota(1, 8))
    {
        if (counterSatisfiesMarker(colorCounter, MARKERS_OPEN[i]))
            return i;
    }

    if (counterSatisfiesMarker(colorCounter, MARKER_CLOSED_MARKED))
        return Board::CLOSED_FIELD_MARKED;

    if (recognizeColor(corner, diameter / 2, ColorUtils::white))
        return Board::CLOSED_FIELD_UNMARKED;

    return recognizeColor(corner + diameter / 4, diameter / 4, ColorUtils::greyDark) ? 8 : 0;
}

void TableParser::setSize(int height, int width)
{
    T.resize(height);
    for (auto& row : T)
        row.resize(width);
}

int TableParser::tableHeight() const
{
    return T.size();
}

int TableParser::tableWidth() const
{
    assert(not T.empty());
    return T.front().size();
}

int TableParser::heightOfIthField(int i) const
{
    return lengthOfIthField(image.height(), tableHeight(), i);
}

int TableParser::widthOfIthField(int i) const
{
    return lengthOfIthField(image.width(), tableWidth(), i);
}
