#pragma once

#include "../parse/boardParser.h"
#include "../solve/sets.h"

#include <gtest/gtest.h>
#include <filesystem>
#include <cstdint>

const std::filesystem::path IMGS_DIR = std::filesystem::path("tests");

struct BoardParams
{
    int id;
    int imgH, imgW;
    int tableH, tableW;
    int coinsMarked;
    int counter;

    int64_t fieldsHash;
    int64_t safeHash;
    int64_t forecastHash;
    int lockedPbb;

    std::string filenameSuffix() const
    {
        return std::to_string(id) + ".png";
    }

    std::string boardPath() const
    {
        std::string filename = "board" + filenameSuffix();
        return IMGS_DIR / filename;
    }

    std::string counterPath() const
    {
        std::string filename = "counter" + filenameSuffix();
        return IMGS_DIR / filename;
    }

    std::string tablePath() const
    {
        std::string filename = "table" + filenameSuffix();
        return IMGS_DIR / filename;
    }

    int coinsTotal() const
    {
        return coinsMarked + counter;
    }
};

namespace
{

    std::vector <BoardParams> testBoards {
        BoardParams {
            0,
            931, 1850,
            9, 9,
            6,
            4,
            71282538,
            333847340,
            837837327,
            6
        },

        BoardParams {
            1,
            880, 1851,
            9, 9,
            0,
            10,
            400463788,
            0,
            112578497,
            12
        }
    };


auto inputs = ::testing::ValuesIn(testBoards);

}
