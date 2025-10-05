#include "sets.h"

#include <algorithm>
#include <ranges>

#define ithBit(m, i) ((m) >> (i) & 1)

using BoundsPair = std::pair <FieldSetUniverse::FieldSet::Bound_t, FieldSetUniverse::FieldSet::Bound_t>;

FieldSetUniverse::FieldSet::FieldSet(const CoorsSet& fields)
	: fields(fields)
	, upperBound(fields.size())
{}

void FieldSetUniverse::FieldSet::addGuard(const FieldCoors& guardCoors, int guardCoins)
{
	guards.push_back(guardCoors);
	constrictBounds(0, guardCoins);
}

bool FieldSetUniverse::FieldSet::constrictBounds(Bound_t a, Bound_t b)
{
	bool stateChanged = lowerBound < a or b < upperBound;

	lowerBound = std::max(lowerBound, a);
	upperBound = std::min(upperBound, b);

	return stateChanged;
}

BoundsPair FieldSetUniverse::FieldSet::sumRebounds(const FieldSet& other) const
{
	Bound_t lower = lowerBound + other.lowerBound;
	Bound_t upper = upperBound + other.upperBound;

	return { lower, upper };
}

BoundsPair FieldSetUniverse::FieldSet::complementRebounds(const FieldSet& overset) const
{
	Bound_t lower = overset.lowerBound - upperBound;
	Bound_t upper = overset.upperBound - lowerBound;
	
	return { lower, upper };
}

bool FieldSetUniverse::FieldSet::containedIn(const FieldSet& other) const
{
	return std::ranges::includes(other.fields, fields);
}

bool FieldSetUniverse::FieldSet::disjointWith(const FieldSet& other) const
{
	auto i = fields.begin(), j = other.fields.begin();
	while (i != fields.end() and j != other.fields.end())
	{
		auto order = *i <=> *j;
		if (order == 0)
			return false;
		order < 0 ? ++i : ++j;
	}
	return true;
}

bool FieldSetUniverse::FieldSet::operator== (const FieldSet& other) const
{
	return fields == other.fields;
}

CoorsSet FieldSetUniverse::FieldSet::operator|(const FieldSet& other) const
{
	CoorsSet sum;
	std::ranges::set_union(fields, other.fields, std::back_inserter(sum));
	return sum;
}

CoorsSet FieldSetUniverse::FieldSet::operator%(const FieldSet& outer) const
{
	CoorsSet comp {};
	std::ranges::set_symmetric_difference(fields, outer.fields, std::back_inserter(comp));
	return comp;
}

FieldSetUniverse::FieldSet& FieldSetUniverse::sum(const FieldSet& a, const FieldSet& b)
{
	return universe.at(a | b);
}

FieldSetUniverse::FieldSet& FieldSetUniverse::complement(const FieldSet& subset, const FieldSet& overset)
{
	return universe.at(subset % overset);
}

void FieldSetUniverse::forAllSubsets(FieldSet& set, std::function <void(FieldSet& )> f)
{
	int n = set.fields.size();

	for (int mask : std::views::iota(1, 1 << n))
	{
		CoorsSet subset {};
		for (int k : std::views::iota(0, n))
			if (ithBit(mask, k))
				subset.push_back(set.fields[k]);
		
		f((*this)[subset]);
	}
}

std::optional <FieldSetUniverse::FieldSet::CRef> FieldSetUniverse::fieldOptional(int i, int j) const
{
	FieldCoors field { i, j };
	CoorsSet coorsSet { field };
	
	if (not universe.count(coorsSet))
		return std::nullopt;
	else
		return universe.at(coorsSet);
}

FieldSetUniverse::FieldSet& FieldSetUniverse::operator[](const CoorsSet& coorsSet)
{
	if (not universe.count(coorsSet))
		universe.emplace(coorsSet, coorsSet);
	return universe.at(coorsSet);
}

FieldSetUniverse::UniverseValues_t FieldSetUniverse::elements()
{
	return universe | std::views::values;
}
