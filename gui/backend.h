#pragma once

#include "solve/diagnoser.h"
#include "solve/forecasterCreator.h"

#include <memory>
#include <functional>

class Backend
{
public:
    bool initilized();
    void trySetup(const std::string& path);

    bool isSafe(int i, int j) const;
    bool isOpened(int i, int j)	const;
    bool isMarkedCoin(int i, int j)	const;
    bool isCertainCoin(int i, int j) const;
    bool isClosedLocked(int i, int j) const;
    int coinsAround(int i, int j) const;

    int coinsTotal() const;
    int coinsMarked() const;

    int boardColumns() const;
    int boardRows() const;

    void runForecaster(std::function <bool()> interrupter);
    Forecaster::iterator getForecasterIterator() const;

private:
    void parseBoard(const std::string& path);

    std::unique_ptr <Board> board;
    std::unique_ptr <Diagnoser> diagnoser;
    std::unique_ptr <Forecaster> forecaster;
};
