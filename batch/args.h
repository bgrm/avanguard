#pragma once

#include <string>

namespace ARGS
{
    void parse(int argc, char* argv[]);
    void printHelp();
    bool helpAsked();

    std::pair <int, int> getSize();
    int getCoins();
    std::string getPath();
}