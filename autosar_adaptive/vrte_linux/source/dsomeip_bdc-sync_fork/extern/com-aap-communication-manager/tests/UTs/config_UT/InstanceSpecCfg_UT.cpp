
// Unit Under Test
#define private public
#include "InstanceSpecCfg.cpp"
#undef private

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace config
{
namespace testing
{
TEST(InstanceSpecCfgTest, AddSpecifierEntry)
{
    auto& cfg = com::config::InstanceSpecCfg::get();
    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport1"),
                          ara::com::InstanceIdentifier("1"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 1);
    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport1"),
                          ara::com::InstanceIdentifier("2"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 1);
    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport1"),
                          ara::com::InstanceIdentifier("2"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 1);

    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport2"),
                          ara::com::InstanceIdentifier("11"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 2);
    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport2"),
                          ara::com::InstanceIdentifier("22"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 2);
    cfg.addSpecifierEntry(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport2"),
                          ara::com::InstanceIdentifier("22"));
    EXPECT_EQ(cfg.m_instanceMap.size(), 2);
}

TEST(InstanceSpecCfgTest, ResolveInstanceIDs_validSpecifier)
{
    // cfg has already entries from previous test
    auto& cfg   = com::config::InstanceSpecCfg::get();
    auto result = cfg.ResolveInstanceIDs(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport1"));
    if (result.HasValue())
    {
        auto& container = result.Value();
        EXPECT_EQ(container.size(), 2);
        for (auto identifier : container)
        {
            bool expectedIdentifier = (identifier == ara::com::InstanceIdentifier("1"))
                                      || (identifier == ara::com::InstanceIdentifier("2"));
            EXPECT_TRUE(expectedIdentifier);
        }
    }
    else
    {
        EXPECT_TRUE(false);
    }

    result = cfg.ResolveInstanceIDs(ara::core::InstanceSpecifier("exe1/RootSwComp/comp1/pport2"));
    if (result.HasValue())
    {
        auto& container = result.Value();
        EXPECT_EQ(container.size(), 2);
        for (auto identifier : container)
        {
            bool expectedIdentifier = (identifier == ara::com::InstanceIdentifier("11"))
                                      || (identifier == ara::com::InstanceIdentifier("22"));
            EXPECT_TRUE(expectedIdentifier);
        }
    }
    else
    {
        EXPECT_TRUE(false);
    }
}

TEST(InstanceSpecCfgTest, ResolveInstanceIDs_invalidSpecifier)
{
    auto& cfg   = com::config::InstanceSpecCfg::get();
    auto result = cfg.ResolveInstanceIDs(ara::core::InstanceSpecifier("exe2/RootSwComp/comp1/pport1"));
    if (!result.HasValue())
    {
        EXPECT_EQ(result.Error(), ara::com::ComErrc::kInstanceIDCouldNotBeResolved);
    }
    else
    {
        EXPECT_TRUE(false);
    }
}

TEST(InstanceSpecCfgTest, AraComRuntimeNamespace)
{
    auto result = ara::com::runtime::ResolveInstanceIDs(ara::core::InstanceSpecifier("not/existing"));
    ASSERT_FALSE(result.HasValue());
}

} // namespace testing
} // namespace config
} // namespace com
