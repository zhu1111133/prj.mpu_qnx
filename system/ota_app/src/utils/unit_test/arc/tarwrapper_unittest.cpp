#include "gtest/gtest.h"
#include "tarwrapper.hpp"

using namespace bosch::bsw::swupdate::arc;

TEST(TarWrapperTest, ListReturnsEmptyList)
{
    auto result = TarWrapper::list("/nonexistent");
    EXPECT_TRUE(result.empty());
}

TEST(TarWrapperTest, ExtractGlobDoesNotThrow)
{
    EXPECT_NO_THROW(TarWrapper::extractGlob("/nonexistent", "/tmp", "*"));
}
