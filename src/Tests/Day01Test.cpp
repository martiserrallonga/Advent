#include "GTest.h"
#include "Input/Read.h"
#include "Puzzles/Day01.h"

TEST(Day01, ExampleA)
{
    const auto data = Input::readAsVector<int>("Day01/Example.txt");
    ASSERT_TRUE(data.has_value()) << data.error().message;

	const int result = Day01::solveA(data.value());
    EXPECT_EQ(result, 186276);
}

TEST(Day01, SolveA)
{
    const auto data = Input::readAsVector<int>("Day01/Input.txt");
    ASSERT_TRUE(data.has_value()) << data.error().message;

    const int result = Day01::solveA(data.value());
    EXPECT_EQ(result, 39288496);
}

TEST(Day01, SolveB)
{
    const auto data = Input::readAsVector<int>("Day01/Input.txt");
    ASSERT_TRUE(data.has_value()) << data.error().message;

    const int result = Day01::solveB(data.value());
    EXPECT_EQ(result, 102181716);
}