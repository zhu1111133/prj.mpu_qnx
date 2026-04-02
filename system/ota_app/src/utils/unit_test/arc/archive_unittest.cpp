#include "gtest/gtest.h"
#include "tar.hpp"

using namespace bosch::bsw::swupdate::arc;

TEST(ArchiveTest, OpenListCloseSucceeds)
{
    auto tar = Archive::make<Tar>();
    tar->open("/tmp");
    auto items = tar->list();
    EXPECT_TRUE(items.empty());
    tar->close();
}

TEST(ArchiveTest, OpenTwiceThrows)
{
    auto tar = Archive::make<Tar>();
    tar->open("/tmp");
    EXPECT_THROW(tar->open("/tmp"), std::runtime_error);
    tar->close();
}
