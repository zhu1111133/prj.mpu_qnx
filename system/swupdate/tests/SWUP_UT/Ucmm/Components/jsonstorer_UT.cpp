

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/jsonstorerr_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "jsonstore.hpp"
#include "persistence.hpp"
#include "fileUtility.hpp"
#include "ucmmpath.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw;
using namespace bosch::bsw::ucmm::mnf_parser;
using bosch::bsw::ucmm::mnf_parser::JsonStorer;
using namespace bosch::bsw::swupdate::per;

// Test fixture for JsonStore class
class JsonStorerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        STUB;
        // Set up any necessary objects or variables
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};

        jsonstorer = std::make_unique<JsonStorer>(*parameterRef);
    }

    void TearDown() override
    {
        STUB;
        // Clean up any objects or variables
        jsonstorer.reset();
        logger.reset();
        persistence.reset();
        dataMgr.reset();
        delete parameterRef;
    }

    ComponentParameterRef* parameterRef{nullptr};
    std::unique_ptr<JsonStorer> jsonstorer{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    Persistence::Ptr persistence{nullptr};
};

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_PREFIX_UCM)
{
    // Set the appropriate parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_PREFIX);

    // Call the function under test
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("ucm");

    // Verify that the function returns true
    ASSERT_TRUE(result);

    // Verify that the parser state is correctly advanced
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCM_ARRAY);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_PREFIX_driverNotification)
{
    // Set the appropriate parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_PREFIX);

    // Call the function under test and validate with other test cases
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("driverNotification");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_ARRAY);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_PREFIX_ucmMasterFallback)
{
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("ucmMasterFallback");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCMM_FALLBACK_ARRAY);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_PREFIX_rolloutQualification)
{
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("rolloutQualification");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_UCM_PROCESSING_OBJECT_softwarePackageStep)
{
    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT;
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("softwarePackageStep");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);

    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT;
    result = jsonstorer->CreateAndEnterSubnodeArrayToObject("not softwarePackageStep");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_SOFTWARE_PACKAGE_STEP_OBJECT_transfer)
{
    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT;
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("transfer");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_TRANSFER_ARRAY);

    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT;
    result = jsonstorer->CreateAndEnterSubnodeArrayToObject("not transfer");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_STATE_TRANSFER_OBJECT_transfer)
{
    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_TRANSFER_OBJECT;
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("transfer");
    ASSERT_TRUE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_TRANSFER_ARRAY);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeArrayToObject_invalid)
{
    // Call the function under test with mismatched parser state, verify that it returns false and generates log output
    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_ARRAY;
    bool result = jsonstorer->CreateAndEnterSubnodeArrayToObject("ucm");
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeObjectToObject)
{
    // Call the function under test
    bool result = jsonstorer->CreateAndEnterSubnodeObjectToObject("name");

    // Verify the expected behavior
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, CreateAndEnterSubnodeObjectToArray)
{
    // Test for valid parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_OBJECT);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_UCM_PROCESSING_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_TRANSFER_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_TRANSFER_OBJECT);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_PREFIX);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_PREFIX);

    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_ARRAY);
    ASSERT_TRUE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_OBJECT);

    // Test for invalid parser state
    jsonstorer->m_parser_state = (static_cast<JsonStorer::ParserState>(100));
    ASSERT_FALSE(jsonstorer->CreateAndEnterSubnodeObjectToArray());
}

TEST_F(JsonStorerTest, AddStringToArray_WithValidParserState)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SAFETY_POLICY_ARRAY);

    // Set the expectation for AddSafetyPolicyValue
    const char* value = "Value";
    // EXPECT_CALL(*mockConfigStorer, AddSafetyPolicyValue(value));

    // Call the AddStringToArray function
    bool result = jsonstorer->AddStringToArray(value);

    // Check the result
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddStringToArray_WithInvalidParserState)
{
    // Set an invalid parser state
    jsonstorer->m_parser_state = (static_cast<JsonStorer::ParserState>(100));

    // Call the AddStringToArray function
    const char* value = "Value";
    bool result = jsonstorer->AddStringToArray(value);

    // Check that the result is false
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, AddStringToObject_Process)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT);

    // Set the expectation for AddProcessValue
    const char* name = "process";
    const char* value = "Value";

    bool result = jsonstorer->AddStringToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_process";
    result = jsonstorer->AddStringToObject(name1, value);
    ASSERT_TRUE(result);

    jsonstorer->m_parser_state = JsonStorer::ParserState::STATE_UCM_ARRAY;
    result = jsonstorer->AddStringToObject(name, value);
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, AddStringToObject_notificationState)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_OBJECT);

    // Set the expectation for AddProcessValue
    const char* name = "notificationState";
    const char* value = "Value";

    bool result = jsonstorer->AddStringToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_notificationState";
    result = jsonstorer->AddStringToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddStringToObject_ucm)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT);

    // Set the expectation for AddProcessValue
    const char* name = "ucm";
    const char* value = "Value";

    bool result = jsonstorer->AddStringToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_ucm";
    result = jsonstorer->AddStringToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddStringToObject_storing)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_TRANSFER_OBJECT);

    // Set the expectation for AddProcessValue
    const char* name = "storing";
    const char* value = "Value";

    bool result = jsonstorer->AddStringToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_storing";
    result = jsonstorer->AddStringToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddStringToObject_name)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_OBJECT);

    // Set the expectation for AddProcessValue
    const char* name = "name";
    const char* value = "Value";

    bool result = jsonstorer->AddStringToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_name";
    result = jsonstorer->AddStringToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddBoolToObject_ActivationSwitch)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_OBJECT);

    // Set the expectation for AddActivationSwitchValue
    const char* name = "activationSwitch";
    bool value = true;

    bool result = jsonstorer->AddBoolToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_activationSwitch";
    result = jsonstorer->AddBoolToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddBoolToObject_approvalRequired)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_OBJECT);

    // Set the expectation for AddActivationSwitchValue
    const char* name = "approvalRequired";
    bool value = true;

    bool result = jsonstorer->AddBoolToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_approvalRequired";
    result = jsonstorer->AddBoolToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddBoolToObject_notexist)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SAFETY_POLICY_ARRAY);

    // Set the expectation for AddActivationSwitchValue
    const char* name = "notexist";
    bool value = true;

    // Call the AddBoolToObject function
    bool result = jsonstorer->AddBoolToObject(name, value);

    // Check the result
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, AddDoubleToObject_estimatedDurationOfCampaign)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_PREFIX);

    // Set the expectation for AddSoftwarePackageSizeValue
    const char* name = "estimatedDurationOfCampaign";
    double value = 10.5;

    bool result = jsonstorer->AddDoubleToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_estimatedDurationOfCampaign";
    result = jsonstorer->AddDoubleToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddDoubleToObject_SoftwarePackageSize)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_OBJECT);

    // Set the expectation for AddSoftwarePackageSizeValue
    const char* name = "size";
    double value = 10.5;

    bool result = jsonstorer->AddDoubleToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_size";
    result = jsonstorer->AddDoubleToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddDoubleToObject_notexist)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_UCM_PROCESSING_ARRAY);

    // Set the expectation for AddSoftwarePackageSizeValue
    const char* name = "notexist";
    double value = 10.5;
    // EXPECT_CALL(*mockConfigStorer, AddSoftwarePackageSizeValue(value));

    // Call the AddDoubleToObject function
    bool result = jsonstorer->AddDoubleToObject(name, value);

    // Check the result
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, AddInt32ToObject_SoftwarePackageSize)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_OBJECT);

    // Set the expectation for AddSoftwarePackageSizeValue
    const char* name = "size";
    int32_t value = 1024;
    bool result = jsonstorer->AddInt32ToObject(name, value);
    ASSERT_TRUE(result);

    const char* name1 = "not_size";
    result = jsonstorer->AddInt32ToObject(name1, value);
    ASSERT_TRUE(result);
}

TEST_F(JsonStorerTest, AddInt32ToObject_notexist)
{
    // Set the parser state
    jsonstorer->m_parser_state = (JsonStorer::ParserState::STATE_UCM_PROCESSING_ARRAY);

    // Set the expectation for AddSoftwarePackageSizeValue
    const char* name = "notexist";
    int32_t value = 1024;
    // EXPECT_CALL(*mockConfigStorer, AddSoftwarePackageSizeValue(value));

    // Call the AddInt32ToObject function
    bool result = jsonstorer->AddInt32ToObject(name, value);

    // Check the result
    ASSERT_FALSE(result);
}

TEST_F(JsonStorerTest, CloseArrayAndLeaveSubnode_ValidState)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_SAFETY_POLICY_ARRAY);

    // Call the CloseArrayAndLeaveSubnode function
    bool result = jsonstorer->CloseArrayAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SAFETY_POLICY_ARRAY);
}

TEST_F(JsonStorerTest, CloseArrayAndLeaveSubnode_ROLLOUT_QUALIFICATION_OBJECT)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT);

    // Call the CloseArrayAndLeaveSubnode function
    bool result = jsonstorer->CloseArrayAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_OBJECT);
}

TEST_F(JsonStorerTest, CloseArrayAndLeaveSubnode_notexist)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_TRANSFER_OBJECT);

    // Call the CloseArrayAndLeaveSubnode function
    bool result = jsonstorer->CloseArrayAndLeaveSubnode();

    // Check the result
    ASSERT_FALSE(result);
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_TRANSFER_OBJECT);
}

TEST_F(JsonStorerTest, CloseObjectAndLeaveSubnode_ValidState)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT);

    // Call the CloseObjectAndLeaveSubnode function
    bool result = jsonstorer->CloseObjectAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCM_PROCESSING_OBJECT);
}

TEST_F(JsonStorerTest, CloseObjectAndLeaveSubnode_DRIVER_NOTIFICATION_ARRAY)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_ARRAY);

    // Call the CloseObjectAndLeaveSubnode function
    bool result = jsonstorer->CloseObjectAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_DRIVER_NOTIFICATION_ARRAY);
}

TEST_F(JsonStorerTest, CloseObjectAndLeaveSubnode_ROLLOUT_QUALIFICATION_ARRAY)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY);

    // Call the CloseObjectAndLeaveSubnode function
    bool result = jsonstorer->CloseObjectAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_ROLLOUT_QUALIFICATION_ARRAY);
}

TEST_F(JsonStorerTest, CloseObjectAndLeaveSubnode_SOFTWARE_PACKAGE_STEP_ARRAY)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);

    // Call the CloseObjectAndLeaveSubnode function
    bool result = jsonstorer->CloseObjectAndLeaveSubnode();

    // Check the result
    ASSERT_TRUE(result);
    // Assert that the parser state has been popped
    ASSERT_NE(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_SOFTWARE_PACKAGE_STEP_ARRAY);
}

TEST_F(JsonStorerTest, CloseObjectAndLeaveSubnode_notexist)
{
    // Set the parser state
    jsonstorer->push_state(JsonStorer::ParserState::STATE_UCM_PROCESSING_ARRAY);

    // Call the CloseObjectAndLeaveSubnode function
    bool result = jsonstorer->CloseObjectAndLeaveSubnode();

    // Check the result
    ASSERT_FALSE(result);
    // Assert that the parser state has been popped
    ASSERT_EQ(jsonstorer->m_parser_state, JsonStorer::ParserState::STATE_UCM_PROCESSING_ARRAY);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
