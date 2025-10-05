#pragma once

#include <array>
#include <vector>
#include <map>

namespace ColorUtils
{
	using PixelData = unsigned char;
	using Pixel = std::array <PixelData, 3>;
	using ColorCounter = std::map <Pixel, int>;

#ifdef __APPLE__

	const Pixel blue {5, 0, 250};
	const Pixel green {55, 126, 34};
	const Pixel red {234, 51, 35};
	const Pixel redDark {128, 0, 0};
	const Pixel purple {1, 0, 125};
	const Pixel brown {130, 0, 3};
	const Pixel turq {55, 126, 127};
	const Pixel black {0, 0, 0};
	const Pixel white {255, 255, 255};
	const Pixel greyDark {128, 128, 128};
	const Pixel greyLight {192, 192, 192};
	const Pixel yellowDark {255, 158, 107};

#else

	const Pixel blue {5, 0, 250};
	const Pixel green {0, 129, 24};
	const Pixel red {255, 0, 0};
	const Pixel redDark {128, 0, 0};
	const Pixel purple {1, 0, 125};
	const Pixel brown {130, 0, 3};
	const Pixel turq {0, 128, 128};
	const Pixel black {0, 0, 0};
	const Pixel white {255, 255, 255};
	const Pixel greyDark {128, 128, 128};
	const Pixel greyLight {192, 192, 192};
	const Pixel yellowDark {255, 158, 107};

#endif
	constexpr static int DEFAULT_ACCEPTANCE_PBB = 4;

	bool isSimilar(const Pixel& a, const Pixel& b);
	bool isSimilar(const Pixel& a, const std::vector<Pixel>& pool);
	bool recognizeColor(const ColorCounter& counter, const Pixel& color, int acceptancePbb=DEFAULT_ACCEPTANCE_PBB);
}
