#include <sstream>

#include "gtest/gtest.h"
#include "sourcelocation.hpp"

namespace {

using bosch::bsw::swupdate::utl::SourceLocation;

TEST(SourceLocationTest, ConstructorStoresProvidedValues)
{
    SourceLocation location("file.cpp", "func", 42u);

    EXPECT_EQ(location.getFilename(), std::string("file.cpp"));
    EXPECT_EQ(location.getFunction(), std::string("func"));
    EXPECT_EQ(location.getLine(), 42u);
}

TEST(SourceLocationTest, StreamOperatorPrintsFunctionAndLine)
{
    SourceLocation location("abc.cpp", "doWork", 88u);
    std::ostringstream out;

    out << location;

    EXPECT_EQ(out.str(), "doWork:88\n");
}

}  // namespace