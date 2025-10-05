#include "image.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

#include <ranges>
#include <cassert>
#include <stdexcept>

namespace
{
    Image::Pixel makePixel(Image::PixelData* data)
    {
        return Image::Pixel { data[0], data[1], data[2] };
    }

    std::vector <Image::Pixel> extractPixelRow(Image::PixelData** data, int rowLength, int pixelOffset)
    {
        std::vector <Image::Pixel> row;

        while (rowLength-- > 0)
        {
            row.push_back(makePixel(*data));
            *data += pixelOffset;
        }

        return row;
    }
}

Image::Image(const std::string& path)
{
    static const int MIN_PIXEL_DEPTH = 3;

    int n, m, k;
    PixelData* data = stbi_load(path.c_str(), &m, &n, &k, 0);

    if (data == nullptr)
        throw std::runtime_error(std::string("Failed to load the image ") + path);
    if (k < MIN_PIXEL_DEPTH)
        throw std::runtime_error("Invalid pixel depth.\n");

    PixelData* iterator = data;
    
    while (n-- > 0)
        T.push_back(extractPixelRow(&iterator, m, k));
    
    free(data);
}

Image::Image(std::vector <std::vector <Pixel> >&& T)
    : T(std::move(T))
{}

Image Image::subImage(int y0, int x0, int dy, int dx) const
{
    std::vector <std::vector <Pixel> > newT;

    for (int y : std::views::iota(y0, y0 + dy))
        newT.push_back({T[y].begin() + x0, T[y].begin() + x0 + dx});

    return Image(std::move(newT));
}

int Image::height()	const
{
    return T.size();
}

int Image::width()	const
{
    assert(not T.empty());
    return T.front().size();
}

const Image::Pixel& Image::getPixel(int i, int j)	const
{
    return T[i][j];
}
