#include "gtest/gtest.h"
#include "monkey.hpp"

using bosch::bsw::swupdate::debug::Monkey;

TEST(MonkeyTest, FormatReturnsCorrectString)
{
    Monkey m("test.cpp", "myFunction", 42, "UT");
    EXPECT_EQ(m.format(), "myFunction:42");
}

TEST(MonkeyTest, ConstructAndDestroyDoesNotCrash)
{
    EXPECT_NO_THROW({
        Monkey m("file.cpp", "func", 100, "MOD");
        std::ignore = m.format();
    });
}
