/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/ccrc.h"
#include "utils/ccrc_factory.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/result.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <iostream>
#include <memory>

using utils::CCrc0x42F0E1EBA9EA3693;
using utils::CCrc32P4;
using utils::CCrc8H2F;
using utils::CCrcCCITFalse;
using utils::CCrcEthernet;
using utils::CCrcFactory;
using utils::CCrcJ1850;
using utils::CICrc;
using utils::CrcAlgo;

using ara::per::PerErrc;

using ::testing::_;
using ::testing::Return;

class CCrcFactoryTest : public ::testing::Test
{

protected:
    void
    SetUp() override
    {
        m_factory = std::make_shared<CCrcFactory>();
    }

    void
    TearDown() override
    {
        m_factory = nullptr;
    }

    std::shared_ptr<CCrcFactory> m_factory;
};

namespace ccrc_factory_ut
{

/// @brief Tests that the ccrc factories return the correct ccrc object,
/// and the result of the algorithm is correct.
///
/// @page CCRCFactoryUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CCrCFactory_UT
///      :id: TS_UT_CCRC_FACTORY
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  CCrCFactory implementations together with its Functions are tested.
///
///  **Test Overview:**
///
///  Checks all CCrc factories return the correct CRC object, and checks that
///  the result of the algorithm is correct.
/// @endverbatim
/// @}

TEST_F(CCrcFactoryTest, CRC_J1850)
{
    constexpr std::size_t len = 8;
    constexpr CrcAlgo algo = CrcAlgo::CRC_J1850;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrcJ1850> algorithm = std::dynamic_pointer_cast<CCrcJ1850>(ptr.Value());
    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 100U);
}

TEST_F(CCrcFactoryTest, CRC_8H2F)
{
    constexpr std::size_t len = 8;
    constexpr CrcAlgo algo = CrcAlgo::CRC_8H2F;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrc8H2F> algorithm = std::dynamic_pointer_cast<CCrc8H2F>(ptr.Value());
    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 123U);
}

TEST_F(CCrcFactoryTest, CRC_CCITT_FALSE)
{
    constexpr std::size_t len = 16;
    constexpr CrcAlgo algo = CrcAlgo::CRC_CCITT_FALSE;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrcCCITFalse> algorithm = std::dynamic_pointer_cast<CCrcCCITFalse>(ptr.Value());

    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 134U);
}

TEST_F(CCrcFactoryTest, CRC_ETHERNET)
{
    constexpr std::size_t len = 32;
    constexpr CrcAlgo algo = CrcAlgo::CRC_ETHERNET;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrcEthernet> algorithm = std::dynamic_pointer_cast<CCrcEthernet>(ptr.Value());
    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 145U);
}

TEST_F(CCrcFactoryTest, CRC_32P4)
{
    constexpr std::size_t len = 32;
    constexpr CrcAlgo algo = CrcAlgo::CRC_32P4;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrc32P4> algorithm = std::dynamic_pointer_cast<CCrc32P4>(ptr.Value());
    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 156U);
}

TEST_F(CCrcFactoryTest, CRC_0x42)
{
    constexpr std::size_t len = 64;
    constexpr CrcAlgo algo = CrcAlgo::CRC_0x42F0E1EBA9EA3693;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_TRUE(ptr);
    std::shared_ptr<CCrc0x42F0E1EBA9EA3693> algorithm = std::dynamic_pointer_cast<CCrc0x42F0E1EBA9EA3693>(ptr.Value());

    auto result = algorithm->calc(0, 8, 234, false);

    ASSERT_TRUE(result);
    EXPECT_EQ(*result, 167U);
}

TEST_F(CCrcFactoryTest, NotSupported)
{
    // use invalid enum value, because all labelled values are supported
    constexpr std::size_t len = 32;
    constexpr auto algo = static_cast<CrcAlgo>(-1);

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_FALSE(ptr);
    EXPECT_EQ(ptr.Error(), PerErrc::kExtGeneric);
}

TEST_F(CCrcFactoryTest, LengthMismatch)
{
    constexpr std::size_t len = 16;
    constexpr CrcAlgo algo = CrcAlgo::CRC_J1850;

    ara::core::Result<std::shared_ptr<CICrc>> ptr = m_factory->create(len, algo);

    ASSERT_FALSE(ptr);
    EXPECT_EQ(ptr.Error(), PerErrc::kExtParameter);
}

}  // namespace ccrc_factory_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
