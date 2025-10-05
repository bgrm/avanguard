#include "forecaster.h"

#include <algorithm>

bool Forecaster::OpenField::allowsEmpty() const
{
    return freeSlots > coinsToMark;
}

bool Forecaster::OpenField::allowsCoin() const
{
    return coinsToMark > 0;
}

void Forecaster::OpenField::takeSlot(int slots)
{
    freeSlots -= slots;
}

void Forecaster::OpenField::markCoin(int coins)
{
    coinsToMark -= coins;
}

bool Forecaster::ForecastableField::emptyAllowed() const
{
    return std::ranges::all_of(guards, &OpenField::allowsEmpty);
}

bool Forecaster::ForecastableField::coinAllowed() const
{
    return std::ranges::all_of(guards, &OpenField::allowsCoin);
}

void Forecaster::ForecastableField::takeSlot(int slots)
{
    for (auto& guard : guards)
        guard.get().takeSlot(slots);
}

void Forecaster::ForecastableField::markCoin(int coins)
{
    for (auto& guard : guards)
        guard.get().markCoin(coins);
}

void Forecaster::ForecastableField::incrementCounter(int k)
{
    coeffCounter.increment(k);
}