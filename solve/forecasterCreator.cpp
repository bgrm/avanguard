#include "forecasterCreator.h"
#include "diagnoser.h"

#include <algorithm>

ForecasterCreator::ForecasterCreator(const Diagnoser& diagnoser)
: diagnoser(diagnoser)
, board(diagnoser.getBoard())
{}

Forecaster ForecasterCreator::create()
{
    setupOpenField();
    size_t coinsToDistribute = board.totalCoinsCount() - diagnoser.countCertainCoins();
    size_t lockedFields = diagnoser.countLockedClosed();
    countersN = lockedFields;
    auto&& forecastables = createForecastables();

    return Forecaster {
        diagnoser,
        std::move(openField),
        std::move(forecastables),
        {},
        countersN,
        lockedFields,
        coinsToDistribute
    };
}

void ForecasterCreator::setupOpenField()
{
    openField.resize(board.height(), std::vector <OpenField> (board.width()));

	for (auto [i, j] : board.coordinates())
    {
        if (board.isOpened(i, j))
            openField[i][j] = createOpenField(i, j);
    };
}

ForecasterCreator::OpenField ForecasterCreator::createOpenField(int i, int j) const
{
    const auto& nbrHood = diagnoser.getNbrhood(i, j);

    int closed = nbrHood.size();
    int coinsCertain = std::ranges::count_if(nbrHood, [&](auto& coors) {
        return diagnoser.isCertainCoin(coors.first, coors.second);
    });

    return OpenField {
        closed - coinsCertain,
        board.coinsAround(i, j) - coinsCertain
    };
}

std::vector <Forecaster::ForecastableField> ForecasterCreator::createForecastables()
{
    auto forecastables = std::vector <ForecastableField> {};

	for (auto [i, j] : board.coordinates())
    {
        bool isForecastable = board.isClosed(i, j) and not diagnoser.isCertainCoin(i, j) and not diagnoser.isClosedLocked(i, j);
        if (isForecastable)
        {
            forecastables.push_back(createForecastableField(i, j));
        }
    };

    return forecastables;
}

ForecasterCreator::ForecastableField ForecasterCreator::createForecastableField(int i, int j)
{
    using OpenFieldRef = std::reference_wrapper <OpenField>;

    const auto& guardsCoors = diagnoser.getGuards(i, j);
    std::vector <OpenFieldRef> guards;

    std::ranges::transform(guardsCoors, std::back_inserter(guards), [&](const auto& coors) -> OpenFieldRef {
        return OpenFieldRef (openField[coors.first][coors.second]);
    });

    return ForecastableField { std::move(guards), countersN };
}
