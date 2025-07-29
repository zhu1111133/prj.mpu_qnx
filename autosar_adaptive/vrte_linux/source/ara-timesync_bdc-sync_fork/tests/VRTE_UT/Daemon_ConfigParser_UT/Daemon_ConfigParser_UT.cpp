// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gtest/gtest.h>

#define private public
#include "JsonStore.h"
#undef private

namespace ara {
namespace tsync {

extern ara::core::StringView kTsyncJsonArrayName;
extern ara::core::StringView kTsyncJsonTimeBaseName;
extern ara::core::StringView kTsyncJsonTimeBaseType;
extern ara::core::StringView kTsyncJsonTimeBaseId;
extern ara::core::StringView kTsyncJsonTimeBaseRef;
extern ara::core::StringView kTsyncJsonTimeBaseTypeSynchronized;

}  // namespace tsync
}  // namespace ara

using namespace ara::tsync;

namespace testing {
namespace daemon_configparser_ut {

TEST(Daemon_ConfigParser_UT, Construction) {
    JsonStore store;

    EXPECT_EQ(store._numParsedTimeBases, 0);
    EXPECT_FALSE(store._parserTimeBaseArrayOpen);
    EXPECT_FALSE(store._parserTimeBaseObjectPending);
}

TEST(Daemon_ConfigParser_UT, TimeBaseArrayOpenAndClose) {
    JsonStore store;

    store.CreateAndEnterSubnodeArrayToObject(kTsyncJsonArrayName.data());
    EXPECT_TRUE(store._parserTimeBaseArrayOpen);
    store.CloseArrayAndLeaveSubnode();
    EXPECT_FALSE(store._parserTimeBaseArrayOpen);
}

TEST(Daemon_ConfigParser_UT, TimeBaseAdd) {
    JsonStore store;

    store.CreateAndEnterSubnodeArrayToObject(kTsyncJsonArrayName.data());
    store.CreateAndEnterSubnodeObjectToArray();
    EXPECT_TRUE(store._parserTimeBaseObjectPending);
    store.AddStringToObject(kTsyncJsonTimeBaseName.data(), "test");
    store.AddStringToObject(kTsyncJsonTimeBaseId.data(), "1");
    store.AddStringToObject(kTsyncJsonTimeBaseType.data(), kTsyncJsonTimeBaseTypeSynchronized.data());
    store.CloseObjectAndLeaveSubnode();
    auto& cfg = TimeBaseConfiguration::GetInstance();
    auto& c = cfg.GetConfigData("test");

    EXPECT_STREQ("test", c.name.c_str());
    EXPECT_EQ(1, c.id);
    EXPECT_EQ(TimeBaseConfigData::TimeBaseType::Synchronized, c.type);
    EXPECT_TRUE(c.referenced_timebase_name.empty());
    EXPECT_FALSE(store._parserTimeBaseObjectPending);
}

}  // namespace daemon_configparser_ut
}  // namespace testing
