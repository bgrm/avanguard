#include "hash.hpp"
#include "testsInputs.h"

#include "../parse/boardParser.h"
#include "../solve/diagnoser.h"
#include "../solve/forecasterCreator.h"

#include <gtest/gtest.h>

class DiagnoserTest : public ::testing::TestWithParam<BoardParams>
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

    Board getBoard(std::string boardPath)
    {
        Image img(boardPath);
        BoardParser parser(std::move(img));
        return parser.parseBoard();
    }

    void assertSafesHash(const BoardParams& correct, const std::vector <FieldCoors>& safes)
    {
        IntegerSeqHash hash;

        for (auto [i, j] : safes)
            hash.add(i), hash.add(j);

        ASSERT_EQ(correct.safeHash, hash());
    }
};


TEST_P(DiagnoserTest, checkingSafeFields)
{
    const auto& params = GetParam();
    Board board = getBoard(params.boardPath());
    Diagnoser diagnoser(board);
    auto safeFields = diagnoser.run();

    assertSafesHash(params, safeFields);
}


INSTANTIATE_TEST_SUITE_P(checkingSafeFields, DiagnoserTest, inputs);