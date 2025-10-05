#include "hash.hpp"
#include "testsInputs.h"

#include "../parse/boardParser.h"

#include <gtest/gtest.h>

class ParsersTest : public ::testing::TestWithParam<BoardParams>
{
    protected:

    static void SetUpTestSuite()
    {
        std::cout.setstate(std::ios_base::failbit);
    }

    static void TearDownTestSuite()
    {
        std::cout.clear();    
    }

    void assertImgSize(const BoardParams& correct, const Image& img)
    {
        ASSERT_EQ(correct.imgH, img.height());
        ASSERT_EQ(correct.imgW, img.width());
    }

    void assertTableSize(const BoardParams& correct, const Board::Table& table)
    {
        ASSERT_EQ(correct.tableH, table.size());
        for (const auto& row : table)
            ASSERT_EQ(correct.tableW, row.size());
    }

    void assertFieldsHash(const BoardParams& correct, const Board::Table& table)
    {
        IntegerSeqHash hash;
        for (const auto& row : table)
            for (auto x : row)
                hash.add(x);

        ASSERT_EQ(correct.fieldsHash, hash());
    }

    void assertCoinsCount(const BoardParams& correct, int coins)
    {
        ASSERT_EQ(correct.coinsTotal(), coins);
    }

    void checkWholeBoard(const BoardParams& correct, const Board& board)
    {
        assertTableSize(correct, board.T);
        assertFieldsHash(correct, board.T);
        assertCoinsCount(correct, board.totalCoinsCount());
    }
};


TEST_P(ParsersTest, openingImage)
{
    const auto& params = GetParam();
    Image img(params.boardPath());

    assertImgSize(params, img);
}

TEST_P(ParsersTest, parsingCounter)
{
    const auto& params = GetParam();
    Image img(params.counterPath()); 
    CounterParser parser(std::move(img));

    int counter = parser.parseCounter();

    ASSERT_EQ(params.counter, counter);
}

TEST_P(ParsersTest, parsingTable)
{
    const auto& params = GetParam();
    Image img(params.tablePath()); 
    TableParser parser(std::move(img));
    
    auto table = parser.parseTable({0, 0});

    assertTableSize(params, table);
    assertFieldsHash(params, table);
}

TEST_P(ParsersTest, parsingBoard)
{
    const auto& params = GetParam();
    Image img(params.boardPath());
    BoardParser parser(std::move(img));

    auto board = parser.parseBoard();

    checkWholeBoard(params, board);
}


INSTANTIATE_TEST_SUITE_P(openingImage, ParsersTest, inputs);
INSTANTIATE_TEST_SUITE_P(parsingCounter, ParsersTest, inputs);
INSTANTIATE_TEST_SUITE_P(parsingTable, ParsersTest, inputs);
INSTANTIATE_TEST_SUITE_P(parsingBoard, ParsersTest, inputs);