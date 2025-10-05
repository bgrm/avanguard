#include "args.h"

#include <ranges>
#include <iostream>
#include <stdexcept>

namespace ARGS
{
    int height;
    int width;
    int coins;
    std::string path;
    bool helpAskedVar = false;
    
    void parse(int argc, char* argv[])
    {    
        for (int i=1; i<argc; ++i)
        {
            std::string_view arg(argv[i]);

            if (arg == "-s" or arg == "--size")
            {
                if (i + 2 >= argc)
                    throw std::runtime_error("Invalid size provided (height and width expected)");

                height = atoi(argv[i+1]);
                width = atoi(argv[i+2]);
                i += 2;
            }

            else if (arg == "-b" or arg == "--coins")
            {
                if (i + 1 >= argc)
                    throw std::runtime_error("No value of coins provided");

                coins = atoi(argv[i+1]);
                i++;
            }

            else if (arg == "-p" or arg == "--path")
            {
                path = std::string(argv[i+1]);
                i++;
            }
                
            else if (arg == "-h" or arg == "--help")
            {
                printHelp();
                helpAskedVar = true;
            }
            
            else
            {
                std::cout << "invalid argument: " <<  std::string_view(argv[i]) << "\n";
                throw;
            }
        }
    }

    void printHelp()
    {
        std::cout << "optional arguments:\n";
        
        std::cout << "\t-s --size    HEIGHT WIDTH   :  height and width of the board\n";

        std::cout << "\t-b --coins   COINS          :  number of coins on the baord\n";

        std::cout << "\t-p --path    PATH           :  path to the screenshot containing the board\n";
    }

    bool helpAsked()
    {
        return helpAskedVar;
    }

    std::pair <int, int> getSize()
    {
        return { height, width };
    }

    int getCoins()
    {
        return coins;
    }

    std::string getPath()
    {
        return path;
    }
}