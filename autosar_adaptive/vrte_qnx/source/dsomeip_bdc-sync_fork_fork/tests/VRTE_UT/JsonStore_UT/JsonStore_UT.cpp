//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#define protected public
#include "config/JsonStore.h"
#undef protected
#undef private

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

namespace ara
{
namespace com
{
namespace someip
{
bool store_services_is_invoked;

namespace testing
{
class JsonStoreTest : public ::testing::Test
{
protected:
    std::shared_ptr<ara::com::someip::someip_config_s> aa_config_local
        = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> sd_config_local
        = std::make_shared<ara::com::someip::someip_config_s>();
   
    virtual void SetUp() override
    {
        store_services_is_invoked = false;
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of check_set_before() when
 *       m_parsed_mask is 0 and parameter mask is 0x01
 *
 * Expected:
 * - Return value is False
 */
TEST_F(JsonStoreTest, checkSetBefore_NothingSet_False)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0;
    EXPECT_FALSE(jsonStore.check_set_before(0x01));
}

/**
 * \test Tests the behavior of check_set_before() when
 *       m_parsed_mask is 0x2 and parameter mask is 0x1
 *
 * Expected:
 * - Return value is False
 */
TEST_F(JsonStoreTest, checkSetBefore_WrongBitSet_False)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x2;
    EXPECT_FALSE(jsonStore.check_set_before(0x1));
}

/**
 * \test Tests the behavior of check_set_before() when
 *       m_parsed_mask is 0x1 and parameter mask is 0x1
 *
 * Expected:
 * - Return value is True
 */
TEST_F(JsonStoreTest, checkSetBefore_SameBitSetBefore_True)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x1;
    EXPECT_TRUE(jsonStore.check_set_before(0x1));
}

/**
 * \test Tests the behavior of check_set_before() when
 *       m_parsed_mask is 0x3 and parameter mask is 0x1
 *
 * Expected:
 * - Return value is True
 */
TEST_F(JsonStoreTest, checkSetBefore_SameBitAndOtherSetBefore_True)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x3;
    EXPECT_TRUE(jsonStore.check_set_before(0x1));
}

/**
 * \test Tests the behavior of check_parsed_mask() when
 *       m_parsed_mask is 0, required_mask is 0x1
 *       and optional bitmask is 0x1000
 *
 * Expected:
 * - Return value is False
 */
TEST_F(JsonStoreTest, checkParsedMasked_NothingSet_False)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0;
    EXPECT_FALSE(jsonStore.check_parsed_mask(0x1, 0x1000));
}

/**
 * \test Tests the behavior of check_parsed_mask() when
 *       m_parsed_mask is 0x1000, required_mask is 0x1
 *       and optional bitmask is 0x1000
 *
 * Expected:
 * - Return value is False
 */
TEST_F(JsonStoreTest, checkParsedMasked_OnlyOptionalIsSet_False)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x1000;
    EXPECT_FALSE(jsonStore.check_parsed_mask(0x1, 0x1000));
}

/**
 * \test Tests the behavior of check_parsed_mask() when
 *       m_parsed_mask is 0x1001, required_mask is 0x1
 *       and optional bitmask is 0x1000
 *
 * Expected:
 * - Return value is True
 */
TEST_F(JsonStoreTest, checkParsedMasked_OptionalIsSetAndMaskedOut_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x1001;
    EXPECT_TRUE(jsonStore.check_parsed_mask(0x1, 0x1000));
}

/**
 * \test Tests the behavior of check_parsed_mask() when
 *       m_parsed_mask is 0x1001, required_mask is 0x1
 *       and optional bitmask is not set
 *
 * Expected:
 * - Return value is False
 */
TEST_F(JsonStoreTest, checkParsedMasked_OptionalIsSetButNotMaskedOut)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x1001;
    EXPECT_FALSE(jsonStore.check_parsed_mask(0x1));
}

/**
 * \test Tests the behavior of push_state() when
 *       pushing first element
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is AA
 * - m_parsed_mask is 0U
 * - m_stack_index is 1U
 */
TEST_F(JsonStoreTest, PushStateEmpty_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    jsonStore.m_parsed_mask  = 0x1234U;
    EXPECT_TRUE(jsonStore.push_state(jsonStore.STATE_AA));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0U);
    EXPECT_EQ(jsonStore.m_stack_index, 1U);
}

/**
 * \test Tests the behavior of push_state() when
 *       pushing last element
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is AA
 * - m_parsed_mask is 0U
 * - m_stack_index is 31 (MAXIMUM_CALLER_DEEPNESS - 1)
 */
TEST_F(JsonStoreTest, PushStateLastElement_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index  = MAXIMUM_CALLER_DEEPNESS - 2;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    jsonStore.m_parsed_mask  = 0x1234U;
    EXPECT_TRUE(jsonStore.push_state(jsonStore.STATE_AA));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0U);
    EXPECT_EQ(jsonStore.m_stack_index, MAXIMUM_CALLER_DEEPNESS - 1);
}

/**
 * \test Tests the behavior of push_state() when
 *       stack is full
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, PushStateStackFull_FALSE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index = MAXIMUM_CALLER_DEEPNESS - 1;
    EXPECT_FALSE(jsonStore.push_state(jsonStore.STATE_AA));
}

/**
 * \test Tests the behavior of pop_state() when
 *       stack is empty
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, PopStateEmpty_FALSE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index = 0;
    EXPECT_FALSE(jsonStore.pop_state());
}

/**
 * \test Tests the behavior of pop_state() when
 *       stack is not empty
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is PREFIX
 * - m_parsed_mask is 0x1234U
 * - m_stack_index is 0U
 */
TEST_F(JsonStoreTest, PopStateNotEmpty_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parsed_mask  = 0x1234U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_TRUE(jsonStore.push_state(jsonStore.STATE_AA));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0U);
    EXPECT_EQ(jsonStore.m_stack_index, 1U);
    EXPECT_TRUE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0x1234U);
    EXPECT_EQ(jsonStore.m_stack_index, 0U);
}

/**
 * \test Tests the behavior of pop_state() when
 *       an empty state is popped
 *
 * Expected:
 * - Return value is true, when stack is not empty
 * - Return value if false, when stack is empty
 * - m_parser_state matches pushed and popped value
 * - m_parsed_masked is 0U after successful push
 * - m_parsed_masked matches pushed value after successful pop
 * - m_stack_index is incremented after successful push
 * - m_stack_index is decremented after successful pop
 */
TEST_F(JsonStoreTest, PushPopStateTwice_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parsed_mask  = 0x1234U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_TRUE(jsonStore.push_state(jsonStore.STATE_AA));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0U);
    EXPECT_EQ(jsonStore.m_stack_index, 1U);

    jsonStore.m_parsed_mask = 0x3456U;
    EXPECT_TRUE(jsonStore.push_state(jsonStore.STATE_PREFIX));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0U);
    EXPECT_EQ(jsonStore.m_stack_index, 2U);

    EXPECT_TRUE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0x3456U);
    EXPECT_EQ(jsonStore.m_stack_index, 1U);

    EXPECT_TRUE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(jsonStore.m_parsed_mask, 0x1234U);
    EXPECT_EQ(jsonStore.m_stack_index, 0U);

    // try to pop one more time, will fail
    EXPECT_FALSE(jsonStore.pop_state());
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToArray() when
 *       m_parser_state is valid
 *
 * Expected:
 * - Return value is always true
 * - m_parser_state matches configured value
 * - m_parsed_masked is 0x00
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENTS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_METHODS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_TLS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENTS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_METHODS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_TLS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToArray() when
 *       m_parser_state is STATE_PREFIX
 *
 * Expected:
 * - Return value is false
 * - m_parser_state is STATE_PREFIX
 * - m_parsed_masked is 0x3456U
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToArray_FALSE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToArray() when
 *       m_parser_state is STATE_PREFIX and m_skip_states is 1
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is STATE_PREFIX
 * - m_parsed_masked is 0x3456U
 * - m_skip_states is 2
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToArray_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    jsonStore.m_skip_states  = 1;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToArray());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_skip_states, 2);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeArrayToObject() when
 *       m_parser_state is STATE_SD
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is STATE_SD
 * - m_parsed_masked is 0x3456U
 * - m_skip_states is 2
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeArrayToObject_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    jsonStore.m_skip_states  = 1;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SD);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_skip_states, 2);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeArrayToObject() when
 *       m_parser_state is STATE_PREFIX
 *
 * Expected:
 * - Return value is false
 * - m_parser_state is STATE_PREFIX
 * - m_parsed_masked is 0x3456U
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeArrayToObject_FALSE_STATE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeArrayToObject() when
 *       m_parser_state is valid and when name is valid
 *
 * Expected:
 * - Return value is always true
 * - m_parser_state matches parameter name
 * - m_parsed_masked is 0x00
 * - m_config_type matches the configured value
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeArrayToObject_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    jsonStore.m_parsed_mask |= jsonStore.APPLICATIONS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("services"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    jsonStore.m_parsed_mask |= jsonStore.SERVICES_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("services"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("required_services"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    jsonStore.m_parsed_mask |= jsonStore.REQUIRED_SERVICES_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("required_services"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |= jsonStore.APPLICATIONS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("applications"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("services"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |= jsonStore.SERVICES_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("services"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("required_services"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |= jsonStore.REQUIRED_SERVICES_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("required_services"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("vlans"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.VLANS_ARRAY_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("vlans"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("eventgroups"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.EVENTGROUPS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("eventgroups"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENTS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.EVENTS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("methods"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_METHODS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.METHODS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("methods"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("tls_secure_com_props"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_TLS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    jsonStore.m_parsed_mask |= jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("tls_secure_com_props"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("vlans"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.VLANS_ARRAY_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("vlans"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("eventgroups"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.EVENTGROUPS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("eventgroups"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.EVENTS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("methods"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.METHODS_ARR_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("methods"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("tls_secure_com_props"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_TLS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    jsonStore.m_parsed_mask |= jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("tls_secure_com_props"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("client_definitions"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    jsonStore.m_parsed_mask |= jsonStore.CLIENT_DEFS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("client_definitions"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("static_sd_destination_lists"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_SD_DEST_LISTS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("static_sd_destination_lists"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    jsonStore.m_parsed_mask |= jsonStore.EVENTGROUPS_EVENTS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    jsonStore.m_parsed_mask |= jsonStore.EVENTGROUPS_EVENTS_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("events"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeArrayToObject("client_server_operations"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    jsonStore.m_parsed_mask |= jsonStore.CLIENT_SRV_OP_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("client_server_operations"));
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeArrayToObject() when
 *       m_parser_state is valid and when name is invalid
 *
 * Expected:
 * - Return value is always false
 * - m_parser_state matches configured value
 * - m_parsed_masked matches configured value
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeArrayToObject_FALSE_WRONG_NAME)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SD);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToObject() when
 *       name is valid
 *
 * Expected:
 * - Return value is always true
 * - m_parser_state matches parameter name when
 *   m_skip_states = 0 and e_config_type is valid
 * - m_parser_state matches configured value when
 *   m_skip_state > 0 or e_config_type is invalid
 * - m_parsed_masked is 0x00
 * - m_skip_states is incremented when
 *   e_config_type is invalid
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToObject_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, sd_config_local);

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    jsonStore.m_skip_states  = 0;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("service_discovery_manager"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
    EXPECT_EQ(jsonStore.m_skip_states, 1);

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_skip_states  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("/COMSIPGATEWAY"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_PREFIX;
    jsonStoreSD.m_skip_states  = 0;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("/COMSIPGATEWAY"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_PREFIX);
    EXPECT_EQ(jsonStoreSD.m_skip_states, 1);

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_PREFIX;
    jsonStoreSD.m_skip_states  = 0;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("service_discovery_manager"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SD);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("initial_offer"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_INITIAL_OFFER);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.INITIAL_FIND_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("initial_offer"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("request_response"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_REQUEST_RESPONSE);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.REQUEST_RESPONSE_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("request_response"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("src_port"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_SRC_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.SERVICES_SRC_PORT_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("src_port"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("keep_alive"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_KEEP_ALIVE);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    jsonStore.m_parsed_mask |= jsonStore.SERVICES_KEEP_ALIVE_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("keep_alive"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_config"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_SD_CONFIG_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_config"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("service_discovery"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.SERVICES_SD_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("service_discovery"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("so_rcv_buf"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_SO_RCV_BUF);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.SO_RCV_BUF_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("so_rcv_buf"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("initial_find"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_INITIAL_FIND);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.INITIAL_FIND_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("initial_find"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("src_port"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_SRC_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    jsonStoreSD.m_parsed_mask |= jsonStore.SERVICES_SRC_PORT_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("src_port"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("keep_alive"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_KEEP_ALIVE);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    jsonStore.m_parsed_mask |= jsonStore.SERVICES_KEEP_ALIVE_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("keep_alive"));    

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_config"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_SD_CONFIG_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_config"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("service_discovery"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    jsonStoreSD.m_parsed_mask |= jsonStoreSD.SERVICES_SD_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("service_discovery"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("so_rcv_buf"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_parsed_mask |= jsonStore.SO_RCV_BUF_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("so_rcv_buf"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("thread_config"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_THREAD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    jsonStore.m_parsed_mask |= jsonStore.THREAD_CONFIG_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("thread_config"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("thread_config"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_THREAD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |= jsonStore.THREAD_CONFIG_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("thread_config"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("received_tp"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_RECEIVED_TP);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |= jsonStore.RECEIVED_TP_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("received_tp"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_dst_port"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_DEST_PORT_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_dst_port"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_src_port"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SRC_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_SD_SRC_PORT_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_src_port"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("multicast"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    jsonStore.m_parsed_mask |= jsonStore.MULTICAST_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("multicast"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("request_response"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    jsonStore.m_parsed_mask |= jsonStore.EVENTGROUPS_REQ_RES_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("request_response"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_src_port"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_SD_SRC_PORT_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_src_port"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_dst_port"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    jsonStore.m_parsed_mask |= jsonStore.STATIC_DST_PORT_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("static_sd_dst_port"));

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("request_response"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_REQUEST_RESPONSE);

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("socket_polling"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SOCKET_POLLING);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStore.m_parsed_mask);
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    jsonStore.m_parsed_mask |=  jsonStore.SOCKET_POLLING_IS_SET;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("socket_polling"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_TRUE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("socket_polling"));
    EXPECT_EQ(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SOCKET_POLLING);
    EXPECT_EQ(static_cast<uint32_t>(0x00), jsonStoreSD.m_parsed_mask);
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    jsonStoreSD.m_parsed_mask |=  jsonStoreSD.SOCKET_POLLING_IS_SET;
    EXPECT_FALSE(jsonStoreSD.CreateAndEnterSubnodeObjectToObject("socket_polling"));
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToObject() when
 *       name is invalid
 *
 * Expected:
 * - Return value is always false
 * - m_parser_state matches configured value
 * - m_parsed_masked is 0x3456U
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToObject_FALSE_WRONG_NAME)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SD);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_AA);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS);
    EXPECT_EQ(static_cast<uint32_t>(0x3456U), jsonStore.m_parsed_mask);
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeObjectToObject() when
 *       name is invalid and m_skip_states is set to 2
 *
 * Expected:
 * - Return value is true
 * - m_skip_states is 3
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeObjectToObject_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask = 0x3456U;
    jsonStore.m_skip_states = 2;
    EXPECT_TRUE(jsonStore.CreateAndEnterSubnodeObjectToObject("WrongName"));
    EXPECT_EQ(jsonStore.m_skip_states, 3);
}

/**
 * \test Tests the behavior of CloseArrayAndLeaveSubnode() when
 *       m_parser_state is valid and m_stack_index is 2
 *
 * Expected:
 * - Return value is always true
 * - State is succesfully popped
 */
TEST_F(JsonStoreTest, CloseArrayAndLeaveSubnode_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENTS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_METHODS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_TLS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_TLS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY);
}

/**
 * \test Tests the behavior of CloseArrayAndLeaveSubnode() when
 *       m_parser_state is not an array parameter
 *
 * Expected:
 * - Return value is false
 * - m_parser_state is STATE_RECEIVED_TP
 */
TEST_F(JsonStoreTest, CloseArrayAndLeaveSubnode_FALSE_STATE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_RECEIVED_TP);
}

/**
 * \test Tests the behavior of CloseArrayAndLeaveSubnode() when
 *       m_parser_state is valid and m_stack_index is 0
 *
 * Expected:
 * - Return value is always true
 * - m_parser_state is not popped
 * - m_parser_state matches configured value
 */
TEST_F(JsonStoreTest, CloseArrayAndLeaveSubnode_FALSE_INDEX)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENTS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_METHODS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_TLS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENTS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_METHODS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_TLS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY);

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_FALSE(jsonStore.pop_state());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY);
}

/**
 * \test Tests the behavior of CloseArrayAndLeaveSubnode() when
 *       number of m_skip_states is 2
 *
 * Expected:
 * - Return value is true
 * - Number of m_skip_states is 1
 */
TEST_F(JsonStoreTest, CloseArrayAndLeaveSubnode_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x3456U;
    jsonStore.m_skip_states = 2;
    EXPECT_TRUE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_skip_states, 1);
}

/**
 * \test Tests the behavior of CloseArrayAndLeaveSubnode() when
 *       number of m_skip_states is 0
 *
 * Expected:
 * - Return value is false
 * - Number of m_skip_states is 0
 */
TEST_F(JsonStoreTest, CloseArrayAndLeaveSubnode_SKIP_FALSE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0x3456U;
    jsonStore.m_skip_states = 0;
    EXPECT_FALSE(jsonStore.CloseArrayAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_skip_states, 0);
}

/**
 * \test Tests the behavior of AddStringToObject() when:
 *       - m_skip_states is set
 *       - duplicate string name
 *       - string name is valid
 *
 * Expected:
 * - Return value is True when m_skip_state is set or string name is valid
 * - Return value is False when m_skip_state is not set and name is duplicated
 * - m_parsed_mask matches parameter name when it is set
 */
TEST_F(JsonStoreTest, AddStringToObject_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, sd_config_local);

    jsonStore.m_skip_states = 1;
    EXPECT_TRUE(jsonStore.AddStringToObject("name", "VALUE"));

    jsonStore.m_skip_states  = 0;
    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_TRUE(jsonStore.AddStringToObject("name", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.NAME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_FALSE(jsonStore.AddStringToObject("name", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.AddStringToObject("max_tx_buffer_size_for_someip_msg", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_TX_BUFFER_SIZE_MSG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.AddStringToObject("max_tx_buffer_size_for_someip_msg", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_response_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.METHOD_RESPONSE_TIMEOUT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_response_timeout", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.AddStringToObject("multicast_loop", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MULTICAST_LOOP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.AddStringToObject("multicast_loop", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_TRUE(jsonStore.AddStringToObject("sd_collection_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SD_COLLECTION_TIME_OUT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_FALSE(jsonStore.AddStringToObject("sd_collection_timeout", "VALUE"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_TRUE(jsonStoreSD.AddStringToObject("multicast_loop", "VALUE"));
    EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.MULTICAST_LOOP_IS_SET);

    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_FALSE(jsonStoreSD.AddStringToObject("multicast_loop", "VALUE"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_TRUE(jsonStoreSD.AddStringToObject("monitor_link_state_period", "VALUE"));
    EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.MONITOR_LINK_STATE_PERIOD_IS_SET);

    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_FALSE(jsonStoreSD.AddStringToObject("monitor_link_state_period", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("service_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SERVICE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("service_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("instance_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.INSTANCE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("instance_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("service_instance_priority", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SERVICE_INSTANCE_PRIO_IS_SET);
    EXPECT_EQ("service_instance_priority", jsonStore.m_config_storer.get_last_param());
    EXPECT_FALSE(jsonStore.AddStringToObject("service_instance_priority", "VALUE"));

    // Test service_instance_priority parameter in SD config type
    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    EXPECT_FALSE(jsonStoreSD.AddStringToObject("service_instance_priority", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("major", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAJOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("major", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("minor", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MINOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("minor", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("cyclic_offer", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.CYCLIC_OFFER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("cyclic_offer", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("offer_ttl", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.OFFER_TTL_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("offer_ttl", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_enable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.STATIC_SD_ENABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_enable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("service_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SERVICE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("service_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("instance_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.INSTANCE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("instance_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("major", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAJOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("major", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("minor", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MINOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("minor", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("find_ttl", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.CYCLIC_OFFER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("find_ttl", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_enable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.STATIC_SD_ENABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_enable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_TRUE(jsonStore.AddStringToObject("max_threads", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_THREADS_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("max_threads", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_TRUE(jsonStore.AddStringToObject("max_timers", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_TIMERS_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("max_timers", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_TRUE(jsonStore.AddStringToObject("max_dispatchers", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_DISPATCHERS_IS_SET);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);

    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("max_dispatchers", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_TRUE(jsonStore.AddStringToObject("dispatch_queue_limit", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.DISPATCH_QUEUE_LIMIT_IS_SET);
    EXPECT_EQ(jsonStore.m_config_type, e_config_app::AA);

    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("dispatch_queue_limit", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_TRUE(jsonStore.AddStringToObject("minimum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MIN_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStore.AddStringToObject("minimum", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_TRUE(jsonStore.AddStringToObject("maximum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStore.AddStringToObject("maximum", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_TRUE(jsonStore.AddStringToObject("repetition_base", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.REP_BASE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStore.AddStringToObject("repetition_base", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_TRUE(jsonStore.AddStringToObject("repetition_max", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.REP_MAX_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStore.AddStringToObject("repetition_max", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_TRUE(jsonStore.AddStringToObject("minimum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MIN_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStore.AddStringToObject("minimum", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_TRUE(jsonStore.AddStringToObject("maximum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStore.AddStringToObject("maximum", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_TRUE(jsonStore.AddStringToObject("repetition_base", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.REP_BASE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStore.AddStringToObject("repetition_base", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_TRUE(jsonStore.AddStringToObject("repetition_max", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.REP_MAX_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStore.AddStringToObject("repetition_max", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStore.AddStringToObject("minimum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MIN_SD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStore.AddStringToObject("minimum", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStore.AddStringToObject("maximum", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MAX_SD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStore.AddStringToObject("maximum", "VALUE"));

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));

        jsonStore.m_parsed_mask  = 0;
        auto prev_config_type    = jsonStore.m_config_type;
        jsonStore.m_config_type  = e_config_app::SD;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
        jsonStore.m_config_storer.called.clear();
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_IS_SET);
        EXPECT_EQ(1, jsonStore.m_config_storer.called["add_services_sd_value"]);
        jsonStore.m_config_type = prev_config_type;

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET);
        EXPECT_EQ("src_ipv4_address_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_ipv4_address_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("ipv4_ttl", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_TTL_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("ipv4_ttl", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_BUFF_SIZE_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));

        // Test in SD config type
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_ipv4_address_priority", "VALUE"));
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));

        jsonStore.m_parsed_mask  = 0;
        auto prev_config_type    = jsonStore.m_config_type;
        jsonStore.m_config_type  = e_config_app::SD;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
        jsonStore.m_config_storer.called.clear();
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_IS_SET);
        EXPECT_EQ(1U, jsonStore.m_config_storer.called["add_services_sd_value"]);
        jsonStore.m_config_type = prev_config_type;

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_ipv4_address_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET);
        EXPECT_EQ("src_ipv4_address_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_ipv4_address_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("ipv4_ttl", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_TTL_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("ipv4_ttl", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_BUFF_SIZE_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));

        // Test in SD config type
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_ipv4_address_priority", "VALUE"));
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("udp_collection_buffer_size_threshold", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_SD_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_ipv4_address", "VALUE"));

        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_ipv4_address_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_SD_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_ipv4_address_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_ipv4_address_priority", "VALUE"));
    }

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.AddStringToObject("so_rcv_buf_for_unreliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SO_RECV_BUF_UDP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("so_rcv_buf_for_unreliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.AddStringToObject("so_rcv_buf_for_reliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SO_RECV_BUF_TCP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("so_rcv_buf_for_reliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.AddStringToObject("so_rcv_buf_for_unreliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SO_RECV_BUF_UDP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("so_rcv_buf_for_unreliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.AddStringToObject("so_rcv_buf_for_reliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SO_RECV_BUF_TCP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("so_rcv_buf_for_reliable_port", "VALUE"));

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_SD_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_ipv4_address", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_ipv4_address_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_SD_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_ipv4_address_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_ipv4_address_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_ipv4_multicast_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_MULTI_ADR_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_ipv4_multicast_address", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_multicast_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_MULTI_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_multicast_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_ipv4_address", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_DST_ADR_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_ipv4_address", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_unreliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_unreliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_unreliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_PRIO_IS_SET);
        EXPECT_EQ("src_unreliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_unreliable_port_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_reliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_reliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_reliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_PRIO_IS_SET);
        EXPECT_EQ("src_reliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_reliable_port_priority", "VALUE"));

        // Test in priority parameters in SD config type
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SRC_PORT;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_unreliable_port_priority", "VALUE"));
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_reliable_port_priority", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_unreliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_unreliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_unreliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_PRIO_IS_SET);
        EXPECT_EQ("src_unreliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_unreliable_port_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("src_reliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("src_reliable_port", "VALUE"));

        EXPECT_TRUE(jsonStore.AddStringToObject("src_reliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_PRIO_IS_SET);
        EXPECT_EQ("src_reliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("src_reliable_port_priority", "VALUE"));

        // Test in priority parameters in SD config type
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SRC_PORT;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_unreliable_port_priority", "VALUE"));
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("src_reliable_port_priority", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_KEEP_ALIVE;
        EXPECT_TRUE(jsonStore.AddStringToObject("interval", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEEP_ALIVE_INTERVAL_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("interval", "VALUE"));

        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_KEEP_ALIVE;
        EXPECT_TRUE(jsonStore.AddStringToObject("interval", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEEP_ALIVE_INTERVAL_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("interval", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("probes_max", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEEP_ALIVE_PROBES_MAX_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("probes_max", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("enable", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEEP_ALIVE_ENABLE_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("enable", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("time", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEEP_ALIVE_TIME_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("time", "VALUE"));
        EXPECT_FALSE(jsonStore.AddStringToObject("keep_alive", "VALUE"));
    }

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_TRUE(jsonStore.AddStringToObject("dst_ipv4_address", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_FALSE(jsonStore.AddStringToObject("dst_ipv4_address", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_TRUE(jsonStore.AddStringToObject("dst_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.PORT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_FALSE(jsonStore.AddStringToObject("dst_port", "VALUE"));

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStoreSD.AddStringToObject("minimum", "VALUE"));
    EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.MIN_SD_IS_SET);

    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStoreSD.AddStringToObject("minimum", "VALUE"));

    jsonStoreSD.m_parsed_mask = 0;
    jsonStore.m_parser_state  = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStoreSD.AddStringToObject("maximum", "VALUE"));
    EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.MAX_SD_IS_SET);

    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStoreSD.AddStringToObject("maximum", "VALUE"));

    {
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_dst_ipv4_multicast_address", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_dst_ipv4_multicast_address", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_port", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SD_PORT_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_port", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_priority", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SD_PRIO_IS_SET);
        EXPECT_EQ("sd_priority", jsonStoreSD.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_priority", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("network_mask", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.N_MASK_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("network_mask", "VALUE"));
    }

    {
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_dst_ipv4_multicast_address", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_dst_ipv4_multicast_address", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_port", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SD_PORT_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_port", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("sd_priority", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SD_PRIO_IS_SET);
        EXPECT_EQ("sd_priority", jsonStoreSD.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("sd_priority", "VALUE"));

        jsonStoreSD.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("network_mask", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.N_MASK_IS_SET);
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("network_mask", "VALUE"));
    }

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("eventgroup_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("eventgroup_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("multicast_threshold", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_MULTI_THR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("multicast_threshold", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("eventgroup_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("eventgroup_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("subscribe_retry_delay", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_SUBS_RETRY_DELAY_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("subscribe_retry_delay", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("subscribe_retry_max", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_SUBS_RETRY_MAX_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("subscribe_retry_max", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.AddStringToObject("ttl", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.EVT_GRP_TTL_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("ttl", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_field", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_FIELD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_field", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_reliable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_RELIABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_reliable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_burstSize", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_BURST_SIZE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_burstSize", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_maximum_segment_length", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_MAX_SEG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_maximum_segment_length", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_separation_time", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_SEP_TIME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_separation_time", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("session_handling", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SESSION_HAND_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("session_handling", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TRIG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TO_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("serializer", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SERIALIZER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("serializer", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_field", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_FIELD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_field", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_maximum_segment_length", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_MAX_SEG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_maximum_segment_length", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("event_separation_time", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_SEP_TIME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("event_separation_time", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_field", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_FIELD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_field", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_reliable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_RELIABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_reliable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("session_handling", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SESSION_HAND_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("session_handling", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TRIG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TO_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.AddStringToObject("serializer", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SERIALIZER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("serializer", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_field", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_FIELD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_field", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_reliable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_RELIABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_reliable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_burstSize_response", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_BURST_SIZE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_burstSize_response", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_maximum_segment_length_response", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_MAX_SEG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_maximum_segment_length_response", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_separation_time_response", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_SEP_TIME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_separation_time_response", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TRIG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TO_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_field", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_FIELD_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_field", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("is_reliable", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IS_RELIABLE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("is_reliable", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_burstSize_request", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_BURST_SIZE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_burstSize_request", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_maximum_segment_length_request", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_MAX_SEG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_maximum_segment_length_request", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_separation_time_request", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.MTD_SEP_TIME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_separation_time_request", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TRIG_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_trigger", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_COL_TO_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_collection_buffer_timeout", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_ipv4_address", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.IPV4_ADR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_ipv4_address", "VALUE"));

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_unreliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_unreliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_unreliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_unreliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_unreliable_port_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_reliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_reliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_reliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_reliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_reliable_port_priority", "VALUE"));
    }

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_unreliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_unreliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_unreliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_UDP_PORT_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_unreliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_unreliable_port_priority", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_reliable_port", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_IS_SET);
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_reliable_port", "VALUE"));

        jsonStore.m_parsed_mask = 0;
        EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_src_reliable_port_priority", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SRC_TCP_PORT_PRIO_IS_SET);
        EXPECT_EQ("static_sd_src_reliable_port_priority", jsonStore.m_config_storer.get_last_param());
        EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_src_reliable_port_priority", "VALUE"));
    }

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_unreliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.DST_UDP_PORT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_unreliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_reliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.DST_TCP_PORT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_reliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_unreliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.DST_UDP_PORT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_unreliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_TRUE(jsonStore.AddStringToObject("static_sd_dst_reliable_port", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.DST_TCP_PORT_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("static_sd_dst_reliable_port", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("protocol", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.PROTOCOL_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("protocol", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("protocol", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.PROTOCOL_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("protocol", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("tls_version", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.TLS_VER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("tls_version", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("cipher_suite_name", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.CIPHER_SUITE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("cipher_suite_name", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("key_exchange", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEY_EXCHANGE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("key_exchange", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("protocol", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.PROTOCOL_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("protocol", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("tls_version", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.TLS_VER_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("tls_version", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("cipher_suite_name", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.CIPHER_SUITE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("cipher_suite_name", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.AddStringToObject("key_exchange", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.KEY_EXCHANGE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("key_exchange", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.AddStringToObject("client_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.CLIENT_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("client_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.AddStringToObject("service_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.APP_SERVICE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("service_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.AddStringToObject("instance_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.APP_INSTANCE_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("instance_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.AddStringToObject("major", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.APP_MAJOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("major", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.AddStringToObject("minor", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.APP_MINOR_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("minor", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION;
    EXPECT_TRUE(jsonStore.AddStringToObject("method_id", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.METHOD_ID_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION;
    EXPECT_FALSE(jsonStore.AddStringToObject("method_id", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_maximum_receive_buffer_size", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_MAX_UDP_RX_BUF_SIZE_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_maximum_receive_buffer_size", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_TRUE(jsonStore.AddStringToObject("udp_cancel_overlapped_data", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_CANCEL_OVERLAP_DATA_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.AddStringToObject("udp_cancel_overlapped_data", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_TRUE(jsonStore.AddStringToObject("wait_timer_for_segmented_data", "VALUE"));
    EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.UDP_SEGMENT_WAIT_TIME_IS_SET);

    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.AddStringToObject("wait_timer_for_segmented_data", "VALUE"));

    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_FALSE(jsonStore.AddStringToObject("name", "VALUE"));

    {
        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
        EXPECT_TRUE(jsonStore.AddStringToObject("socket_polling_timeout", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SOCKET_POLLING_TIMEOUT_IS_SET);

        jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
        EXPECT_FALSE(jsonStore.AddStringToObject("socket_polling_timeout", "VALUE"));

        jsonStore.m_parsed_mask  = 0;
        jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
        EXPECT_TRUE(jsonStore.AddStringToObject("socket_polling_period", "VALUE"));
        EXPECT_TRUE(jsonStore.m_parsed_mask & jsonStore.SOCKET_POLLING_PERIOD_IS_SET);

        jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
        EXPECT_FALSE(jsonStore.AddStringToObject("socket_polling_period", "VALUE"));
    }
    {
        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SOCKET_POLLING;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("socket_polling_timeout", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SOCKET_POLLING_TIMEOUT_IS_SET);

        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SOCKET_POLLING;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("socket_polling_timeout", "VALUE"));

        jsonStoreSD.m_parsed_mask  = 0;
        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SOCKET_POLLING;
        EXPECT_TRUE(jsonStoreSD.AddStringToObject("socket_polling_period", "VALUE"));
        EXPECT_TRUE(jsonStoreSD.m_parsed_mask & jsonStoreSD.SOCKET_POLLING_PERIOD_IS_SET);

        jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SOCKET_POLLING;
        EXPECT_FALSE(jsonStoreSD.AddStringToObject("socket_polling_period", "VALUE"));
    }

}

/**
 * \test Tests the behavior of AddStringToObject() when
 *       m_parser_state is valid but string name is invalid
 *
 * Expected:
 * - Return value is always false
 */
TEST_F(JsonStoreTest, AddStringToObject_FALSE_WRONG_NAME)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SD;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SERVICE_DISCOVERY;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
    EXPECT_FALSE(jsonStore.AddStringToObject("WRONG_NAME", "VALUE"));
}

/**
 * \test Tests the behavior of CreateAndEnterSubnodeArrayToArray() when
 *       m_parsed_mask is 0
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, CreateAndEnterSubnodeArrayToArray_FALSE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask = 0;
    EXPECT_FALSE(jsonStore.CreateAndEnterSubnodeArrayToArray());
}

/**
 * \test Tests the behavior of AddStringToArray() when
 *       m_parser_state is valid
 *
 * Expected:
 * - Return value is true
 */
TEST_F(JsonStoreTest, AddStringToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.AddStringToArray("value"));

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS_EVENT_ARRAY;
    EXPECT_TRUE(jsonStore.AddStringToArray("value"));
}

/**
 * \test Tests the behavior of AddStringToArray() when
 *       m_skip_states is 1
 *
 * Expected:
 * - Return value is true
 * - m_parser_state is STATE_PREFIX
 */
TEST_F(JsonStoreTest, AddStringToArray_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    jsonStore.m_skip_states  = 1;
    EXPECT_TRUE(jsonStore.AddStringToArray("value"));
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);
}

/**
 * \test Tests the behavior of AddStringToArray() when
 *       m_parser_state is invalid
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddStringToArray_WRONG_STATE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_FALSE(jsonStore.AddStringToArray("value"));
}

/**
 * \test Tests the behavior of AddBoolToArray()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddBoolToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddBoolToArray("value"));
}

/**
 * \test Tests the behavior of AddDoubleToArray()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddDoubleToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddDoubleToArray(10));
}

/**
 * \test Tests the behavior of AddInt32ToArray()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddInt32ToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddInt32ToArray(10));
}

/**
 * \test Tests the behavior of AddNullToArray()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddNullToArray_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddNullToArray());
}

/**
 * \test Tests the behavior of AddBoolToObject()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddBoolToObject)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddBoolToObject("name", 0));
}

/**
 * \test Tests the behavior of AddBoolToObject()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddDoubleToObject)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddDoubleToObject("name", 0));
}

/**
 * \test Tests the behavior of AddInt32ToObject()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddInt32ToObject)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddInt32ToObject("name", 0));
}

/**
 * \test Tests the behavior of AddNullToObject()
 *
 * Expected:
 * - Return value is false
 */
TEST_F(JsonStoreTest, AddNullToObject)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    EXPECT_FALSE(jsonStore.AddNullToObject("name"));
}

/**
 * \test Tests the behavior of CloseObjectAndLeaveSubnode() when
 *       all parameters are set and valid
 *
 * Expected:
 * - Return value is always true
 * - m_parser_state is successfully popped
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_TRUE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, aa_config_local);
    jsonStore.m_config_storer.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    jsonStore.m_config_storer.m_srv_cfg->static_sd_enabled = false;

    jsonStore.m_parsed_mask  = jsonStore.SD_IS_SET | jsonStore.AA_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask = jsonStoreSD.APPLICATIONS_IS_SET | jsonStoreSD.SERVICES_IS_SET
                                | jsonStoreSD.REQUIRED_SERVICES_IS_SET | jsonStoreSD.SD_COLLECTION_TIME_OUT_IS_SET
                                | jsonStoreSD.THREAD_CONFIG_IS_SET | jsonStoreSD.MULTICAST_LOOP_IS_SET 
                                | jsonStoreSD.SOCKET_POLLING_IS_SET | jsonStoreSD.MONITOR_LINK_STATE_PERIOD_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SD);

    jsonStore.m_parsed_mask = jsonStore.APPLICATIONS_IS_SET | jsonStore.SERVICES_IS_SET
                              | jsonStore.REQUIRED_SERVICES_IS_SET | jsonStore.RECEIVED_TP_IS_SET
                              | jsonStore.THREAD_CONFIG_IS_SET | jsonStore.MAX_TX_BUFFER_SIZE_MSG_IS_SET 
                              | jsonStore.MULTICAST_LOOP_IS_SET | jsonStore.SOCKET_POLLING_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_AA);

    jsonStoreSD.m_parsed_mask  = jsonStoreSD.NAME_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_APPLICATION;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStoreSD.STATE_APPLICATION);

    jsonStore.m_parsed_mask  = jsonStore.NAME_IS_SET | jsonStore.CLIENT_DEFS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.SERVICE_ID_IS_SET | jsonStoreSD.INSTANCE_ID_IS_SET
                                | jsonStoreSD.MAJOR_IS_SET | jsonStoreSD.MINOR_IS_SET | jsonStoreSD.CYCLIC_OFFER_IS_SET
                                | jsonStoreSD.OFFER_TTL_IS_SET | jsonStoreSD.INITIAL_FIND_IS_SET
                                | jsonStoreSD.REQUEST_RESPONSE_IS_SET | jsonStoreSD.VLANS_ARRAY_IS_SET
                                | jsonStoreSD.EVENTGROUPS_ARR_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES);

    jsonStore.m_parsed_mask = jsonStore.SERVICE_ID_IS_SET | jsonStore.INSTANCE_ID_IS_SET | jsonStore.MAJOR_IS_SET
                              | jsonStore.MINOR_IS_SET | jsonStore.VLANS_ARRAY_IS_SET | jsonStore.EVENTGROUPS_ARR_IS_SET
                              | jsonStore.EVENTS_ARR_IS_SET | jsonStore.METHODS_ARR_IS_SET
                              | jsonStore.STATIC_SD_ENABLE_IS_SET | jsonStore.STATIC_SD_CONFIG_IS_SET
                              | jsonStore.SO_RCV_BUF_IS_SET | jsonStore.SERVICE_INSTANCE_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable());
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.SERVICE_ID_IS_SET | jsonStoreSD.INSTANCE_ID_IS_SET
                                | jsonStoreSD.MAJOR_IS_SET | jsonStoreSD.MINOR_IS_SET | jsonStoreSD.CYCLIC_OFFER_IS_SET
                                | jsonStoreSD.INITIAL_FIND_IS_SET | jsonStoreSD.VLANS_ARRAY_IS_SET
                                | jsonStoreSD.EVENTGROUPS_ARR_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES);

    jsonStore.m_parsed_mask = jsonStore.SERVICE_ID_IS_SET | jsonStore.INSTANCE_ID_IS_SET | jsonStore.MAJOR_IS_SET
                              | jsonStore.MINOR_IS_SET | jsonStore.VLANS_ARRAY_IS_SET | jsonStore.EVENTGROUPS_ARR_IS_SET
                              | jsonStore.EVENTS_ARR_IS_SET | jsonStore.METHODS_ARR_IS_SET
                              | jsonStore.STATIC_SD_ENABLE_IS_SET | jsonStore.STATIC_SD_CONFIG_IS_SET
                              | jsonStore.SO_RCV_BUF_IS_SET;
    jsonStore.m_stack_index  = 2;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable());
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.MIN_IS_SET | jsonStoreSD.MAX_IS_SET | jsonStoreSD.REP_BASE_IS_SET
                                | jsonStoreSD.REP_MAX_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_INITIAL_OFFER);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.MIN_IS_SET | jsonStoreSD.MAX_IS_SET | jsonStoreSD.REP_BASE_IS_SET
                                | jsonStoreSD.REP_MAX_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStore.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_INITIAL_FIND);

    jsonStoreSD.m_parsed_mask  = jsonStoreSD.MIN_SD_IS_SET | jsonStoreSD.MAX_SD_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_REQUEST_RESPONSE);

    jsonStore.m_parsed_mask = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.SERVICES_KEEP_ALIVE_IS_SET
                              | jsonStore.UDP_COL_BUFF_SIZE_IS_SET | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS);

    jsonStore.m_parsed_mask = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_VLANS);

    jsonStore.m_parsed_mask = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_VLANS);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_VLANS);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET;
    ;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_VLANS);

    jsonStore.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                              | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_SRC_PORT);

    jsonStore.m_parsed_mask  = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_SRC_PORT);

    jsonStore.m_parsed_mask = jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.STATIC_SD_SRC_PORT_IS_SET
                              | jsonStore.STATIC_SD_DEST_LISTS_IS_SET | jsonStore.IPV4_ADR_SD_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SD_CONFIG);

    jsonStore.m_parsed_mask = jsonStore.KEEP_ALIVE_INTERVAL_IS_SET | jsonStore.KEEP_ALIVE_PROBES_MAX_IS_SET
                              | jsonStore.KEEP_ALIVE_ENABLE_IS_SET | jsonStore.KEEP_ALIVE_TIME_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_KEEP_ALIVE;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_KEEP_ALIVE);

    jsonStore.m_parsed_mask = jsonStore.KEEP_ALIVE_INTERVAL_IS_SET | jsonStore.KEEP_ALIVE_PROBES_MAX_IS_SET
                              | jsonStore.KEEP_ALIVE_ENABLE_IS_SET | jsonStore.KEEP_ALIVE_TIME_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_KEEP_ALIVE;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_KEEP_ALIVE);

    jsonStore.m_parsed_mask  = jsonStore.SO_RECV_BUF_UDP_IS_SET | jsonStore.SO_RECV_BUF_TCP_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_SO_RCV_BUF);

    jsonStore.m_parsed_mask = jsonStore.SO_RECV_BUF_UDP_IS_SET | jsonStore.SO_RECV_BUF_TCP_IS_SET;
    ;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF);

    jsonStoreSD.m_parsed_mask  = jsonStoreSD.EVT_GRP_IS_SET | jsonStoreSD.MULTICAST_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_EVENT_GROUPS);

    jsonStore.m_parsed_mask = jsonStore.EVT_GRP_IS_SET | jsonStore.EVT_GRP_MULTI_THR_IS_SET | jsonStore.MULTICAST_IS_SET
                              | jsonStore.EVENTGROUPS_EVENTS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS);

    jsonStore.m_parsed_mask = jsonStore.MTD_IS_SET | jsonStore.IS_FIELD_IS_SET | jsonStore.IS_RELIABLE_IS_SET
                              | jsonStore.MTD_MAX_SEG_IS_SET | jsonStore.MTD_SEP_TIME_IS_SET
                              | jsonStore.SESSION_HAND_IS_SET | jsonStore.UDP_COL_TRIG_IS_SET
                              | jsonStore.UDP_COL_TO_IS_SET | jsonStore.MTD_BURST_SIZE_IS_SET
                              | jsonStore.SERIALIZER_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENTS);

    jsonStore.m_parsed_mask = jsonStore.MTD_IS_SET | jsonStore.IS_FIELD_IS_SET | jsonStore.IS_RELIABLE_IS_SET
                              | jsonStore.MTD_MAX_SEG_IS_SET | jsonStore.MTD_SEP_TIME_IS_SET
                              | jsonStore.UDP_COL_TRIG_IS_SET | jsonStore.MTD_BURST_SIZE_IS_SET
                              | jsonStore.UDP_COL_TO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_METHODS);

    jsonStore.m_parsed_mask  = jsonStore.IPV4_ADR_IS_SET | jsonStore.STATIC_DEST_PORT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST);

    jsonStore.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                              | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_SRC_PORT);

    jsonStore.m_parsed_mask  = jsonStore.DST_UDP_PORT_IS_SET | jsonStore.DST_TCP_PORT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_STATIC_DEST_PORT);

    jsonStore.m_parsed_mask = jsonStore.PROTOCOL_IS_SET | jsonStore.TLS_VER_IS_SET | jsonStore.CIPHER_SUITE_IS_SET
                              | jsonStore.KEY_EXCHANGE_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_TLS);

    jsonStore.m_parsed_mask  = jsonStore.IPV4_ADR_IS_SET | jsonStore.PORT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET | jsonStoreSD.SD_PORT_IS_SET
                                | jsonStoreSD.N_MASK_IS_SET | jsonStoreSD.SD_PRIO_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStore.STATE_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY);

    jsonStore.m_parsed_mask  = jsonStore.MTD_IS_SET | jsonStore.IS_RELIABLE_IS_SET | jsonStore.SERIALIZER_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENTS);

    jsonStore.m_parsed_mask = jsonStore.MTD_IS_SET | jsonStore.IS_FIELD_IS_SET | jsonStore.IS_RELIABLE_IS_SET
                              | jsonStore.MTD_MAX_SEG_IS_SET | jsonStore.MTD_SEP_TIME_IS_SET
                              | jsonStore.UDP_COL_TRIG_IS_SET | jsonStore.MTD_BURST_SIZE_IS_SET
                              | jsonStore.UDP_COL_TO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_METHODS);

    jsonStore.m_parsed_mask = jsonStore.STATIC_SD_SRC_PORT_IS_SET | jsonStore.STATIC_DST_PORT_IS_SET
                              | jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.IPV4_DST_ADR_IS_SET
                              | jsonStore.IPV4_MULTI_ADR_IS_SET | jsonStore.IPV4_MULTI_PORT_IS_SET
                              | jsonStore.IPV4_ADR_SD_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG);

    jsonStore.m_parsed_mask = jsonStore.PROTOCOL_IS_SET | jsonStore.TLS_VER_IS_SET | jsonStore.CIPHER_SUITE_IS_SET
                              | jsonStore.KEY_EXCHANGE_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_TLS);

    jsonStore.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                              | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT);

    jsonStore.m_parsed_mask  = jsonStore.DST_UDP_PORT_IS_SET | jsonStore.DST_TCP_PORT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.EVT_GRP_IS_SET | jsonStoreSD.EVT_GRP_SUBS_RETRY_DELAY_IS_SET
                                | jsonStoreSD.EVT_GRP_SUBS_RETRY_MAX_IS_SET | jsonStoreSD.EVT_GRP_TTL_IS_SET
                                | jsonStoreSD.EVENTGROUPS_REQ_RES_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS);

    jsonStore.m_parsed_mask = jsonStore.EVT_GRP_IS_SET | jsonStore.EVT_GRP_SUBS_RETRY_DELAY_IS_SET
                              | jsonStore.EVT_GRP_SUBS_RETRY_MAX_IS_SET | jsonStore.EVENTGROUPS_REQ_RES_IS_SET
                              | jsonStore.EVENTGROUPS_EVENTS_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS);

    jsonStoreSD.m_parsed_mask  = jsonStoreSD.MIN_SD_IS_SET | jsonStoreSD.MAX_SD_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET | jsonStoreSD.SD_PORT_IS_SET
                                | jsonStoreSD.N_MASK_IS_SET | jsonStoreSD.SD_PRIO_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY);

    jsonStore.m_parsed_mask = jsonStore.CLIENT_ID_IS_SET | jsonStore.APP_SERVICE_ID_IS_SET
                              | jsonStore.APP_INSTANCE_ID_IS_SET | jsonStore.APP_MAJOR_IS_SET
                              | jsonStore.APP_MINOR_IS_SET | jsonStore.CLIENT_SRV_OP_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_DEFS);

    jsonStore.m_parsed_mask  = jsonStore.METHOD_ID_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION);

    jsonStore.m_parsed_mask = jsonStore.MAX_THREADS_IS_SET | jsonStore.MAX_TIMERS_IS_SET
                              | jsonStore.MAX_DISPATCHERS_IS_SET | jsonStore.DISPATCH_QUEUE_LIMIT_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_THREAD_CONFIG);

    jsonStore.m_parsed_mask = jsonStore.UDP_MAX_UDP_RX_BUF_SIZE_IS_SET | jsonStore.UDP_CANCEL_OVERLAP_DATA_IS_SET
                              | jsonStore.UDP_SEGMENT_WAIT_TIME_IS_SET;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStore.pop_state());
    ASSERT_NE(jsonStore.m_parser_state, jsonStore.STATE_RECEIVED_TP);

    jsonStoreSD.m_parsed_mask = jsonStoreSD.SOCKET_POLLING_TIMEOUT_IS_SET | jsonStoreSD.SOCKET_POLLING_PERIOD_IS_SET;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SOCKET_POLLING;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(jsonStoreSD.pop_state());
    ASSERT_NE(jsonStoreSD.m_parser_state, jsonStoreSD.STATE_SOCKET_POLLING);
}

/**
 * \test Tests the behavior of CloseObjectAndLeaveSubnode() when
 *       parameters are incomplete
 *
 * Expected:
 * - Return value is always false
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_INCOMPLETE_PARAMETERS)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, aa_config_local);
    jsonStore.m_skip_states = 0;
    jsonStore.m_config_storer.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    jsonStore.m_config_storer.m_srv_cfg->static_sd_enabled = false;

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_PREFIX);

    jsonStoreSD.m_parsed_mask  = 0;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SD;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_AA;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_APPLICATION;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable()); 
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable()); 
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_INITIAL_OFFER;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_INITIAL_FIND;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_KEEP_ALIVE;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_KEEP_ALIVE;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SO_RCV_BUF;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_DEST;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_EVENT_GROUPS_MULTICAST;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENTS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_METHODS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_TLS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_DST_PORT;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_EVENT_GROUPS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_EVENT_GROUPS_REQUEST_RESPONSE;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStoreSD.m_parsed_mask  = 0x3456U;
    jsonStoreSD.m_stack_index  = 2;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
    EXPECT_FALSE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_DEFS;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_THREAD_CONFIG;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_SOCKET_POLLING;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());

    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_RECEIVED_TP;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());
}

/**
 * \test Tests the behavior of CloseObjectAndLeaveSubnode() when
 *       m_parser_state is invalid
 *
 * Expected:
 * - Return value is false
 * - m_parser_state matches configured value
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_WRONG_STATE)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY;
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_parser_state, jsonStore.STATE_APPLICATION_CLIENT_SERVER_OPERATION_ARRAY);
}

/**
 * \test Tests the behavior of CloseObjectAndLeaveSubnode() when
 *       m_skip_states is 2
 *
 * Expected:
 * - Return value is true
 * - m_skip_states is 1
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_SKIP)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    jsonStore.m_parsed_mask  = 0x3456U;
    jsonStore.m_skip_states  = 2;
    jsonStore.m_stack_index  = 2;
    jsonStore.m_parser_state = jsonStore.STATE_PREFIX;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_EQ(jsonStore.m_skip_states, 1);
}

/** \test Tests the behavior of CloseObjectAndLeaveSubnode() for TTL
 *        of vlans array
 *
 * Expected:
 * - returns true when ipv4_ttl is set or not for both SD and AA config
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_TTL)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, sd_config_local);
    jsonStore.m_config_type = e_config_app::AA;

    // Test case for STATE_SERVICE_VLANS for AA when ipv4 ttl is set
    jsonStore.m_parsed_mask = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.SERVICES_KEEP_ALIVE_IS_SET
                              | jsonStore.UDP_COL_BUFF_SIZE_IS_SET | jsonStore.TLS_SECURE_COM_PROPS_IS_SET
                              | jsonStore.IPV4_TTL_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_REQ_SERVICE_VLANS for AA when ipv4 ttl is set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET | jsonStore.IPV4_TTL_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_SERVICE_VLANS for AA when ipv4 ttl is not set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.SERVICES_KEEP_ALIVE_IS_SET
                              | jsonStore.UDP_COL_BUFF_SIZE_IS_SET | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_SERVICE_VLANS for AA when keep alive is not set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_REQ_SERVICE_VLANS for AA when ipv4 ttl is not set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_REQ_SERVICE_VLANS for AA when keep alive is not set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SRC_IPV4_ADDRESS_IS_SET | jsonStore.SRC_IPV4_ADDRESS_PRIO_IS_SET
                              | jsonStore.SERVICES_SRC_PORT_IS_SET | jsonStore.UDP_COL_BUFF_SIZE_IS_SET
                              | jsonStore.TLS_SECURE_COM_PROPS_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    jsonStore.m_config_type = e_config_app::SD;
    // Test case for STATE_SERVICE_VLANS for SD when ipv4 ttl is set
    store_services_is_invoked = false;
    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET | jsonStoreSD.IPV4_TTL_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_SERVICE_VLANS for SD when ipv4 ttl is not set
    store_services_is_invoked = false;
    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_REQ_SERVICE_VLANS for SD when ipv4 ttl is set
    store_services_is_invoked = false;
    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET | jsonStoreSD.IPV4_TTL_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_REQ_SERVICE_VLANS for SD when ipv4 ttl is not set
    store_services_is_invoked = false;
    jsonStoreSD.m_parsed_mask = jsonStoreSD.SRC_IPV4_ADDRESS_IS_SET | jsonStoreSD.SERVICES_SRC_PORT_IS_SET
                                | jsonStoreSD.SERVICES_SD_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_VLANS;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);
}

/** \test Tests the behavior of CloseObjectAndLeaveSubnode() for vlan priority
 *
 * Expected:
 * - returns true when vlan priority is set or not for both SD and AA config
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_VLAN_Priority)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    JsonStore jsonStoreSD(ara::com::someip::e_config_app::SD, sd_config_local);
    jsonStore.m_config_storer.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    jsonStore.m_config_storer.m_srv_cfg->static_sd_enabled = false;

    // Test for parsing of service_instance_priority in AA
    // Test case for STATE_SERVICE for AA when service_instance_priority is set
    jsonStore.m_parsed_mask = jsonStore.SERVICE_ID_IS_SET | jsonStore.INSTANCE_ID_IS_SET | jsonStore.MAJOR_IS_SET
                              | jsonStore.MINOR_IS_SET | jsonStore.VLANS_ARRAY_IS_SET | jsonStore.EVENTGROUPS_ARR_IS_SET
                              | jsonStore.EVENTS_ARR_IS_SET | jsonStore.METHODS_ARR_IS_SET
                              | jsonStore.SERVICE_INSTANCE_PRIO_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable());
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test case for STATE_SERVICE for AA when service_instance_priority is not set
    store_services_is_invoked = false;
    jsonStore.m_parsed_mask   = jsonStore.SERVICE_ID_IS_SET | jsonStore.INSTANCE_ID_IS_SET | jsonStore.MAJOR_IS_SET
                              | jsonStore.MINOR_IS_SET | jsonStore.VLANS_ARRAY_IS_SET | jsonStore.EVENTGROUPS_ARR_IS_SET
                              | jsonStore.EVENTS_ARR_IS_SET | jsonStore.METHODS_ARR_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    EXPECT_TRUE(jsonStore.m_config_storer.verify_static_sd_enable());
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());
    EXPECT_TRUE(store_services_is_invoked);

    // Test for parsing of src_reliable_port_priority and src_unreliable_port_priority in AA
    // Test case for STATE_SERVICE for AA when src_reliable_port_priority and src_unreliable_port_priority is set
    jsonStore.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                              | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when src_reliable_port_priority and src_unreliable_port_priority is set
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_SERVICE for AA when src_reliable_port_priority and src_unreliable_port_priority is not set
    jsonStore.m_parsed_mask  = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when src_reliable_port_priority and src_unreliable_port_priority is not set
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test for parsing of src_reliable_port_priority and src_unreliable_port_priority in SD
    // Test case for STATE_SERVICE for SD when src_reliable_port_priority and src_unreliable_port_priority is set
    jsonStoreSD.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                                | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for SD when src_reliable_port_priority and src_unreliable_port_priority is set
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test case for STATE_SERVICE for SD when src_reliable_port_priority and src_unreliable_port_priority is not set
    jsonStoreSD.m_parsed_mask  = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for SD when src_reliable_port_priority and src_unreliable_port_priority is not set
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SRC_PORT;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test for parsing of static_sd_src_ipv4_address_priority in AA
    // Test case for STATE_SERVICE for AA when static_sd_src_ipv4_address_priority is set
    jsonStore.m_parsed_mask = jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.STATIC_SD_SRC_PORT_IS_SET
                              | jsonStore.STATIC_SD_DEST_LISTS_IS_SET | jsonStore.IPV4_ADR_SD_PRIO_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when static_sd_src_ipv4_address_priority is set
    jsonStore.m_parsed_mask = jsonStore.STATIC_SD_SRC_PORT_IS_SET | jsonStore.STATIC_DST_PORT_IS_SET
                              | jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.IPV4_DST_ADR_IS_SET
                              | jsonStore.IPV4_ADR_SD_PRIO_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_SERVICE for AA when static_sd_src_ipv4_address_priority is not set
    jsonStore.m_parsed_mask = jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.STATIC_SD_SRC_PORT_IS_SET
                              | jsonStore.STATIC_SD_DEST_LISTS_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when static_sd_src_ipv4_address_priority is not set
    jsonStore.m_parsed_mask = jsonStore.STATIC_SD_SRC_PORT_IS_SET | jsonStore.STATIC_DST_PORT_IS_SET
                              | jsonStore.IPV4_ADR_SD_IS_SET | jsonStore.IPV4_DST_ADR_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SD_CONFIG;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test for parsing of static_sd_src_reliable_port_priority and static_sd_src_unreliable_port_priority in AA
    // Test case for STATE_SERVICE for AA when static_sd_src_reliable_port_priority and
    // static_sd_src_unreliable_port_priority is set
    jsonStore.m_parsed_mask = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET
                              | jsonStore.SRC_UDP_PORT_PRIO_IS_SET | jsonStore.SRC_TCP_PORT_PRIO_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when static_sd_src_reliable_port_priority and
    // static_sd_src_unreliable_port_priority is set
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_SERVICE for AA when static_sd_src_reliable_port_priority and
    // static_sd_src_unreliable_port_priority is not set
    jsonStore.m_parsed_mask  = jsonStore.SRC_UDP_PORT_IS_SET | jsonStore.SRC_TCP_PORT_IS_SET;
    jsonStore.m_parser_state = jsonStore.STATE_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for AA when static_sd_src_reliable_port_priority and
    // static_sd_src_unreliable_port_priority is not set
    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES_STATIC_SRC_PORT;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test for parsing of sd_priority in SD
    // Test case for STATE_SERVICE for SD when sd_priority is set
    jsonStoreSD.m_parsed_mask = jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET | jsonStoreSD.SD_PORT_IS_SET
                                | jsonStoreSD.SD_PRIO_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStore.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for SD when sd_priority is set
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test case for STATE_SERVICE for SD when sd_priority is not set
    jsonStoreSD.m_parsed_mask  = jsonStoreSD.IPV4_SD_MULTI_ADR_IS_SET | jsonStoreSD.SD_PORT_IS_SET;
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());

    // Test case for STATE_REQ_SERVICE for SD when sd_priority is not set
    jsonStoreSD.m_parser_state = jsonStoreSD.STATE_REQ_SERVICES_SERVICE_DISCOVERY;
    EXPECT_TRUE(jsonStoreSD.CloseObjectAndLeaveSubnode());
}

/** \test Tests the behavior of CloseObjectAndLeaveSubnode() services
 *
 * Expected:
 * - returns false when static_sd_enable is true and none of the ports are set
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_VerifyStaticSdEnableServices)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    source_endpoint_s dst_ip;

    jsonStore.m_parser_state = jsonStore.STATE_SERVICES;
    jsonStore.m_config_storer.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    jsonStore.m_config_storer.m_srv_cfg->static_sd_enabled = true;  
    dst_ip.tcp_port                                        = 0; 
    dst_ip.udp_port                                        = 0; 
    jsonStore.m_config_storer.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_FALSE(jsonStore.m_config_storer.verify_static_sd_enable());
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());
 
}

/** \test Tests the behavior of CloseObjectAndLeaveSubnode() required_services
 *
 * Expected:
 * - returns false when static_sd_enable is true and none of the ports are set
 */
TEST_F(JsonStoreTest, CloseObjectAndLeaveSubnode_VerifyStaticSdEnableReqServices)
{
    JsonStore jsonStore(ara::com::someip::e_config_app::AA, aa_config_local);
    source_endpoint_s dst_ip;

    jsonStore.m_parser_state = jsonStore.STATE_REQ_SERVICES;
    jsonStore.m_config_storer.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    jsonStore.m_config_storer.m_srv_cfg->static_sd_enabled = true;  
    dst_ip.tcp_port                                        = 0; 
    dst_ip.udp_port                                        = 0; 
    jsonStore.m_config_storer.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_FALSE(jsonStore.m_config_storer.verify_static_sd_enable());
    EXPECT_FALSE(jsonStore.CloseObjectAndLeaveSubnode());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
