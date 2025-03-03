/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "ara/com/e2e/types.h"
#include "ara/com/types.h"

#include "gtest/gtest.h"

/// @defgroup Types_UT_tests ara_com_types UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Types_UT
///     :id: TS_UT_Types
///     :status: accepted
///     :tests: SWS_CM_00301, SWS_CM_00303, SWS_CM_00304, SWS_CM_00308, SWS_CM_00309, SWS_CM_00310,
///             SWS_CM_00311, SWS_CM_00319, SWS_CM_00383, SWS_CM_01019, SWS_CM_90421, SWS_CM_90422
///
///         **Test Design**
///
///            Testing of ara com data types.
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
///
///  1. Check that ara::com::e2e::ProfileCheckStatus enum exists
///  2. Check the existence of required profile check status types
///
/// **Expected Result:**
///     The enumeration ara::com::e2e::ProfileCheckStatus exists.
///     The following types are present:
/// 		 1. kOk
///			 2. kRepeated
///			 3. kWrongSequence
///			 4. kError
///			 5. kCheckDisabled
/// @endverbatim
//@ID{[SWS_CM_90421]}
TEST(E2E_Types_UT, ProfileCheckStatus)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::e2e::ProfileCheckStatus>::value);

    // Check that the enum contains the expected sample results.
    static_cast<void>(ara::com::e2e::ProfileCheckStatus::kOk);
    static_cast<void>(ara::com::e2e::ProfileCheckStatus::kRepeated);
    static_cast<void>(ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    static_cast<void>(ara::com::e2e::ProfileCheckStatus::kError);
    static_cast<void>(ara::com::e2e::ProfileCheckStatus::kCheckDisabled);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::e2e::SMState is defined correctly**
///
/// **Test Steps**
///
///  1. Check that ara::com::e2e::SMState enum exists
///  2. Check the existence of required e2e states
///
/// **Expected Result:**
///     The enumeration ara::com::e2e::SMState exists.
///     The following states are present:
/// 		 1. kValid
///			 2. kNoData
///			 3. kInit
///			 4. kInvalid
///			 5. kStateMDisabled
/// @endverbatim
//@ID{[SWS_CM_90422]}
TEST(E2E_Types_UT, SMState)
{
    // Check that the enum class exists.
    ASSERT_TRUE(std::is_enum<ara::com::e2e::SMState>::value);

    // Check that the enum contains the expected sample results.
    static_cast<void>(ara::com::e2e::SMState::kValid);
    static_cast<void>(ara::com::e2e::SMState::kNoData);
    static_cast<void>(ara::com::e2e::SMState::kInit);
    static_cast<void>(ara::com::e2e::SMState::kInvalid);
    static_cast<void>(ara::com::e2e::SMState::kStateMDisabled);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ara::com::MethodCallProcessingMode is defined correctly**
///
/// **Test Steps**
///
///  1. Check that ara::com::MethodCallProcessingMode enum exists
///  2. Check the existence of required method modes processing modes types
///
/// **Expected Result:**
///     The enumeration ara::com::MethodCallProcessingMode exists.
///     The following types are present:
/// 		 1. kPoll
///			 2. kEvent
///			 3. kEventSingleThread
/// @endverbatim
//@ID{[SWS_CM_00301]}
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
/// **Test Case: Check ara::com::FindServiceHandler is defined correctly.**
///
/// **Test Steps**
///     Compare the ara::com::FindServiceHandler with a void std::function which
///     takes a ServiceHandleContainer and FindServiceHandle using std::is_same
///
/// **Expected Result:**
///     std::is_same returns a true value
///
/// @endverbatim
//@ID{[SWS_CM_00383]}
TEST(FindServiceHandler_Types_UT, FindServiceHandler)
{
    bool isSame = std::is_same<ara::com::FindServiceHandler<uint8_t>, 
                    std::function<void(ara::com::ServiceHandleContainer<uint8_t>, ara::com::FindServiceHandle)>>::value;

    ASSERT_TRUE(isSame);

}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
/// **Test Steps**
///
///  1. Check various ara::com types and values
///
/// **Expected Result:**
///
///  1. The types and values are according to expectations in the test code
///
/// @endverbatim
TEST(AraComTypes_UT, TypesHeaderDefinitions)
{
    // ServiceHandleContainer (SWS_CM_00304)
    ASSERT_TRUE(std::is_class<ara::com::ServiceHandleContainer<uint8_t>>::value);
    bool isSameServiceHandleContainer
        = std::is_same<ara::com::ServiceHandleContainer<uint8_t>, ara::core::Vector<uint8_t>>::value;
    ASSERT_TRUE(isSameServiceHandleContainer);

    // SampleAllocateePtr (SWS_CM_00308)
    ASSERT_TRUE(std::is_class<ara::com::SampleAllocateePtr<uint8_t>>::value);

    // EventReceiveHandler (SWS_CM_00309)
    ASSERT_TRUE(std::is_class<ara::com::EventReceiveHandler>::value);
    bool isSameEventReceiveHandler = std::is_same<ara::com::EventReceiveHandler, std::function<void(void)>>::value;
    ASSERT_TRUE(isSameEventReceiveHandler);

    // SubscriptionState (SWS_CM_00310)
    ASSERT_TRUE(std::is_enum<ara::com::SubscriptionState>::value);
    bool isSameSubscriptionState = std::is_same<std::underlying_type<ara::com::SubscriptionState>::type, uint8_t>::value;
    ASSERT_TRUE(isSameSubscriptionState);
    static_cast<void>(ara::com::SubscriptionState::kSubscribed);
    static_cast<void>(ara::com::SubscriptionState::kNotSubscribed);
    static_cast<void>(ara::com::SubscriptionState::kSubscriptionPending);

    // SubscriptionStateChangeHandler (SWS_CM_00311)
    bool isSameSubscriptionStateChangeHandler = std::is_same<ara::com::SubscriptionStateChangeHandler,
                                                             std::function<void(ara::com::SubscriptionState)>>::value;
    ASSERT_TRUE(isSameSubscriptionStateChangeHandler);

    // SubscriptionStateChangeHandler (SWS_CM_00319)
    bool isSameInstanceIdentifierContainer
        = std::is_same<ara::com::InstanceIdentifierContainer, ara::core::Vector<ara::com::InstanceIdentifier>>::value;
    ASSERT_TRUE(isSameInstanceIdentifierContainer);

    // remaining definitions in 'types' header file (SWS_CM_01019)
    ASSERT_TRUE(std::is_class<ara::com::InstanceIdentifier>::value);
    ASSERT_TRUE(std::is_class<ara::com::FindServiceHandle>::value);
    ASSERT_TRUE(std::is_class<ara::com::FindServiceHandler<uint8_t>>::value);
    ASSERT_TRUE(std::is_class<ara::com::SamplePtr<uint8_t>>::value);
}

/// @addtogroup Types_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///     Check FindServiceHandle operators ==, < and =.
/// **Test Steps**
///
///  1. Check that the "<" operator does the comparison correctly.
///
/// **Expected Result:**
///   Comparison returns true.
///
///  2. Check that the "=" operator works correctly.
///
/// **Expected Result:**
///   Comparison returns true.
///
///  3. Check that the "==" operator doest the comparison correctly.
/// **Expected Result:**
///   Comparison returns true.
///
/// @ID{[SWS_CM_00303]}
/// @endverbatim
TEST(FindServiceHandle_Types_UT, FindServiceHandle)
{   
    //Create 2 instances of the FindServiceHandle class.
    ara::com::FindServiceHandle findServiceHandle_0{ara::com::NetworkBindingEnum::IPC, 0};
    ara::com::FindServiceHandle findServiceHandle_1{ara::com::NetworkBindingEnum::IPC, 1};
    ara::com::FindServiceHandle findServiceHandle_2{ara::com::NetworkBindingEnum::SOME_IP, 1};

    //Check that the "<" works correclty for both IPC and SOMEIP.
    EXPECT_TRUE(findServiceHandle_0 < findServiceHandle_1);
    EXPECT_TRUE(findServiceHandle_1 < findServiceHandle_2);

    //Check that the "=" operator works correctly.
    findServiceHandle_0 = findServiceHandle_1;
    EXPECT_EQ(findServiceHandle_0 , findServiceHandle_1);

    //Check that the "==" operator works.
    EXPECT_TRUE(findServiceHandle_0 == findServiceHandle_1);

}
