#include "gtest/gtest.h"
#include "jsonpersistence.hpp"
#include <sstream>
#include <cstdio>
#include <cstring>

using namespace bosch::bsw::swupdate::per;
using bosch::bsw::UInt8;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;
using bosch::bsw::UInt64;
using bosch::bsw::Bool;

namespace {
int g_sync_system_ret = 0;
}

extern "C" int system(const char* cmd)
{
    if (cmd != nullptr && std::strcmp(cmd, "sync") == 0) {
        return g_sync_system_ret;
    }
    return 0;
}

TEST(JsonPersistenceTest, GetValueReturnsDefaultForMissingKey)
{
    JsonPersistence jp("{}", JsonType::kStr);

    EXPECT_EQ(jp.GetValue("missing", std::string("fallback")), "fallback");
    EXPECT_EQ(jp.GetValue("missing", static_cast<UInt8>(10)), 10U);
    EXPECT_EQ(jp.GetValue("missing", static_cast<UInt16>(20)), 20U);
    EXPECT_EQ(jp.GetValue("missing", static_cast<UInt32>(99)), 99U);
    EXPECT_EQ(jp.GetValue("missing", static_cast<UInt64>(100)), 100ULL);
    EXPECT_EQ(jp.GetValue("missing", true), true);
    EXPECT_EQ(jp.GetValue("missing", false), false);
}

TEST(JsonPersistenceTest, StoreAndRetrieveStringValue)
{
    JsonPersistence jp("{}", JsonType::kStr);

    jp.StoreValue("key1", std::string("hello"));
    EXPECT_EQ(jp.GetValue("key1", std::string("")), "hello");

    jp.StoreValue("num", static_cast<UInt32>(42));
    EXPECT_EQ(jp.GetValue("num", static_cast<UInt32>(0)), 42U);

    jp.Remove("key1");
    EXPECT_EQ(jp.GetValue("key1", std::string("gone")), "gone");
}

TEST(JsonPersistenceTest, StoreAndRetrieveAllTypes)
{
    JsonPersistence jp("{}", JsonType::kStr);

    jp.StoreValue("u8", static_cast<UInt8>(8));
    EXPECT_EQ(jp.GetValue("u8", static_cast<UInt8>(0)), 8U);

    jp.StoreValue("u16", static_cast<UInt16>(16));
    EXPECT_EQ(jp.GetValue("u16", static_cast<UInt16>(0)), 16U);

    jp.StoreValue("u32", static_cast<UInt32>(32));
    EXPECT_EQ(jp.GetValue("u32", static_cast<UInt32>(0)), 32U);

    jp.StoreValue("u64", static_cast<UInt64>(64));
    EXPECT_EQ(jp.GetValue("u64", static_cast<UInt64>(0)), 64ULL);

    jp.StoreValue("flag", true);
    EXPECT_TRUE(jp.GetValue("flag", false));

    jp.StoreValue("flag2", false);
    EXPECT_FALSE(jp.GetValue("flag2", true));
}

TEST(JsonPersistenceTest, SaveToStream)
{
    JsonPersistence jp(R"({"test":"value"})", JsonType::kStr);
    std::ostringstream oss;
    jp.save(oss, 0);
}

TEST(JsonPersistenceTest, RemoveKey)
{
    JsonPersistence jp(R"({"key":"value"})", JsonType::kStr);
    jp.Remove("key");
    EXPECT_EQ(jp.GetValue("key", std::string("default")), "default");
}

TEST(JsonPersistenceTest, RemoveNonExistentKey)
{
    JsonPersistence jp("{}", JsonType::kStr);
    jp.Remove("nonexistent");
}

TEST(JsonPersistenceTest, StoreValueCriticalKeySyncSuccess)
{
    g_sync_system_ret = 0;
    const char* path = "ut_jsonpersistence_sync_success.json";
    JsonPersistence jp(path, JsonType::kFile);

    EXPECT_TRUE(jp.StoreValue("StartUpdateFlagField", static_cast<UInt16>(1)));
    std::remove(path);
}

TEST(JsonPersistenceTest, StoreValueCriticalKeySyncFailed)
{
    g_sync_system_ret = 1;
    const char* path = "ut_jsonpersistence_sync_failed.json";
    JsonPersistence jp(path, JsonType::kFile);

    EXPECT_FALSE(jp.StoreValue("StartUpdateFlagField", static_cast<UInt16>(1)));
    g_sync_system_ret = 0;
    std::remove(path);
}

TEST(JsonPersistenceTest, StoreValueNonCriticalKeyIgnoresSyncFailure)
{
    g_sync_system_ret = 1;
    const char* path = "ut_jsonpersistence_noncritical.json";
    JsonPersistence jp(path, JsonType::kFile);

    EXPECT_TRUE(jp.StoreValue("NonCriticalField", static_cast<UInt16>(1)));
    g_sync_system_ret = 0;
    std::remove(path);
}
