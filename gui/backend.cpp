#include "backend.h"

#include "parse/boardParser.h"
#include "solve/diagnoser.h"
#include "solve/forecasterCreator.h"
#include "solve/forecasterIterator.h"

bool Backend::initilized()
{
    return board.get();
}

void Backend::parseBoard(const std::string& path)
{
    BoardParser parser { Image(path) };
    board = std::make_unique <Board> (parser.parseBoard());
}

void Backend::trySetup(const std::string& path)
{
    parseBoard(path);

    if (initilized())
    {
        diagnoser = std::make_unique <Diagnoser> (*board);
        diagnoser->run();
        ForecasterCreator factory(*diagnoser);
        forecaster = std::make_unique <Forecaster> (factory.create());
    }
}

bool Backend::isSafe(int i ,int j) const
{
    return diagnoser->isSafe(i, j);
}

bool Backend::isOpened(int i, int j) const
{
    return board->isOpened(i, j);
}

bool Backend::isMarkedCoin(int i, int j) const
{
    return board->isMarkedCoin(i, j);
}

bool Backend::isCertainCoin(int i, int j) const
{
    return diagnoser->isCertainCoin(i, j);
}

bool Backend::isClosedLocked(int i, int j) const
{
    return diagnoser->isClosedLocked(i, j);
}

int Backend::coinsAround(int i, int j) const
{
    return board->coinsAround(i, j);
}

int Backend::coinsTotal() const
{
    return board->totalCoinsCount();
}

int Backend::coinsMarked() const
{
    return board->markedCoinsCount();
}

int Backend::boardColumns() const
{
    return board->width();
}

int Backend::boardRows() const
{
    return board->height();
}

void Backend::runForecaster(std::function <bool()> interrupter)
{
    forecaster->computeForecast(interrupter);
}

Forecaster::iterator Backend::getForecasterIterator() const
{
    return Forecaster::iterator(*forecaster);
}
