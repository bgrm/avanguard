#pragma once

#include <string>
#include <vector>

class AsciPrinter
{
public:

    AsciPrinter(int width);

    void printDigitNumeration();
    void breakLine();

    void printDigit(int d) const;
    void printEmpty() const;
    void printCoin(bool parsed = true) const;
    void printCovered() const;
    void printSafe() const;
    void printForecast(int p) const;

    void finishPrintout() const;

private:

    void printIndex(int i) const;
    void printFormatedStr(std::string_view content, const std::vector <std::string>& codes, bool asField = true) const;

    std::string getForecastPrintout(int p) const;
    int getForecastColorCode(int p) const;
    void setColorWindows(int color) const;

    int boardWidth = 0;
    int rowId = 0;

    static constexpr std::string_view INROW_SEPARATOR = "|";
    static constexpr std::string_view CERTAIN_COIN = "#";
    static constexpr std::string_view ESTIMATED_COIN = "!!";
    static constexpr std::string_view COVERED_EMPTY_FIELD = "_";
    static constexpr std::string_view OPEN_EMPTY_FIELD = " ";
};
