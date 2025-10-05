#pragma once

#include "sets.h"

#include <map>
#include <queue>

class Board;

class Diagnoser
{
	using FieldSet = FieldSetUniverse::FieldSet;

	void Qinit();
	void Qpop();
    void Qinsert(FieldSet& fieldSet);

	FieldSet& computeNbrhood(int i, int j);

	void relaxNbrhoodSubsets(const FieldCoors& guard, const FieldSet& relaxingSet);
	void relaxSet(FieldSet& fieldSet, int lower, int upper);
	void relaxSum(const FieldSet& a, const FieldSet& b);
	void relaxComplement(const FieldSet& subset, const FieldSet& overset);

public:
	Diagnoser(const Board& board);
	CoorsSet run();

	bool isSafe(int i, int j) const;
	bool isCertainCoin(int i, int j) const;
	bool isClosedLocked(int i, int j) const;

	int countCertainCoins() const;
	int countLockedClosed() const;

	CoorsSet getSafeFields() const;
	const CoorsSet& getNbrhood(int i, int j) const;
	const CoorsSet& getGuards(int i, int j) const;

	const Board& getBoard() const;

private:
	const Board& board;
	std::vector <std::vector <CoorsSet> > Nhood;
	FieldSetUniverse setsUniverse;
	std::queue <FieldSet::Ref> Q;
};
