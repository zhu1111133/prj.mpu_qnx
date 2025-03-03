//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024, Robert Bosch GmbH/ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#include "ara/com/e2e/types.h"
#include "ara/com/types.h"

#include "gtest/gtest.h"

/// @defgroup Types_UT_tests ara_com_types UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2E_Types_UT
///     :id: TS_UT_Types
///     :status: accepted
///     :tests: SWS_CM_EXT_00301_1, SWS_CM_EXT_00303_1, SWS_CM_EXT_00304_1, SWS_CM_EXT_00308_1, SWS_CM_EXT_00309_1,
///             SWS_CM_EXT_00310_1, SWS_CM_EXT_00311, SWS_CM_EXT_00319_1, SWS_CM_EXT_00383_1, SWS_CM_EXT_01019,
///             SWS_CM_EXT_90421_1, SWS_CM_EXT_90422_1, SWS_CM_EXT_00400
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of ara com data types.
///
///     **Test Design**
///
///         Check the various member functions of types.
///
///         .. doxygengroup:: Types_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::e2e::ProfileCheckStatus is defined correctly**
///
/// **Test Steps**
///  1. Check that ara::com::e2e::ProfileCheckStatus enum exists.
///  2. Check the value of required profile check status types.
///
/// **Expected Result:**
///  The enumeration ara::com::e2e::ProfileCheckStatus exists.
///  The following types are correct:
///  1. kOk
///  2. kRepeated
///  3. kWrongSequence
///  4. kError
///  5. kCheckDisabled
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90421_1]}
TEST(E2E_Types_UT, ProfileCheckStatus)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::e2e::ProfileCheckStatus>::value);

    // Check that the enumeration value is correct
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::ProfileCheckStatus::kOk), 0U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::ProfileCheckStatus::kRepeated), 1U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::ProfileCheckStatus::kWrongSequence), 2U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::ProfileCheckStatus::kError), 3U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::ProfileCheckStatus::kCheckDisabled), 4U);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::e2e::SMState is defined correct**
///
/// **Test Steps**
///  1. Check that ara::com::e2e::SMState enum exists.
///  2. Check the value of required state management states.
///
/// **Expected Result**
///  The enumeration ara::com::e2e::SMState exists.
///  The following states are correct:
///  1. kValid
///  2. kNoData
///	 3. kInit
///	 4. kInvalid
///	 5. kStateMDisabled
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90422_1]}
TEST(E2E_Types_UT, SMState)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::e2e::SMState>::value);

    // Check that the enumeration value is correct.
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::SMState::kValid), 0U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::SMState::kNoData), 1U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::SMState::kInit), 2U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::SMState::kInvalid), 3U);
    EXPECT_EQ(static_cast<uint8_t>(ara::com::e2e::SMState::kStateMDisabled), 4U);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::MethodCallProcessingMode is defined correctly**
///
/// **Test Steps**
///  1. Check that ara::com::MethodCallProcessingMode enum exists.
///  2. Check the existence of required method modes processing modes types.
///
/// **Expected Result**
///  The enumeration ara::com::MethodCallProcessingMode exists.
///  The following types are present:
///  1. kPoll
///  2. kEvent
///	 3. kEventSingleThread
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00301_1]}
TEST(COM_Processing_Modes_Types_UT, ComMethodCallProcessingModes)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::MethodCallProcessingMode>::value);

    // Check that the enum contains the expected values.
    static_cast<void>(ara::com::MethodCallProcessingMode::kPoll);
    static_cast<void>(ara::com::MethodCallProcessingMode::kEvent);
    static_cast<void>(ara::com::MethodCallProcessingMode::kEventSingleThread);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::FindServiceHandler is defined correctly**
///
/// **Test Steps**
///  1. Compare the ara::com::FindServiceHandler with a void std::function which
///     takes a ServiceHandleContainer and FindServiceHandle using std::is_same.
///
/// **Expected Result**
///  std::is_same returns a true value.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00383_1]}
TEST(FindServiceHandler_Types_UT, FindServiceHandler)
{
    bool isSame = std::is_same<
        ara::com::FindServiceHandler<uint8_t>,
        std::function<void(ara::com::ServiceHandleContainer<uint8_t>, ara::com::FindServiceHandle)>>::value;

    ASSERT_TRUE(isSame);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check various ara::com types and values**
///
/// **Test Steps**
///  1. Check types and values for the following ara::com members: ServiceHandleContainer, SampleAllocateePtr,
///  EventReceiveHandler, SubscriptionState, SubscriptionStateChangeHandler, InstanceIdentifierContainer,
///  InstanceIdentifier, FindServiceHandle, FindServiceHandler, SamplePtr.
///
/// **Expected Result**
///  The types and values are according to expectations in the test code.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00304_1]}
// @ID{[SWS_CM_EXT_00308_1]}
// @ID{[SWS_CM_EXT_00309_1]}
// @ID{[SWS_CM_EXT_00310_1]}
// @ID{[SWS_CM_EXT_00311]}
// @ID{[SWS_CM_EXT_00319_1]}
// @ID{[SWS_CM_EXT_01019]}
TEST(AraComTypes_UT, TypesHeaderDefinitions)
{
    // ServiceHandleContainer (SWS_CM_EXT_00304_1)
    ASSERT_TRUE(std::is_class<ara::com::ServiceHandleContainer<uint8_t>>::value);
    bool isSameServiceHandleContainer
        = std::is_same<ara::com::ServiceHandleContainer<uint8_t>, ara::core::Vector<uint8_t>>::value;
    ASSERT_TRUE(isSameServiceHandleContainer);

    // SampleAllocateePtr (SWS_CM_EXT_00308_1)
    ASSERT_TRUE(std::is_class<ara::com::SampleAllocateePtr<uint8_t>>::value);

    // EventReceiveHandler (SWS_CM_EXT_00309_1)
    ASSERT_TRUE(std::is_class<ara::com::EventReceiveHandler>::value);
    bool isSameEventReceiveHandler = std::is_same<ara::com::EventReceiveHandler, std::function<void(void)>>::value;
    ASSERT_TRUE(isSameEventReceiveHandler);

    // SubscriptionState (SWS_CM_EXT_00310_1)
    ASSERT_TRUE(std::is_enum<ara::com::SubscriptionState>::value);
    bool isSameSubscriptionState = std::is_same<std::underlying_type<ara::com::SubscriptionState>::type, uint8_t>::value;
    ASSERT_TRUE(isSameSubscriptionState);
    static_cast<void>(ara::com::SubscriptionState::kSubscribed);
    static_cast<void>(ara::com::SubscriptionState::kNotSubscribed);
    static_cast<void>(ara::com::SubscriptionState::kSubscriptionPending);

    // SubscriptionStateChangeHandler (SWS_CM_EXT_00311)
    bool isSameSubscriptionStateChangeHandler = std::is_same<ara::com::SubscriptionStateChangeHandler,
                                                             std::function<void(ara::com::SubscriptionState)>>::value;
    ASSERT_TRUE(isSameSubscriptionStateChangeHandler);

    // InstanceIdentifierContainer (SWS_CM_EXT_00319_1)
    bool isSameInstanceIdentifierContainer
        = std::is_same<ara::com::InstanceIdentifierContainer, ara::core::Vector<ara::com::InstanceIdentifier>>::value;
    ASSERT_TRUE(isSameInstanceIdentifierContainer);

    // remaining definitions in 'types' header file (SWS_CM_EXT_01019)
    ASSERT_TRUE(std::is_class<ara::com::InstanceIdentifier>::value);
    ASSERT_TRUE(std::is_class<ara::com::FindServiceHandle>::value);
    ASSERT_TRUE(std::is_class<ara::com::FindServiceHandler<uint8_t>>::value);
    ASSERT_TRUE(std::is_class<ara::com::SamplePtr<uint8_t>>::value);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check FindServiceHandle operators ==, <, =, and uint64_t**
///
/// **Test Steps**
///  1. Check that the "<" operator does the comparison correctly.
///  2. Check that the "uint64_t" operator does the conversion correctly.
///  3. Check that the "=" operator works correctly.
///  4. Check that the "==" operator does the comparison correctly.
///
/// **Expected Result:**
///  All comparisons/conversions return true.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00303_1]}
TEST(FindServiceHandle_Types_UT, FindServiceHandleOperators)
{
    // Check that the "<" works correctly for all deployments.
    // Handles are in ascending order so handles[i] < handles[j] for i < j, i > 0
    // Order is deployment - id
    std::vector<ara::com::FindServiceHandle> handles = {{static_cast<ara::com::NetworkBindingEnum>(50U), 200},
                                                        {ara::com::NetworkBindingEnum::RESERVED, 100},
                                                        {ara::com::NetworkBindingEnum::IMPLICIT, 30},
                                                        {ara::com::NetworkBindingEnum::IMPLICIT, 40},
                                                        {ara::com::NetworkBindingEnum::IPC, 10},
                                                        {ara::com::NetworkBindingEnum::IPC, 15},
                                                        {ara::com::NetworkBindingEnum::SOME_IP, 3},
                                                        {ara::com::NetworkBindingEnum::SOME_IP, 4}};

    for (auto it = handles.begin() + 1; it != handles.end(); ++it)
    {
        for (auto jt = it + 1; jt != handles.end(); ++jt)
        {
            EXPECT_TRUE(*it < *jt);
        }
    }

    // Compute the uint64_t handle by checking the deployment
    for (auto& handle : handles)
    {
        uint64_t expectedId = 0UL;
        if (handle.hasSomeipBinding())
        {
            expectedId += 1UL << 63UL;
            uint64_t id = handle.id(ara::com::NetworkBindingEnum::SOME_IP);
            expectedId += id << 32UL;
        }
        if (handle.hasIpcBinding())
        {
            expectedId += 1UL << 62UL;
            uint64_t id = handle.id(ara::com::NetworkBindingEnum::IPC);
            expectedId += id << 16UL;
        }
        if (handle.hasImplicitBinding())
        {
            expectedId += 1UL << 61UL;
            uint64_t id = handle.id(ara::com::NetworkBindingEnum::IMPLICIT);
            expectedId += id;
        }
        if (!handle.hasSomeipBinding() && !handle.hasIpcBinding() && !handle.hasImplicitBinding())
        {
            // Reserved/default binding shouldn't change anything
            uint64_t id = handle.id(ara::com::NetworkBindingEnum::RESERVED);
            expectedId += id;

            id = handle.id(static_cast<ara::com::NetworkBindingEnum>(50U));
            expectedId += id;
        }
        EXPECT_EQ(static_cast<uint64_t>(handle), expectedId);
    }

    // Check that the "=" operator works correctly.
    handles[0] = handles[1];
    EXPECT_EQ(handles[0], handles[1]);

    // Check that the "==" operator works.
    EXPECT_TRUE(handles[0] == handles[1]);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::DeploymentType is defined correctly**
///
/// **Test Steps**
///  1. Check that ara::com::DeploymentType enum exists.
///  2. Check the existence of enum values.
///
/// **Expected Result**
///  The enumeration ara::com::DeploymentType exists.
///  The following types are present:
///  1. RESERVED = 0
///  2. IMPLICIT
///	 3. IPC
///  4. SOME_IP
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00400]}
TEST(COM_DeploymentType_UT, ComDeploymentType)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::DeploymentType>::value);
    bool isCorrectType = std::is_same<std::underlying_type<ara::com::DeploymentType>::type, uint8_t>::value;
    ASSERT_TRUE(isCorrectType);

    // Check that the enum contains the expected values.
    static_cast<void>(ara::com::DeploymentType::RESERVED);
    static_cast<void>(ara::com::DeploymentType::IMPLICIT);
    static_cast<void>(ara::com::DeploymentType::IPC);
    static_cast<void>(ara::com::DeploymentType::SOME_IP);
    EXPECT_EQ(static_cast<uint32_t>(ara::com::DeploymentType::RESERVED), 0U);
}
