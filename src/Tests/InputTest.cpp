#include "GTest.h"
#include "Input/Read.h"

#include <string>
#include <vector>

// input/ReadAndParse/ReadAsVector.txt: "10", "20", "30", "40"
TEST(Input, ReadAsVector)
{
    const auto values = Input::readAsVector<int>("ReadAndParse/ReadAsVector.txt");
    ASSERT_TRUE(values.has_value()) << values.error().message;

    EXPECT_EQ(values.value(), (std::vector<int>{ 10, 20, 30, 40 }));
}

TEST(Input, ReadLinesMissingFile)
{
    const auto lines = Input::readLines("DoesNotExist.txt");
    ASSERT_FALSE(lines.has_value());

    EXPECT_EQ(lines.error().code, Input::Error::Code::FileNotFound);
}

TEST(Input, ReadAsVectorMissingFile)
{
    const auto values = Input::readAsVector<int>("DoesNotExist.txt");
    ASSERT_FALSE(values.has_value());

    EXPECT_EQ(values.error().code, Input::Error::Code::FileNotFound);
}

TEST(Input, ParseAsVector)
{
    const std::vector<std::string> lines{ "1", " 2 ", "3" };

    const auto values = Input::parseAsVector<int>(lines);
    ASSERT_TRUE(values.has_value()) << values.error().message;

    EXPECT_EQ(values.value(), (std::vector<int>{ 1, 2, 3 }));
}

TEST(Input, ParseAsVectorInvalidValue)
{
    const std::vector<std::string> lines{ "1", "2a" };

    const auto values = Input::parseAsVector<int>(lines);
    ASSERT_FALSE(values.has_value());

    EXPECT_EQ(values.error().code, Input::Error::Code::InvalidValue);
    EXPECT_EQ(values.error().message, "Expected a single value at line 2: \"2a\"");
}

TEST(Input, ParseAsVectorSeveralPerLine)
{
    const std::vector<std::string> lines{ "1", "2 3" };

    const auto values = Input::parseAsVector<int>(lines);
    ASSERT_FALSE(values.has_value());

    EXPECT_EQ(values.error().code, Input::Error::Code::InvalidValue);
    EXPECT_EQ(values.error().message, "Expected a single value at line 2: \"2 3\"");
}

TEST(Input, ParseAsVectorEmptyLine)
{
    const std::vector<std::string> lines{ "1", "", "3" };

    const auto values = Input::parseAsVector<int>(lines);
    ASSERT_FALSE(values.has_value());

    EXPECT_EQ(values.error().code, Input::Error::Code::InvalidValue);
    EXPECT_EQ(values.error().message, "Expected a single value at line 2: \"\"");
}
