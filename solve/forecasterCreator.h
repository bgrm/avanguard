#pragma once

#include "forecaster.h"

class Diagnoser;

class ForecasterCreator
{
public:
    ForecasterCreator (const Diagnoser& diagnoser);
    Forecaster create();

private:
    using OpenField = Forecaster::OpenField;
    using ForecastableField = Forecaster::ForecastableField;

    void setupOpenField();

    std::vector <ForecastableField> createForecastables();
    OpenField createOpenField(int i, int j) const;
    ForecastableField createForecastableField(int i, int j);
    std::pair <size_t, size_t> createRecurenceVariables() const;


    const Diagnoser& diagnoser;
    const Board& board;
    std::vector <std::vector <OpenField> > openField;
    int countersN = 0;
};
