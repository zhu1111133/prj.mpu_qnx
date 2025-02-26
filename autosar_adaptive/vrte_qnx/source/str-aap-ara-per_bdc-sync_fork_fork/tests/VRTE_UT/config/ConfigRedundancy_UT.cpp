/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/redundancy.h"
#include "flatc/str_flatcfg_generated.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Return;

using ara::core::Result;
using ara::core::StringView;

using ara::per::PerErrc;

using RhT = STRFlatBuffer::PersistencyRedundancyHandling;
using RhScopeT = STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum;

using config::RedundancyHandling;
using config::RedundancyHandlingChecksum;
using config::RedundancyHandlingCrc;
using config::RedundancyHandlingHash;
using config::RedundancyHandlingMOutOfN;

/// @brief Test suite fixture.
class ConfigRedundancy_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    { }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    { }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    { }
};

/// @brief Storage redundancy scope is not set, using Storage as fallback.
TEST_F(ConfigRedundancy_UT, Scope_NotSetFallback)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope())
        .WillRepeatedly(
            Return(RhScopeT::PersistencyRedundancyHandlingScopeStorage));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.scope(), RedundancyHandling::Scope::STORAGE);
}

/// @brief Storage redundancy november is not set.
TEST_F(ConfigRedundancy_UT, November_NotSet)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement};

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(0));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, storageName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy mike is not set.
TEST_F(ConfigRedundancy_UT, Mike_NotSet)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 10 };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(0));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, storageName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy kind is not set.
TEST_F(ConfigRedundancy_UT, Kind_NotSet)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(nullptr));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy kind is an unknown value.
TEST_F(ConfigRedundancy_UT, Kind_Unknown)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "unknown" };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy kind is MOutOfN.
TEST_F(ConfigRedundancy_UT, Kind_MOutOfN)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope {};

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.kind(), RedundancyHandling::Kind::M_OUT_OF_N);
}

/// @brief Storage redundancy kind is Crc.
TEST_F(ConfigRedundancy_UT, Kind_Crc)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope {};

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.kind(), RedundancyHandling::Kind::CHECKSUM_CRC);
}

/// @brief Storage redundancy kind is Hash.
TEST_F(ConfigRedundancy_UT, Kind_Hash)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope {};

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.kind(), RedundancyHandling::Kind::CHECKSUM_HASH);
}

/// @brief Storage redundancy scope is an unknown value.
TEST_F(ConfigRedundancy_UT, Scope_Unknown)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { static_cast<RhScopeT>(10) };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy scope is Storage.
TEST_F(ConfigRedundancy_UT, Scope_Storage)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeStorage };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.scope(), RedundancyHandling::Scope::STORAGE);
}

/// @brief Storage redundancy scope is Element.
TEST_F(ConfigRedundancy_UT, Scope_Element)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(rh.scope(), RedundancyHandling::Scope::ELEMENT);
}

/// @brief Storage redundancy november is less than the minimum limit.
TEST_F(ConfigRedundancy_UT, November_TooSmall)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 0U };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy november is greater than the maximum limit.
TEST_F(ConfigRedundancy_UT, November_TooLarge)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 256U };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy mike is less than the minimum limit.
TEST_F(ConfigRedundancy_UT, Mike_TooSmall)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 10U };
    std::uint32_t mike { 0U };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(mike));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy mike is greater than november.
TEST_F(ConfigRedundancy_UT, Mike_LargerThanNovember)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 10U };
    std::uint32_t mike { 11U };
    ASSERT_GT(mike, november);

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(mike));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy mike is equal to november.
TEST_F(ConfigRedundancy_UT, Mike_EqualToNovember)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 10U };
    std::uint32_t mike { 10U };
    ASSERT_EQ(mike, november);

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(mike));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
}

/// @brief Storage redundancy november and mike with some edge cases.
TEST_F(ConfigRedundancy_UT, MikeNovember_EdgeCases)
{
    // helper type
    struct KvsMOutOfNCase
    {
        std::uint32_t mike {};
        std::uint32_t november {};
        bool will_succeed {};
    };

    // setup
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    KvsMOutOfNCase cases[] {
        {   .mike = 1U,   .november = 2U,  .will_succeed = true }, // minimum values, success
        {   .mike = 1U,   .november = 1U, .will_succeed = false }, // minimum values, failure (on november)
        {   .mike = 0U,   .november = 2U, .will_succeed = false }, // minimum values, failure (on mike)
        { .mike = 255U, .november = 255U,  .will_succeed = true }, // maximum values, success
        { .mike = 255U, .november = 266U, .will_succeed = false }, // maximum values, failure (on november)
        { .mike = 266U, .november = 255U, .will_succeed = false }, // maximum values, failure (on mike)
    };

    for (const auto& cs : cases)
    {
        // setup
        RhT prh;
        Result<void> resOut;

        // expectations
        EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
        EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
        EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(cs.november));
        EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(cs.mike));

        // test
        RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
        ASSERT_RESULT_SUCCESS(resOut);
        RedundancyHandlingMOutOfN rh_mn { utils::mocked, rh, kvsName, resOut };
        if (cs.will_succeed)
        {
            ASSERT_RESULT_SUCCESS(resOut);
            EXPECT_EQ(cs.mike, rh_mn.mike());
            EXPECT_EQ(cs.november, rh_mn.november());
            EXPECT_EQ(rh_mn.mike(), rh_mn.m());
            EXPECT_EQ(rh_mn.november(), rh_mn.n());
        }
        else
        {
            ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
        }
    }
}

/// @brief Storage redundancy algorithmFamily is not set.
TEST_F(ConfigRedundancy_UT, AlgorithmFamily_NotSet)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(nullptr));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingChecksum rh_chk { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy algorithmFamily is an unknown value.
TEST_F(ConfigRedundancy_UT, AlgorithmFamily_UnknownValue)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::string algorithm_family { "unknown" };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(&algorithm_family));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingChecksum rh_chk { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Storage redundancy algorithmFamily is a known value.
TEST_F(ConfigRedundancy_UT, AlgorithmFamily_KnownValues)
{
    // helper type
    struct KvsAlgorithmNameEnumPair
    {
        std::string name;
        RedundancyHandlingChecksum::AlgorithmFamily value {};
    };

    // setup
    StringView kvsName { "kvsName" };
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t length { 32 };
    KvsAlgorithmNameEnumPair pairs[] {
        {              "CRC_J1850",              RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850 },
        {        "CRC_CCITT_FALSE",        RedundancyHandlingChecksum::AlgorithmFamily::CRC_CCITT_FALSE },
        {           "CRC_ETHERNET",           RedundancyHandlingChecksum::AlgorithmFamily::CRC_ETHERNET },
        { "CRC_0x42F0E1EBA9EA3693", RedundancyHandlingChecksum::AlgorithmFamily::CRC_0x42F0E1EBA9EA3693 },
        {               "CRC_8H2F",               RedundancyHandlingChecksum::AlgorithmFamily::CRC_8H2F },
        {               "CRC_32P4",               RedundancyHandlingChecksum::AlgorithmFamily::CRC_32P4 }
    };

    for (const auto& af_pair : pairs)
    {
        // setup
        RhT prh;
        Result<void> resOut;

        // expectations
        EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
        EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
        EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(&af_pair.name));
        EXPECT_CALL(prh, crc_length()).WillRepeatedly(Return(length));

        // test
        RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
        ASSERT_RESULT_SUCCESS(resOut);
        RedundancyHandlingChecksum rh_chk { utils::mocked, rh, kvsName, resOut };
        ASSERT_RESULT_SUCCESS(resOut);
        EXPECT_EQ(af_pair.value, rh_chk.algorithmFamily());
    }
}

/// @note No checks for Storage redundancy length value because it's checked through the type system.

/// @brief RedundancyHandlingHash is not implemented. Cover all Kvs stuff.
TEST_F(ConfigRedundancy_UT, Hash_Everything)
{
    // setup
    RhT prh;
    StringView kvsName { "kvsName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::string algorithm_family { "CRC_J1850" };
    std::uint32_t algorithm_length { 32 };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(&algorithm_family));
    EXPECT_CALL(prh, crc_length()).WillRepeatedly(Return(algorithm_length));

    // test
    RedundancyHandling rh { utils::mocked, prh, kvsName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    RedundancyHandlingHash rh_hash { utils::mocked, rh, kvsName, resOut };
    ASSERT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtNotImplemented);
    EXPECT_EQ(rh_hash.initializationVectorLength(), 0);
}

/// @brief RedundancyHandling asMOutOfN success.
TEST_F(ConfigRedundancy_UT, AsMOutOfN_Success)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::uint32_t november { 10 };
    std::uint32_t mike { 5 };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(november));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(mike));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    auto mnOpt = rh.asMOutOfN();
    ASSERT_TRUE(mnOpt.has_value());
    EXPECT_EQ(mnOpt->kind(), RedundancyHandling::Kind::M_OUT_OF_N);
    EXPECT_EQ(mnOpt->scope(), RedundancyHandling::Scope::ELEMENT);
    EXPECT_EQ(mnOpt->mike(), mike);
    EXPECT_EQ(mnOpt->november(), november);
    EXPECT_EQ(mnOpt->mike(), mnOpt->m());
    EXPECT_EQ(mnOpt->november(), mnOpt->n());
}

/// @brief RedundancyHandling asMOutOfN but wrong kind.
TEST_F(ConfigRedundancy_UT, AsMOutOfN_WrongKind)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    auto mnOpt = rh.asMOutOfN();
    EXPECT_FALSE(mnOpt.has_value());
}

/// @brief RedundancyHandling asMOutOfN abort.
TEST_F(ConfigRedundancy_UT, AsMOutOfN_Abort)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, mn_n()).WillRepeatedly(Return(0));
    EXPECT_CALL(prh, mn_m()).WillRepeatedly(Return(0));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_DEATH(rh.asMOutOfN(), ".*");
}

/// @brief RedundancyHandling asCrc success.
TEST_F(ConfigRedundancy_UT, AsCrc_Success)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };
    std::string algorithm_family { "CRC_J1850" };
    std::uint32_t algorithm_length { 32 };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(&algorithm_family));
    EXPECT_CALL(prh, crc_length()).WillRepeatedly(Return(algorithm_length));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    auto crcOpt = rh.asCrc();
    ASSERT_TRUE(crcOpt.has_value());
    EXPECT_EQ(crcOpt->kind(), RedundancyHandling::Kind::CHECKSUM_CRC);
    EXPECT_EQ(crcOpt->scope(), RedundancyHandling::Scope::ELEMENT);
    EXPECT_EQ(crcOpt->algorithmFamily(), RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850);
    EXPECT_EQ(crcOpt->length(), 32);
}

/// @brief RedundancyHandling asCrc but wrong kind.
TEST_F(ConfigRedundancy_UT, AsCrc_WrongKind)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    auto crcOpt = rh.asCrc();
    EXPECT_FALSE(crcOpt.has_value());
}

/// @brief RedundancyHandling asCrc abort.
TEST_F(ConfigRedundancy_UT, AsCrc_Abort)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyCrc" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));
    EXPECT_CALL(prh, crc_algorithmFamily()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(prh, crc_length()).WillRepeatedly(Return(0));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_DEATH(rh.asCrc(), ".*");
}

/// @brief RedundancyHandling asHash but wrong kind.
TEST_F(ConfigRedundancy_UT, AsHash_WrongKind)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyMOutOfN" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeElement };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    auto hashOpt = rh.asHash();
    EXPECT_FALSE(hashOpt.has_value());
}

/// @brief RedundancyHandling asHash abort.
TEST_F(ConfigRedundancy_UT, AsHash_Abort)
{
    // setup
    RhT prh;
    StringView storageName { "storageName" };
    Result<void> resOut;
    std::string kind { "PersistencyRedundancyHash" };
    RhScopeT scope { RhScopeT::PersistencyRedundancyHandlingScopeStorage };

    // expectations
    EXPECT_CALL(prh, kind()).WillRepeatedly(Return(&kind));
    EXPECT_CALL(prh, scope()).WillRepeatedly(Return(scope));

    // test
    RedundancyHandling rh { utils::mocked, prh, storageName, resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_DEATH(rh.asHash(), ".*");
}

/// @brief RedundancyHandling mocked constructors (not forwarding ones).
TEST_F(ConfigRedundancy_UT, MockedConstructors)
{
    // test
    RedundancyHandling rh { utils::mocked };
    RedundancyHandlingMOutOfN rh_mn { utils::mocked };
    RedundancyHandlingChecksum rh_chk { utils::mocked };
    RedundancyHandlingCrc rh_crc { utils::mocked };
    RedundancyHandlingHash rh_hash { utils::mocked };
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
