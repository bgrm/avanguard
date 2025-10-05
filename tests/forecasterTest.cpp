#include "hash.hpp"
#include "testsInputs.h"

#include "../batch/executor.h"
#include "../parse/boardParser.h"
#include "../solve/diagnoser.h"
#include "../solve/forecasterCreator.h"

#include <gtest/gtest.h>

class ForecasterTest : public ::testing::TestWithParam<BoardParams>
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

    void SetUp()
    {
        std::string boardPath = GetParam().boardPath();
        Image img(boardPath);
        BoardParser parser(std::move(img));
        board = std::make_unique <Board> (parser.parseBoard());
        diagnoser = std::make_unique <Diagnoser> (*board);
        diagnoser->run();
    }

    void assertForecastHash(const BoardParams& correct, const Forecaster& forecaster) const
    {
        IntegerSeqHash hash;

        for (const auto& field : forecaster.forecastables)
            hash.add(field.pbb);

        ASSERT_EQ(correct.forecastHash, hash());
    }

    std::unique_ptr <Board> board;
    std::unique_ptr <Diagnoser> diagnoser;
};


TEST_P(ForecasterTest, checkingPbbs)
{
    const auto& params = GetParam();

    ForecasterCreator creator(*diagnoser);
    Forecaster forecaster = creator.create();
    forecaster.computeForecast();
    
    ASSERT_EQ(params.lockedPbb, forecaster.lockedPbb);

    assertForecastHash(params, forecaster);
}


INSTANTIATE_TEST_SUITE_P(checkingPbbs, ForecasterTest, inputs);