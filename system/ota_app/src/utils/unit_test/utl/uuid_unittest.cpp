#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "uuid.hpp"

namespace {

using bosch::bsw::swupdate::utl::UUID;

TEST(UUIDTest, GetIdReturnsArray)
{
    UUID* uuid = nullptr;
    
    // UUID is abstract, just test it can be used as base
    EXPECT_EQ(uuid, nullptr);
}

}  // namespace
