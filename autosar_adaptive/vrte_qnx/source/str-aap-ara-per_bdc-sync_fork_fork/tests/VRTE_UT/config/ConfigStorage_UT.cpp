/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/storage.h"

#include "tests/common/result_helper.h"

#include <ara/core/vector.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Vector;

using config::RedundancyGranularity;
using config::RedundancyHandling;
using config::Storage;
using config::StorageUpdateStrategy;


/// @brief Mock derived class so we can test config::Storage internals
/// @note  This is not necessary for any other test, so we don't put it in the mocks directory.
class MockedStorage
    : public Storage, ::testing::internal::StrictMockImpl<MockedStorage>
{
public:
    // only mock the abstract methods, we want to test the behaviour of the non-abstract methods
    MOCK_METHOD(bool, readable, (), (const, noexcept, override));
    MOCK_METHOD(bool, writable, (), (const, noexcept, override));
    MOCK_METHOD(StorageUpdateStrategy, updateStrategy, (), (const, noexcept, override));
    MOCK_METHOD(RedundancyGranularity, redundancy, (), (const, noexcept, override));
    MOCK_METHOD(std::uint64_t, maximumAllowedSize, (), (const, noexcept, override));
    MOCK_METHOD(std::uint32_t, minimumSustainedSize, (), (const, noexcept, override));
    MOCK_METHOD(StringView, name, (), (const, noexcept, override));
    MOCK_METHOD(const InstanceSpecifier&, specifier, (), (const, noexcept, override));
    MOCK_METHOD(Span<const RedundancyHandling>, redundancyHandlings, (), (const, noexcept, override));
    MOCK_METHOD(Optional<RedundancyHandling>, redundancyHandling, (RedundancyHandling::Kind), (const, noexcept, override));
    MOCK_METHOD(Span<const StringView>, deploymentUris, (), (const, noexcept, override));
    // don't mock mainDeploymentUri; not abstract
    MOCK_METHOD(StringView, version, (), (const, noexcept, override));
};


/// @brief Test suite fixture.
class ConfigStorage_UT : public ::testing::Test
{};


/// @brief mainDeploymentUri() returns the first element of deploymentUris().
TEST_F(ConfigStorage_UT, MainDeploymentUri_UsesDeploymentUrisFront)
{
    // setup
    MockedStorage mockedStorage;
    const Storage& storage = mockedStorage;
    Vector<StringView> uris { "hello", "world" };

    // expectations
    EXPECT_CALL(mockedStorage, deploymentUris()).WillRepeatedly(Return(uris));

    // test
    StringView mainUri = storage.mainDeploymentUri();
    EXPECT_EQ(mainUri, uris.front());
    EXPECT_EQ(mainUri.data(), uris.front().data());
}

/// @brief operator< with other Storage compares using name().
TEST_F(ConfigStorage_UT, CompareLtWithStorageUsesName)
{
    // setup
    MockedStorage mockedStorageA;
    MockedStorage mockedStorageB;
    const Storage& storageA = mockedStorageA;
    const Storage& storageB = mockedStorageB;
    StringView nameA = "abc";
    StringView nameB = "hello";

    // expectations
    EXPECT_CALL(mockedStorageA, name()).WillRepeatedly(Return(nameA));
    EXPECT_CALL(mockedStorageB, name()).WillRepeatedly(Return(nameB));

    // test
    EXPECT_TRUE(mockedStorageA < mockedStorageB);
    EXPECT_FALSE(mockedStorageB < mockedStorageA);
    EXPECT_FALSE(mockedStorageA < mockedStorageA);
    EXPECT_FALSE(mockedStorageB < mockedStorageB);
}

/// @brief operator< with StringView compares using name().
TEST_F(ConfigStorage_UT, CompareLtWithStringViewUsesName)
{
    // setup
    MockedStorage mockedStorage;
    const Storage& storage = mockedStorage;
    StringView name = "abc";

    // expectations
    EXPECT_CALL(mockedStorage, name()).WillRepeatedly(Return(name));

    // test
    StringView cmpName = "hello";
    EXPECT_TRUE(mockedStorage < cmpName);
    EXPECT_FALSE(cmpName < mockedStorage);
}

/// @brief operator< with InstanceSpecifier compares using specifier().
TEST_F(ConfigStorage_UT, CompareLtWithInstanceSpecifierUsesSpecifier)
{
    // setup
    MockedStorage mockedStorage;
    const Storage& storage = mockedStorage;
    InstanceSpecifier spec { "abc" };

    // expectations
    EXPECT_CALL(mockedStorage, specifier()).WillRepeatedly(ReturnRef(spec));

    // test
    InstanceSpecifier cmpSpec { "hello" };
    EXPECT_TRUE(mockedStorage < cmpSpec);
    EXPECT_FALSE(cmpSpec < mockedStorage);
}


/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
