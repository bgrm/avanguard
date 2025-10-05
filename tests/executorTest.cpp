#include "../executor.h"
#include "testsInputs.h"

#include <gtest/gtest.h>


class ExecutorTest : public ::testing::TestWithParam<BoardParams>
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
};

TEST_P(ExecutorTest, wholeExecutionTest)
{
    const auto& params = GetParam();

    EXPECT_NO_THROW(execute({0,0}, 0, params.boardPath()));
}


INSTANTIATE_TEST_CASE_P(wholeExecutionTest, ExecutorTest, inputs);