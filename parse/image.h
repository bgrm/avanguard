#pragma once

#include "colorUtils.h"
#include "../coorIterator.hpp"

#include <string>

class Image : public CoordinateIterable
{
public:

    using PixelData = ColorUtils::PixelData;
    using Pixel = ColorUtils::Pixel;

    Image(const std::string& path);
    Image(std::vector <std::vector <Pixel> >&& T);

    Image subImage(int y0, int x0, int dy, int dx) const;

    int height() const;
    int width()	const;

    const Pixel& getPixel(int i, int j)	const;

private:

    std::vector <std::vector <Pixel> > T;
};
