#include "gtest/gtest.h"
#include "hexfileparse.hpp"

using namespace bosch::bsw::swupdate::hexparse;

TEST(FileLoaderTest, DefaultConstructorSetsNullAndZero)
{
    FileLoader loader;
    EXPECT_EQ(loader.GetContent(), nullptr);
    EXPECT_EQ(loader.GetVolume(), 0U);
}

TEST(FileLoaderTest, LoadNonExistentFileReturnsError)
{
    FileLoader loader;
    EXPECT_EQ(loader.LoadFile("/tmp/__nonexistent_hex_file__.hex"), -1);
}
