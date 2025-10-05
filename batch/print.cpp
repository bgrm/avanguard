#include "asciPrinter.h"
#include "../solve/diagnoser.h"
#include "../solve/forecasterIterator.h"

#include <iostream>

void printSet(const CoorsSet& set)
{
    for (auto [i, j] : set)
        std::cout << "[" << i+1 << "," << j+1 << "] ";
    std::cout << "\n";
}

void Board::print() const
{
    AsciPrinter printer(width());

    for (auto [i, j] : coordinates())
    {
        switch (T[i][j])
        {
        case Board::CLOSED_FIELD_SAFE:
            printer.printSafe();
            break;
        case Board::CLOSED_FIELD_MARKED:
            printer.printCoin();
            break;
        case Board::CLOSED_FIELD_UNMARKED:
            printer.printCovered();
            break;
        case 0:
            printer.printEmpty();
            break;
        default:
            printer.printDigit(T[i][j]);
        }
        if (j == width()-1)
            printer.breakLine();
    };

    printer.finishPrintout();
}

void Forecaster::print()
{
    const Board& board = diagnoser.getBoard();

    AsciPrinter printer(board.width());
    Forecaster::iterator iter(*this);

    int safestPbb = 100;
    CoorsSet safestFields;

    for (auto [i, j] : board.coordinates())
    {
        if (board.isOpened(i, j))
        {
            if (int digit = board.coinsAround(i, j))
                printer.printDigit(digit);
            else
                printer.printEmpty();
        }

        else
        {
            int pbb = iter++;

            if (diagnoser.isClosedLocked(i, j))
            {
                printer.printCovered();
            }
            else if (diagnoser.isCertainCoin(i, j))
            {
                bool marked = board.isMarkedCoin(i, j);
                printer.printCoin(marked);
            }
            else
            {
                printer.printForecast(pbb);
                
                if (safestPbb > pbb)
                    safestPbb = pbb, safestFields.clear();
                if (safestPbb == pbb)
                    safestFields.push_back({i, j});
            }
        }

        if (j == board.width()-1)
            printer.breakLine();
    };

    printer.finishPrintout();
    
    if (lockedFields != 0)
        std::cout << "the probabiltiy of the remaining fields: " << lockedPbb << "%\n";
    
    std::cout << "the safest fields:\n";
    if (safestPbb <= lockedPbb)
        printSet(safestFields);

    if (safestPbb == lockedPbb)
        std::cout << "and ";
    
    if (safestPbb >= lockedPbb)
        std::cout << "the remaining\n";
}