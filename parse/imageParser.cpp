#include "imageParser.h"

using ColorPool = std::vector <ImageParser::Color>;

ImageParser::ImageParser(Image&& image)
: image(std::move(image))
{}

bool ImageParser::validPixelCoors(const Vector& p) const
{
    return image.validCoors(p.y, p.x);
}

const ImageParser::Color& ImageParser::getPixel(int y, int x) const
{
    return image.getPixel(y, x);
}

Image ImageParser::getSubimage(const Vector& corner, const Vector& diameter) const
{
    return image.subImage(corner.y, corner.x, diameter.y, diameter.x);
}

ImageParser::ColorCounter ImageParser::getColorsCounter(const Vector& corner, const Vector& diameter) const
{
    int y0 = corner.y;
    int x0 = corner.x;
    int y1 = y0 + diameter.y + (diameter.y == 0);
    int x1 = x0 + diameter.x + (diameter.x == 0);

    int dy = y0 < y1 ? 1 : -1;
    int dx = x0 < x1 ? 1 : -1;

    ColorCounter counter {};

    for (int y = y0; y != y1; y += dy)
        for (int x = x0; x != x1; x += dx)
            ++counter[getPixel(y, x)];

    return counter;
}

bool ImageParser::recognizeColor(const Vector& corner, const Vector& diameter, const Color& color) const
{
    auto colorsCounter = getColorsCounter(corner, diameter);
    return ColorUtils::recognizeColor(colorsCounter, color);
}

template <typename T>
bool ImageParser::pixelHasColor(const Vector& p, const T& color) const
{
    if (not validPixelCoors(p))
        return false;

    const auto& pixel { getPixel(p.y, p.x) };
    return ColorUtils::isSimilar(pixel, color);
}

template <typename T>
void ImageParser::progressThroughColor(Vector& p, const Vector& direction, const T& color) const
{
    while (pixelHasColor(p, color))
        p += direction;
}

template <typename T>
void ImageParser::progressUntilColor(Vector& p, const Vector& direction, const T& color) const
{
    while (validPixelCoors(p) and not pixelHasColor(p, color))
        p += direction;
}

template <typename T>
Vector ImageParser::offsetThroughColor(const Vector& p, const Vector& direction, const T& color) const
{
    Vector iter = p;
    progressThroughColor(iter, direction, color);
    return iter - p;
}

template <typename T>
Vector ImageParser::offsetUntilColor(const Vector& p, const Vector& direction, const T& color) const
{
    Vector iter = p;
    progressUntilColor(iter, direction, color);
    return iter - p;
}

template <typename T>
Vector ImageParser::getRectDiameter(const Vector& corner, const T& color) const
{
    int dy = offsetThroughColor(corner, Vector::down(), color).y;
    int dx = offsetThroughColor(corner, Vector::right(), color).x;

    return { dy, dx };
}

int ImageParser::lengthOfIthField(int imageLength, int tableLength, int i) const
{
    return imageLength / tableLength + (i < imageLength % tableLength);
}


template bool ImageParser::pixelHasColor<ImageParser::Color> (const Vector& p, const Color& color) const;
template bool ImageParser::pixelHasColor<ColorPool> (const Vector& p, const ColorPool& color) const;

template void ImageParser::progressThroughColor<ImageParser::Color> (Vector& p, const Vector& direction, const Color& color) const;
template void ImageParser::progressThroughColor<ColorPool> (Vector& p, const Vector& direction, const ColorPool& color) const;

template void ImageParser::progressUntilColor<ImageParser::Color> (Vector& p, const Vector& direction, const Color& color) const;
template void ImageParser::progressUntilColor<ColorPool> (Vector& p, const Vector& direction, const ColorPool& color) const;

template Vector ImageParser::offsetThroughColor<ImageParser::Color> (const Vector& p, const Vector& direction, const Color& color) const;
template Vector ImageParser::offsetThroughColor<ColorPool> (const Vector& p, const Vector& direction, const ColorPool& color) const;

template Vector ImageParser::offsetUntilColor<ImageParser::Color> (const Vector& p, const Vector& direction, const Color& color) const;
template Vector ImageParser::offsetUntilColor<ColorPool> (const Vector& p, const Vector& direction, const ColorPool& color) const;

template Vector ImageParser::getRectDiameter<ImageParser::Color> (const Vector& p, const Color& color) const;
template Vector ImageParser::getRectDiameter<ColorPool> (const Vector& p, const ColorPool& color) const;