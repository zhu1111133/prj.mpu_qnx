#include "gtest/gtest.h"
#include "jsonpersistence.hpp"

using namespace bosch::bsw::swupdate::per;

TEST(JsonPersistenceTest, GetValueReturnsDefaultForMissingKey)
{
    JsonPersistence jp("{}", JsonType::kStr);

    EXPECT_EQ(jp.GetValue("missing", std::string("fallback")), "fallback");
    EXPECT_EQ(jp.GetValue("missing", static_cast<bosch::bsw::UInt32>(99)), 99U);
    EXPECT_EQ(jp.GetValue("missing", static_cast<bosch::bsw::UInt64>(100)), 100ULL);
    EXPECT_EQ(jp.GetValue("missing", true), true);
}

TEST(JsonPersistenceTest, StoreAndRetrieveStringValue)
{
    JsonPersistence jp("{}", JsonType::kStr);

    jp.StoreValue("key1", std::string("hello"));
    EXPECT_EQ(jp.GetValue("key1", std::string("")), "hello");

    jp.StoreValue("num", static_cast<bosch::bsw::UInt32>(42));
    EXPECT_EQ(jp.GetValue("num", static_cast<bosch::bsw::UInt32>(0)), 42U);

    jp.Remove("key1");
    EXPECT_EQ(jp.GetValue("key1", std::string("gone")), "gone");
}
