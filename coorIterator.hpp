#pragma once

#include <ranges>

using Coor_t = int;
using FieldCoors = std::pair <Coor_t, Coor_t>;

class CoordinateIterable
{
public:

	struct CoordinatesIterator
	{
		using difference_type = std::ptrdiff_t;

		CoordinatesIterator& operator++()
		{
			if (++coors.second == width)
			{
				++coors.first;
				coors.second = 0;
			}
			return *this;
		}

		void operator++(int);

		bool operator== (const CoordinatesIterator& that) const
		{
			return coors == that.coors and width == that.width;
		}

		FieldCoors coors;
		int width;
	};

	auto coordinates() const
	{
		return std::views::iota(
			CoordinatesIterator { { 0, 0 }, width() },
			CoordinatesIterator { { height(), 0 }, width() }
		)
		|
		std::views::transform([](CoordinatesIterator iter) { return iter.coors; });
	}

	virtual int height() const = 0;
	virtual int width() const = 0;

	bool validCoors(int i, int j) const
	{
		return 0 <= i and i < height() and 0 <= j and j < width();
	}
};
