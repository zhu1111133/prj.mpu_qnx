/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"
#include "ara/per/read_accessor.h"
#include "ara/per/read_write_accessor.h"
#include "ara/per/shared_handle.h"
#include "ara/per/unique_handle.h"

#include "tests/common/defined_helper.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class MockItem
{
public:
    MockItem() = default;
    ~MockItem() = default;
};

class BtNamespace : public ::testing::Test
{ };

/// @brief The SharedHandle() class resides in the ara::per namespace
TEST_F(BtNamespace, S1_SharedHandleInAraPerNamespace)
{
    // Check that SharedHandle() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::SharedHandle<MockItem>>::value);
}

/// @brief The UniqueHandle() class resides in the ara::per namespace
TEST_F(BtNamespace, S2_UniqueHandleInAraPerNamespace)
{
    // Check that UniqueHandle() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::UniqueHandle<MockItem>>::value);
}

/// @brief The PerException() class resides in the ara::per namespace
TEST_F(BtNamespace, S3_PerExceptionInAraPerNamespace)
{
    // Check that PerException() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::PerException>::value);
}

/// @brief The PerErrorDomain() class resides in the ara::per namespace
TEST_F(BtNamespace, S4_PerErrorDomainInAraPerNamespace)
{
    // Check that PerErrorDomain() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::PerErrorDomain>::value);
}

/// @brief The KeyValueStorage() class resides in the ara::per namespace
TEST_F(BtNamespace, S5_KeyValueStorageInAraPerNamespace)
{
    // Check that KeyValueStorage() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::KeyValueStorage>::value);
}

/// @brief The FileStorage() class resides in the ara::per namespace
TEST_F(BtNamespace, S6_FileStorageInAraPerNamespace)
{
    // Check that FileStorage() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::FileStorage>::value);
}

/// @brief The ReadAccessor() class resides in the ara::per namespace
TEST_F(BtNamespace, S7_ReadAccessorInAraPerNamespace)
{
    // Check that ReadAccessor() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::ReadAccessor>::value);
}

/// @brief The ReadWriteAccessor() class resides in the ara::per namespace
TEST_F(BtNamespace, S8_ReadWriteAccessorInAraPerNamespace)
{
    // Check that ReadWriteAccessor() is in the ara::per namespace
    EXPECT_TRUE(tests::common::is_defined<ara::per::ReadWriteAccessor>::value);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
