#include "colorUtils.h"

#include <algorithm>
#include <ranges>
#include <numeric>

namespace
{
	bool fractionCompare(std::pair <int, int> a, std::pair <int, int> b)
	{
		return a.first * b.second < b.first * a.second;
	}
	
	int dist2(const ColorUtils::Pixel& a, const ColorUtils::Pixel& b)
	{
		int dist = 0;
		auto bIter = b.begin();

		for (auto i : a)
		{
			auto x = i - *bIter++;
			dist += x * x;
		}

		return dist;
	}

    int totalCount(const ColorUtils::ColorCounter& counter)
	{
		auto values = std::views::values(counter);
		return std::accumulate(values.begin(), values.end(), 0);
	}
}

namespace ColorUtils
{
	bool isSimilar(const Pixel& a, const Pixel& b)
	{
		static const auto SIMILARITY_BORDER { 2200 };

		return dist2(a, b) < SIMILARITY_BORDER;
	}

	bool isSimilar(const Pixel& a, const std::vector<Pixel>& pool)
	{
    	return std::ranges::any_of(pool, [&](auto& b) {
			return isSimilar(a, b);
		});
	}
	
	bool recognizeColor(const ColorCounter& counter, const Pixel& color, int acceptancePbb)
	{
		const std::pair <int, int> acceptanceFrac { acceptancePbb, 100 };

        int fieldSize = totalCount(counter);

		return std::ranges::any_of(counter, [&](auto& iter) {
			auto& [pix, ctr] = iter;
			return isSimilar(pix, color) and fractionCompare(acceptanceFrac, { ctr, fieldSize });
		});
	}
}
