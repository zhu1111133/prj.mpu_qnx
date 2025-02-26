#include "ara/com/e2e/e2e_error_domain.h"
#include "ara/core/vector.h"
#include "e2e/E2EProfiles.hpp"

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

#define private public
#include "e2e/e2e_types.hpp"
#undef private

namespace com
{
namespace e2e
{
namespace testing
{
using namespace com::e2e;
using namespace ara::com::e2e;
using Result = ara::com::e2e::Result;

/// @defgroup E2ETypes_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: E2ETypes_UT
///     :id: TS_UT_E2ETYPES
///     :status: accepted
///     :tests: SWS_CM_EXT_10474, SC_COM_E2E
///     :tags: test_interface, test_equi_class
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          InternalResult class and the correct definition of the enumerations
///          defined inside "e2e_types.hpp".
///
///      **Test Design**
///
///          Create various instances of InternalResult and call member
///          functions on it or check the enumeration values.
///
///          .. doxygengroup:: E2ETypes_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

struct ClassConversionTest
{
public:
    InternalResult inputResult;
    Result outputResult;
};

struct ErrConversionTest
{
public:
    InternalResult inputResult;
    E2EErrc outputErrCode;
};

/// @addtogroup E2ETypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Type conversion from "InternalResult" class to "Result" class**
///
/// **Test Steps**
///
///  1. Create various InternalResult instances with different
///     InternalProfileCheckStatus and SMState values.
///  2. Implicitly cast the InternalResult instances to Result.
///  3. Compare the result with expected values.
///
/// **Expected Result**
///
///  1. The results match the expected values.
///
/// @endverbatim
TEST(E2ETypes_UT, ConvertInternalResultToResult)
{
    // Init
    using IntProfChk = InternalProfileCheckStatus;
    using ProfChk    = ProfileCheckStatus;

    uint8_t const TCCount = 8;
    Result actualResult;

    // Setting test input and expected output
    ClassConversionTest testStruct[TCCount] = {
        {{IntProfChk::kCheckDisabled, SMState::kInit}, {ProfChk::kCheckDisabled, SMState::kInit}},       // TC1
        {{IntProfChk::kError, SMState::kInvalid}, {ProfChk::kError, SMState::kInvalid}},                 // TC2
        {{IntProfChk::kNoNewData, SMState::kNoData}, {ProfChk::kError, SMState::kNoData}},               // TC3
        {{IntProfChk::kNotAvailable, SMState::kNoData}, {ProfChk::kError, SMState::kNoData}},            // TC4
        {{IntProfChk::kOk, SMState::kValid}, {ProfChk::kOk, SMState::kValid}},                           // TC5
        {{IntProfChk::kWrongSequence, SMState::kInvalid}, {ProfChk::kWrongSequence, SMState::kInvalid}}, // TC6
        {{IntProfChk::kRepeated, SMState::kValid}, {ProfChk::kRepeated, SMState::kValid}},               // TC7
        {{static_cast<IntProfChk>(0xFF), static_cast<SMState>(0xFF)},
         {ProfChk::kError, static_cast<SMState>(0xFF)}} // TC8
    };

    // Running test loop.
    for (auto i = 0; i < TCCount; i++)
    {
        actualResult = static_cast<ara::com::e2e::Result>(testStruct[i].inputResult);

        EXPECT_EQ(actualResult.checkStatus, testStruct[i].outputResult.checkStatus)
            << "Failed in checkStatus TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.checkStatus
            << " Expected: " << (int)testStruct[i].outputResult.checkStatus;
        EXPECT_EQ(actualResult.smStatus, testStruct[i].outputResult.smStatus)
            << "Failed in SMState TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.smStatus
            << " Expected: " << (int)testStruct[i].outputResult.smStatus;
    }
}

/// @addtogroup E2ETypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Testing type conversion from "InternalResult" class
/// checkStatus to Errc enum**
///
/// **Test Steps**
///
///  1. Create various InternalResult instances with different
///     InternalProfileCheckStatus and SMState values.
///  2. Implicitly cast the InternalResult instances to E2EErrc.
///  3. Compare the result with expected values.
///
/// **Expected Result**
///
///  1. The results match the expected values.
///
/// @endverbatim
TEST(E2ETypes_UT, ConvertInternalResultToErrCode)
{
    // Init
    using ProfChk         = InternalProfileCheckStatus;
    using Errc            = E2EErrc;
    uint8_t const TCCount = 8;
    ara::com::e2e::E2EErrc actuale2eErrCode;

    // Setting test input and expected output
    ErrConversionTest testStruct[TCCount] = {
        {{ProfChk::kCheckDisabled, SMState::kValid}, Errc::kOk},                 // TC1
        {{ProfChk::kError, SMState::kValid}, Errc::kError},                      // TC2
        {{ProfChk::kNoNewData, SMState::kValid}, Errc::kNoNewData},              // TC3
        {{ProfChk::kNotAvailable, SMState::kValid}, Errc::kNotAvailable},        // TC4
        {{ProfChk::kOk, SMState::kValid}, Errc::kOk},                            // TC5
        {{ProfChk::kWrongSequence, SMState::kValid}, Errc::kWrongSequence},      // TC6
        {{ProfChk::kRepeated, SMState::kValid}, Errc::kRepeated},                // TC7
        {{static_cast<ProfChk>(0xFF), static_cast<SMState>(0xFF)}, Errc::kError} // TC8
    };
    for (auto i = 0; i < TCCount; i++)
    {
        actuale2eErrCode = static_cast<ara::com::e2e::E2EErrc>(testStruct[i].inputResult);

        EXPECT_EQ(actuale2eErrCode, testStruct[i].outputErrCode)
            << "Failed in TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.checkStatus
            << " Expected: " << (int)testStruct[i].outputErrCode;
    }
}

/// @addtogroup E2ETypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Testing the values of MessageType enum**
///
/// **Test Steps**
///
///  1. Compare the underlying integers of MessageType values to expected
///     values.
///
/// **Expected Result**
///
///  1. The values match.
///
/// @endverbatim
TEST(E2ETypes_UT, MessageTypeEnum)
{
    EXPECT_EQ(static_cast<uint8_t>(MessageType::kRequest), 0u)
        << "kRequest value mismatches AUTOSAR STD_MESSAGETYPE_REQUEST(0)";
    EXPECT_EQ(static_cast<uint8_t>(MessageType::kResponse), 1u)
        << "kResponse value mismatches AUTOSAR STD_MESSAGETYPE_RESPONSE (1)";
}

/// @addtogroup E2ETypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Testing the values of MessageResult enum**
///
/// **Test Steps**
///
///  1. Compare the underlying integers of MessageResult values to expected
///     values.
///
/// **Expected Result**
///
///  1. The values match.
///
/// @endverbatim
TEST(E2ETypes_UT, MessageResultEnum)
{
    EXPECT_EQ(static_cast<uint8_t>(MessageResult::kOk), 0u) << "kOk value mismatches AUTOSAR STD_MESSAGERESULT_OK(0)";
    EXPECT_EQ(static_cast<uint8_t>(MessageResult::kError), 1u)
        << "kError value mismatches AUTOSAR STD_MESSAGERESULT_ERROR (1)";
}
} // namespace testing
} // namespace e2e
} // namespace com
