#include "diagnoser.h"
#include "../board.h"

#include <string>
#include <cassert>
#include <ranges>
#include <algorithm>

Diagnoser::Diagnoser(const Board& board)
: board(board)
, Nhood(board.height(), std::vector <CoorsSet> (board.width()))
{	
	for (auto [i, j] : board.coordinates())
	{
		if (int coinsAround = board.coinsAround(i, j))
		{
			FieldSet& nbrHood = computeNbrhood(i, j);
			nbrHood.constrictBounds(coinsAround, coinsAround);

			setsUniverse.forAllSubsets(nbrHood, [&](auto& subset) {
				subset.addGuard({ i, j }, coinsAround);
			});
			
			Nhood[i][j] = nbrHood.fields;
		}
	};
}

Diagnoser::FieldSet& Diagnoser::computeNbrhood(int i, int j)
{
	CoorsSet fields {};
	for (int di : std::views::iota(-1, 2)) for (int dj : std::views::iota(-1, 2))
	{
		int y = i + di;
		int x = j + dj;
		if (board.validCoors(y, x) and board.isClosed(y, x))
			fields.push_back({y, x});
	}
	return setsUniverse[fields];
}

CoorsSet Diagnoser::run()
{
	for (Qinit(); not Q.empty(); Qpop())
	{
		FieldSet& top = Q.front().get();
		for (auto& guard : top.guards)
			relaxNbrhoodSubsets(guard, top);
	}

	return getSafeFields();
}

void Diagnoser::Qinit()
{
	for (auto& fieldSet : setsUniverse.elements())
        Qinsert(fieldSet);
}

void Diagnoser::Qpop()
{
	auto& top = Q.front().get();
	top.onQ = false;
	Q.pop();
}

void Diagnoser::Qinsert(FieldSet& fieldSet)
{
	if (not fieldSet.onQ)
	{
		fieldSet.onQ = true;
		Q.push(fieldSet);
	}
}

void Diagnoser::relaxNbrhoodSubsets(const FieldCoors& guard, const FieldSet& relaxingSet)
{
	FieldSet& guardNbrhood = setsUniverse[Nhood[guard.first][guard.second]];

	setsUniverse.forAllSubsets(guardNbrhood, [&](auto& subset) {

		if (subset == relaxingSet)
			return;

		if (subset.containedIn(relaxingSet))
		{
			relaxComplement(subset, relaxingSet);
			relaxSet(subset, 0, relaxingSet.upperBound);
		}
		else if (relaxingSet.containedIn(subset))
		{
			relaxComplement(relaxingSet, subset);
			relaxSet(subset, relaxingSet.lowerBound, 8);
		}
		else if (relaxingSet.disjointWith(subset))
		{
			relaxSum(relaxingSet, subset);
		}
	});
}

void Diagnoser::relaxSet(FieldSet& fieldSet, int lower, int upper)
{
	if (fieldSet.constrictBounds(lower, upper))
        Qinsert(fieldSet);
}

void Diagnoser::relaxSum(const FieldSet& a, const FieldSet& b)
{
	FieldSet& sum = setsUniverse.sum(a, b);
	auto [lower, upper] = a.sumRebounds(b);
	relaxSet(sum, lower, upper);
}

void Diagnoser::relaxComplement(const FieldSet& subset, const FieldSet& overset)
{
	FieldSet& complement = setsUniverse.complement(subset, overset);
	auto [lower, upper] = subset.complementRebounds(overset);
	relaxSet(complement, lower, upper);
}

bool Diagnoser::isSafe(int i, int j) const
{
	auto field = setsUniverse.fieldOptional(i, j);
	return field and field.value().get().upperBound == 0;
}

bool Diagnoser::isCertainCoin(int i, int j) const
{
	auto field = setsUniverse.fieldOptional(i, j);
	return field and field.value().get().lowerBound == 1;
}

bool Diagnoser::isClosedLocked(int i, int j) const
{
	return not setsUniverse.fieldOptional(i, j) and board.isClosed(i, j);
}

int Diagnoser::countCertainCoins() const
{
	return std::ranges::count_if(board.coordinates(), [&](auto coors) {
		return isCertainCoin(coors.first, coors.second);
	});
}

int Diagnoser::countLockedClosed() const
{
	return std::ranges::count_if(board.coordinates(), [&](auto coors) {
		return isClosedLocked(coors.first, coors.second);
	});

}

CoorsSet Diagnoser::getSafeFields() const
{
	CoorsSet toOpen {};
	for (auto [i, j] : board.coordinates())
	{
		if (isSafe(i, j))
			toOpen.push_back({ i, j });
	};
	return toOpen;
}

const CoorsSet& Diagnoser::getNbrhood(int i, int j) const
{
	return Nhood[i][j];
}

const CoorsSet& Diagnoser::getGuards(int i, int j) const
{
	auto field = setsUniverse.fieldOptional(i, j);
	return field.value().get().guards;
}

const Board& Diagnoser::getBoard() const
{
	return board;
}
