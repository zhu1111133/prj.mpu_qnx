#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "uuidv4.hpp"

namespace {

using bosch::bsw::swupdate::utl::UUIDv4;

TEST(UUIDv4Test, ConstructorCreatesValidUUID)
{
    UUIDv4 uuid;
    
    // Should be able to get ID without crashing
    auto id = uuid.getId();
    
    // ID should have 16 bytes
    EXPECT_EQ(id.size(), 16u);
}

TEST(UUIDv4Test, GetIdReturnsConsistentValue)
{
    UUIDv4 uuid;
    
    // Get ID twice should return same value
    auto id1 = uuid.getId();
    auto id2 = uuid.getId();
    
    EXPECT_EQ(id1, id2);
}

}  // namespace