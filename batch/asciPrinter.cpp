#include "asciPrinter.h"
#include "../board.h"

#include <iostream>
#include <ranges>
#include <map>

#if defined _WIN32 || _WIN64
#include <windows.h>
#endif

namespace ANSI
{
    std::string appendCodes(const std::vector <int>& codes)
    {
        std::string ret = "\033[";
        for (int x : codes)
            ret += std::to_string(x) + ";";
        ret.back() = 'm';
        
        return ret;
    }

    std::string reset()
    {
        return appendCodes({0});
    }

    std::string bold()
    {
        return appendCodes({1});
    }

    std::string faint()
    {
        return appendCodes({2});
    }

    std::string italic()
    {
        return appendCodes({3});
    }

    std::string underline()
    {
        return appendCodes({4});
    }

    std::string textColor(int code)
    {
        return appendCodes({38, 5, code});
    }

    std::string bgColor(int code)
    {
        return appendCodes({48, 5, code});
    }
}

const auto COMMENT_FG_COLOR_CODE = ANSI::textColor(8);
const auto SAFE_BG_COLOR_CODE = ANSI::bgColor(221);

AsciPrinter::AsciPrinter(int width)
: boardWidth(width)
{
    setColorWindows(8);
    printDigitNumeration();
}

void AsciPrinter::printDigitNumeration()
{
    std::cout << "   ";
    for (int i : std::views::iota(1, boardWidth + 1))
    {
        std::cout << " ";
        printIndex(i % 10);
        std::cout << " ";
    }
    breakLine();
}

void AsciPrinter::breakLine()
{
    std::cout << "\n  +";
    for (int _ : std::views::iota(0, boardWidth))
        std::cout << "--+";
    std::cout << "\n";
    printIndex(++rowId % 10);
    std::cout << " " << INROW_SEPARATOR;
}

void AsciPrinter::printIndex(int i) const
{
    std::vector <std::string> codes { COMMENT_FG_COLOR_CODE };
    if (i == 0)
        codes.push_back(ANSI::bold());

    printFormatedStr(std::to_string(i), codes, false);
}

void AsciPrinter::printFormatedStr(std::string_view content, const std::vector <std::string>& codes, bool asField) const
{
    std::string encoding;
    for (const auto& x : codes)
        encoding += x;

    if (asField and content.size() == 1)
        encoding += " ";

    encoding += content;
    encoding += ANSI::reset();

    std::cout << encoding;

    setColorWindows(8);

    if (asField)
        std::cout << INROW_SEPARATOR;
}

void AsciPrinter::printDigit(int d) const
{
#if defined _WIN32 || _WIN64

    std::map <int, int> colorCodes = {
        { 1, 13 },
        { 2, 2 },
        { 3, 9 },
        { 4, 5 },
        { 5, 4 },
        { 6, 11 },
        { 7, 8 },
        { 8, 8 }
    };

#else
    
    std::map <int, int> colorCodes = {
        { 1, 45 },
        { 2, 2 },
        { 3, 197 },
        { 4, 18 },
        { 5, 52 },
        { 6, 6 },
        { 7, 240 },
        { 8, 244 }
    };

#endif

    auto codes = std::vector <std::string> {
        ANSI::textColor(colorCodes[d]),
        ANSI::bold()
    };

    setColorWindows(colorCodes[d]);

    printFormatedStr(std::to_string(d), codes);
}

void AsciPrinter::printEmpty() const
{
    printFormatedStr(OPEN_EMPTY_FIELD, {});
}

void AsciPrinter::printCoin(bool parsed) const
{
    printFormatedStr(CERTAIN_COIN, { parsed 
        ? COMMENT_FG_COLOR_CODE
        : ANSI::textColor(160)
    });
}

void AsciPrinter::printCovered() const
{
    printFormatedStr(COVERED_EMPTY_FIELD, { COMMENT_FG_COLOR_CODE });
}

void AsciPrinter::printSafe() const
{
    printFormatedStr(OPEN_EMPTY_FIELD, { SAFE_BG_COLOR_CODE });
}

void AsciPrinter::printForecast(int p) const
{
    std::string printout = getForecastPrintout(p);
    int colorCode = getForecastColorCode(p);

    std::vector <std::string> codes {
        ANSI::textColor(colorCode),
        ANSI::italic()
    };

    setColorWindows(7);

    printFormatedStr(printout, codes);
}

std::string AsciPrinter::getForecastPrintout(int p) const
{
    std::string printout(2, ' ');

    if (p == 100)
        ESTIMATED_COIN.copy(printout.data(), ESTIMATED_COIN.size());

    else
        snprintf(printout.data(), 3, "%02d", p);

    return printout;
}

int AsciPrinter::getForecastColorCode(int p) const
{
    switch (p / 10)
    {
    case 0:
    case 1:
        return 40;
    case 2:
    case 3:
        return 192;
    case 4:
    case 5:
        return 220;
    case 6:
    case 7:
        return 202;
    default:
        return 196;
   }
}

void AsciPrinter::finishPrintout() const
{
    std::cout << "\r   \n";
    setColorWindows(7);
}

void AsciPrinter::setColorWindows(int color) const
{
#if defined _WIN32 || _WIN64

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);

#endif
}