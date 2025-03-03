// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gtest/gtest.h>

#define private public
// Class under test
#include "JsonStore.h"
// Get access to time base configuration to clear it
#include "TimeBaseConfiguration.h"
#undef private
#include "ara/core/abort.h"

using namespace ara::tsync;

static const int TEST_EXIT_CODE = 42;

class JsonStoreTestFixture : public ::testing::Test {
   protected:
    void SetUp() override {
        ara::core::SetAbortHandler(&DeathTestAbortHandler);
    }

    void TearDown() override {
        // Clear configurations after test case
        ara::tsync::TimeBaseConfiguration::GetInstance()._configurations.clear();
        ara::core::SetAbortHandler(nullptr);
    }

    JsonStore json_store_;
    static void DeathTestAbortHandler() noexcept;
};

void JsonStoreTestFixture::DeathTestAbortHandler() noexcept {
    std::exit(TEST_EXIT_CODE);
}

namespace testing {
namespace daemon_jsonstore_ut {

// Test whether CreateAndEnterSubnodeArrayToObject will return true if the input data is valid and array is not
// entered yet.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeArrayToObject_SuccessCase_ReturnsTrue) {
    // Arrange
    char name[] = "timebases";

    // Act
    auto res = json_store_.CreateAndEnterSubnodeArrayToObject(name);

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CreateAndEnterSubnodeArrayToObject will exit with failure if name is invalid.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeArrayToObject_InvalidName_Dies) {
    // Arrange
    char name[] = "invalid";

    // Act and assert
    ASSERT_EXIT(json_store_.CreateAndEnterSubnodeArrayToObject(name), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "is not part of timebase configuration");
}

// Test whether CreateAndEnterSubnodeArrayToObject will exit with failure if array will be entered more than once.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeArrayToObject_ArrayAlreadyEntered_Dies) {
    // Arrange
    char name[] = "timebases";
    json_store_.CreateAndEnterSubnodeArrayToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.CreateAndEnterSubnodeArrayToObject(name), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "is not part of timebase configuration");
}

// Test whether CreateAndEnterSubnodeArrayToArray will return true.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeArrayToArray_SuccessCase_ReturnsTrue) {
    // Act
    auto res = json_store_.CreateAndEnterSubnodeArrayToArray();

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CreateAndEnterSubnodeObjectToObject will return true in case if not inside the object yet.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeObjectToObject_SuccessCase_ReturnsTrue) {
    // Arrange
    char name[] = "object";

    // Act
    auto res = json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CreateAndEnterSubnodeObjectToObject will exit with failure if object will be entered more than once.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeObjectToObject_ObjectAlreadyEntered_Dies) {
    // Arrange
    char name[] = "object";
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.CreateAndEnterSubnodeObjectToObject(name), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "is not part of timebase configuration");
}

// Test whether CreateAndEnterSubnodeObjectToArray will return true if the array was entered before and object not
// opened.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeObjectToArray_SuccessCase_ReturnsTrue) {
    // Arrange
    char name[] = "timebases";
    // Open array
    json_store_.CreateAndEnterSubnodeArrayToObject(name);

    // Act
    auto res = json_store_.CreateAndEnterSubnodeObjectToArray();

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CreateAndEnterSubnodeObjectToArray will exit with failure if array was not opened before.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeObjectToArray_ArrayNotOpened_Dies) {
    // Act and assert
    ASSERT_EXIT(json_store_.CreateAndEnterSubnodeObjectToArray(), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "timebases can only be specified as part of the timebases array");
}

// Test whether CreateAndEnterSubnodeObjectToArray will exit with failure if object already pending.
TEST_F(JsonStoreTestFixture, CreateAndEnterSubnodeObjectToArray_ObjectEnteredTwice_Dies) {
    // Arrange
    char name[] = "timebases";
    // Open array
    json_store_.CreateAndEnterSubnodeArrayToObject(name);
    // Open object
    json_store_.CreateAndEnterSubnodeObjectToArray();

    // Act and assert
    ASSERT_DEATH(json_store_.CreateAndEnterSubnodeObjectToArray(), "timebases do not have array members");
}

// Test whether AddStringToArray will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddStringToArray_AnyValue_Dies) {
    // Arrange
    char value[] = "123";

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToArray(value), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected value");
}

// Test whether AddBoolToArray will exit with failure with true for value.
TEST_F(JsonStoreTestFixture, AddBoolToArray_ValueTrue_Dies) {
    // Arrange
    auto value = true;

    // Act and assert
    ASSERT_EXIT(json_store_.AddBoolToArray(value), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected value");
}

// Test whether AddBoolToArray will exit with failure with false for value.
TEST_F(JsonStoreTestFixture, AddBoolToArray_ValueFalse_Dies) {
    // Arrange
    auto value = false;

    // Act and assert
    ASSERT_EXIT(json_store_.AddBoolToArray(value), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected value");
}

// Test whether AddDoubleToArray will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddDoubleToArray_AnyValue_Dies) {
    // Arrange
    auto value = 4.2;

    // Act and assert
    ASSERT_EXIT(json_store_.AddDoubleToArray(value), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected value");
}

// Test whether AddInt32ToArray will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddInt32ToArray_AnyValue_Dies) {
    // Arrange
    auto value = 42;

    // Act and assert
    ASSERT_EXIT(json_store_.AddInt32ToArray(value), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected value");
}

// Test whether AddNullToArray will exit with failure.
TEST_F(JsonStoreTestFixture, AddNullToArray_AnyValue_Dies) {
    // Act and assert
    ASSERT_EXIT(json_store_.AddNullToArray(), ::testing::ExitedWithCode(TEST_EXIT_CODE), "Unexpected call");
}

// Test whether AddBoolToObject will exit with failure for value equal to true.
TEST_F(JsonStoreTestFixture, AddBoolToObject_ValueTrue_Dies) {
    // Arrange
    auto value = true;
    char name[] = "test";

    // Act and assert
    ASSERT_EXIT(json_store_.AddBoolToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected value");
}

// Test whether AddBoolToObject will exit with failure for value equal to false.
TEST_F(JsonStoreTestFixture, AddBoolToObject_ValueFalse_Dies) {
    // Arrange
    auto value = false;
    char name[] = "test";

    // Act and assert
    ASSERT_EXIT(json_store_.AddBoolToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected value");
}

// Test whether AddDoubleToObject will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddDoubleToObject_AnyValue_Dies) {
    // Arrange
    auto value = 4.2;
    char name[] = "test";

    // Act and assert
    ASSERT_EXIT(json_store_.AddDoubleToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected value");
}

// Test whether AddInt32ToObject will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddInt32ToObject_AnyValue_Dies) {
    // Arrange
    auto value = 42;
    char name[] = "test";

    // Act and assert
    ASSERT_EXIT(json_store_.AddInt32ToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected value");
}

// Test whether AddNullToObject will exit with failure for any value.
TEST_F(JsonStoreTestFixture, AddNullToObject_AnyValue_Dies) {
    // Arrange
    char name[] = "test";

    // Act and assert
    ASSERT_EXIT(json_store_.AddNullToObject(name), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected call for test");
}

// Test whether AddStringToObject will exit with failure if object was not entered before.
TEST_F(JsonStoreTestFixture, AddStringToObject_ObjectNotEntered_Dies) {
    // Arrange
    char name[] = "test";
    char value[] = "value";

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected call");
}

// Test whether AddStringToObject will exit with failure if name object is invalid.
TEST_F(JsonStoreTestFixture, AddStringToObject_ObjectNameInvalid_Dies) {
    // Arrange
    char name[] = "invalid";
    char value[] = "value";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "invalid is not part of a timebase configuration");
}

// Test whether AddStringToObject will return true and contains valid data in case if passed data for type object and
// object was opened before.
TEST_F(JsonStoreTestFixture, AddStringToObject_ValidDataTypeSynchronizedObject_ReturnTrue) {
    // Arrange
    char name[] = "type";
    char value[] = "synchronized";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act
    auto res = json_store_.AddStringToObject(name, value);

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(json_store_._currenTimeBaseConfig.type, TimeBaseConfigData::TimeBaseType::Synchronized);
}

// Test whether AddStringToObject will return true and contains valid data in case if passed data for type object and
// object was opened before.
TEST_F(JsonStoreTestFixture, AddStringToObject_ValidDataTypeOffsetObject_ReturnTrue) {
    // Arrange
    char name[] = "type";
    char value[] = "offset";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act
    auto res = json_store_.AddStringToObject(name, value);

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(json_store_._currenTimeBaseConfig.type, TimeBaseConfigData::TimeBaseType::Offset);
}

// Test whether AddStringToObject will return true and contains valid data in case if passed data for type object and
// object was opened before.
TEST_F(JsonStoreTestFixture, AddStringToObject_InvalidDataTypeObject_Dies) {
    // Arrange
    char name[] = "type";
    char value[] = "invalid";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unknown timebase type");
}

// Test whether AddStringToObject will exit with failure if timebase name was to short.
TEST_F(JsonStoreTestFixture, AddStringToObject_TimebaseNameToShort_Dies) {
    // Arrange
    char name[] = "name";
    char value[] = "t";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "The name of the time base is too short! It must be longer than two characters.");
}

// Test whether AddStringToObject will exit with failure if timebase name starts with a "/"".
TEST_F(JsonStoreTestFixture, AddStringToObject_TimebaseNameHasLeadingSlash_Dies) {
    // Arrange
    char name[] = "name";
    char value[] = "/t";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "The configured name of a timebase cannot start with a \"/\"!");
}

// Test whether AddStringToObject will exit with failure if timebase name ends with a "/"".
TEST_F(JsonStoreTestFixture, AddStringToObject_TimebaseNameHasSlashAtTheEnd_Dies) {
    // Arrange
    char name[] = "name";
    char value[] = "t/";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "The configured name of a timebase cannot end with a \"/\"!");
}

// Test whether AddStringToObject will exit with failure if timebase was already defined.
TEST_F(JsonStoreTestFixture, AddStringToObject_TimebaseAlreadyDefined_Dies) {
    // Arrange
    char name[] = "name";
    char value[] = "timebase_master";
    uint16_t id = 1;
    TimeBaseConfigData::TimeBaseType type = TimeBaseConfigData::TimeBaseType::Synchronized;

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);
    // Add configuration with this name
    TimeBaseConfiguration::GetInstance().AddConfigData({value, id, type, ""});

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "has been defined more than once");
}

// Test whether AddStringToObject will return true and contains valid timebase name for valid case.
TEST_F(JsonStoreTestFixture, AddStringToObject_ValidDataTimebaseName_ReturnTrue) {
    // Arrange
    char name[] = "name";
    char value[] = "timebase_master";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act
    auto res = json_store_.AddStringToObject(name, value);

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(json_store_._currenTimeBaseConfig.name, value);
}

// Test whether AddStringToObject will die if an out of range timebase id is given.
TEST_F(JsonStoreTestFixture, AddStringToObject_InvalidDataTimebaseId_Dies) {
    // Arrange
    char name[] = "id";
    char value[] = "-1";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act and assert
    ASSERT_EXIT(json_store_.AddStringToObject(name, value), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "id is outside of the valid range");
}

// Test whether AddStringToObject will return true and contains valid data in case if passed data for ref object
// TODO: This test case is a placeholder and might need to be modified after introducing offset timebases
TEST_F(JsonStoreTestFixture, AddStringToObject_ValidDataTimebaseReference_ReturnTrue) {
    // Arrange
    char name[] = "ref";
    char value[] = "timebase_name";

    // Enter object
    json_store_.CreateAndEnterSubnodeObjectToObject(name);

    // Act
    auto res = json_store_.AddStringToObject(name, value);

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_STREQ(json_store_._currenTimeBaseConfig.referenced_timebase_name.c_str(), value);
}

// Test whether CloseArrayAndLeaveSubnode will return true if array was entered before.
TEST_F(JsonStoreTestFixture, CloseArrayAndLeaveSubnode_ArrayEnteredBefore_ReturnTrue) {
    // Arrange
    json_store_.CreateAndEnterSubnodeArrayToObject("timebases");

    // Act
    auto res = json_store_.CloseArrayAndLeaveSubnode();

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CloseArrayAndLeaveSubnode will exit with failure if array was not opened before.
TEST_F(JsonStoreTestFixture, CloseArrayAndLeaveSubnode_ArrayNotOpened_Dies) {
    // Act and assert
    ASSERT_EXIT(json_store_.CloseArrayAndLeaveSubnode(), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected call, timebase array not opened");
}

// Test whether CloseObjectAndLeaveSubnode will exit with failure if object was not opened before.
TEST_F(JsonStoreTestFixture, CloseObjectAndLeaveSubnode_ObjectNotOpened_Dies) {
    // Arrange
    // Enter array
    json_store_.CreateAndEnterSubnodeArrayToObject("timebases");

    // Act and assert
    ASSERT_EXIT(json_store_.CloseObjectAndLeaveSubnode(), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected call, no pending timebase data");
}

// Test whether CloseObjectAndLeaveSubnode will exit with failure if no timebase data is pending to be parsed.
TEST_F(JsonStoreTestFixture, CloseObjectAndLeaveSubnode_NoPendingTimeBaseData_Dies) {
    // Arrange
    // Enter array
    json_store_.CreateAndEnterSubnodeArrayToObject("timebases");
    json_store_._parserTimeBaseObjectPending = false;

    // Act and assert
    ASSERT_EXIT(json_store_.CloseObjectAndLeaveSubnode(), ::testing::ExitedWithCode(TEST_EXIT_CODE),
                "Unexpected call, no pending timebase data");
}

// Test whether CloseObjectAndLeaveSubnode will return true in case if array not opened.
TEST_F(JsonStoreTestFixture, CloseObjectAndLeaveSubnode_ArrayNotOpened_ReturnTrue) {
    // Act
    auto res = json_store_.CloseObjectAndLeaveSubnode();

    // Assert
    ASSERT_EQ(res, true);
}

// Test whether CloseObjectAndLeaveSubnode will return true and store config for success case.
TEST_F(JsonStoreTestFixture, CloseObjectAndLeaveSubnode_SuccessCase_ReturnTrueAndStoreConfig) {
    // Arrange
    // Enter array
    char name[] = "name";
    char type[] = "type";
    char value_name[] = "timebase_master";
    char value_type[] = "synchronized";

    // Enter object
    json_store_.CreateAndEnterSubnodeArrayToObject("timebases");
    json_store_.CreateAndEnterSubnodeObjectToObject(name);
    json_store_.AddStringToObject(name, value_name);
    json_store_.AddStringToObject(type, value_type);

    // Act
    auto res = json_store_.CloseObjectAndLeaveSubnode();

    // Assert
    ASSERT_EQ(res, true);
    auto& configs = ara::tsync::TimeBaseConfiguration::GetInstance()._configurations;
    ASSERT_EQ(configs.size(), 1);
    ASSERT_EQ(configs[value_name].name, value_name);
    ASSERT_EQ(configs[value_name].type, TimeBaseConfigData::TimeBaseType::Synchronized);
}

}  // namespace daemon_jsonstore_ut
}  // namespace testing
