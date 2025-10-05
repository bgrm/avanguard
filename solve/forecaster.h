#pragma once

#include "../board.h"
#include "bignum.h"
#include "binCoeffCounter.h"

#include <string>
#include <functional>

class Diagnoser;

class Forecaster
{
public:

    struct OpenField
    {
        bool allowsEmpty() const;
        bool allowsCoin() const;

        void takeSlot(int slots = 1);
        void markCoin(int coins = 1);

        int freeSlots = 0;
        int coinsToMark = 0;
    };

    struct ForecastableField
    {
        void incrementCounter(int k);

        bool emptyAllowed() const;
        bool coinAllowed() const;

        void takeSlot(int slots = 1);
        void markCoin(int coins = 1);

        std::vector <std::reference_wrapper <OpenField> > guards;
        BinCoeffCounter coeffCounter;
        int pbb = 0;
    };

    struct ComputationInterruption {};
    struct iterator;

private:
    void recurence();
    void recurenceBase();
    void evalPbbs();
    void evalLockedPbb();

public:
    void computeForecast(std::function <bool()> interrupter = [](){ return false; });
    void print();

    const Diagnoser& diagnoser;

    std::vector <std::vector <OpenField> > openField;
    std::vector <ForecastableField> forecastables;
    std::vector <std::reference_wrapper <ForecastableField> > coinedFields;
    BinCoeffCounter allOpsCounter;

    size_t lockedFields = 0;
	size_t coinsToDistribute = 0;
    int lockedPbb = 0;

    decltype(forecastables) :: iterator forecIterator;
    std::function <bool()> interrupter;

    friend class ForecasterCreator;
    friend class Forecaster::iterator;
    friend class ForecasterTest;
};
