#include "gtest/gtest.h"
#include "archivefactoryimpl.hpp"

using namespace bosch::bsw::swupdate::arc;

TEST(ArchiveFactoryImplTest, IsSupportedReturnsTrueForTar)
{
    ArchiveFactoryImpl factory;
    EXPECT_TRUE(factory.isSupported("tar"));
    EXPECT_FALSE(factory.isSupported("zip"));
}

TEST(ArchiveFactoryImplTest, ArchiveReturnsNullForUnsupportedType)
{
    ArchiveFactoryImpl factory;
    auto ptr = factory.archive("zip");
    EXPECT_EQ(ptr, nullptr);
}
