#include "forecaster.h"
#include "diagnoser.h"

#include <ranges>

void Forecaster::computeForecast(std::function <bool()> f)
{
    forecIterator = forecastables.begin();
    interrupter = f;
    try
    {
        recurence();
        evalPbbs();
    }
    catch(ComputationInterruption& e)
    {}
}

void Forecaster::recurence()
{
    if (forecIterator == forecastables.end() or coinedFields.size() == coinsToDistribute)
    {
        recurenceBase();
        return;
    }

    auto& field = *forecIterator++;
    bool emptyAllowed = field.emptyAllowed();
    bool coinAllowed = field.coinAllowed();

    field.takeSlot();

    if (emptyAllowed)
    {
        recurence();
    }
    if (coinAllowed)
    {
        coinedFields.push_back(field);
        field.markCoin();

        recurence();
        
        field.markCoin(-1);
        coinedFields.pop_back();
    }

    field.takeSlot(-1);
    --forecIterator;
}

void Forecaster::recurenceBase()
{
    unsigned int coinsInLocked = coinsToDistribute - coinedFields.size();

    if (coinsInLocked <= lockedFields)
    {
        for (auto& field : coinedFields)
            field.get().incrementCounter(coinsInLocked);

        allOpsCounter.increment(coinsInLocked);
    }

#ifdef QT_GUI_LIB

    if (interrupter())
        throw ComputationInterruption();
#endif
}

void Forecaster::evalLockedPbb()
{
    BigNum nominator = 0;
    BigNum denominator = 0;
    int k = 0;

    for (const auto& count : allOpsCounter())
    {
        nominator += BigNum(count) *= k++;
        denominator += count;
    }
    denominator *= lockedFields;
    lockedPbb = BigNum::evalPercentage(nominator, denominator);
}

void Forecaster::evalPbbs()
{
    auto binCoeffs = BinCoeffCounter::getCoeffs(lockedFields);
    auto denominator = allOpsCounter.eval(binCoeffs);

    for (auto& field : forecastables)
    {
        BigNum nominator = field.coeffCounter.eval(binCoeffs);
        field.pbb = BigNum::evalPercentage(nominator, denominator);
    }
    evalLockedPbb();
}
