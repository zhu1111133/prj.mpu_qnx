#include "gtest/gtest.h"
#include "monkey.hpp"
#include "sourcelocation.hpp"

using bosch::bsw::swupdate::debug::Monkey;
using bosch::bsw::swupdate::utl::SourceLocation;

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

TEST(MonkeyTest, SourceLocationConstructorUsesLocationFields)
{
    const SourceLocation location{"location.cpp", "locationFunction", 24U};
    Monkey m(location, "UT");

    EXPECT_EQ(m.format(), "locationFunction:24");
}
