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
/**
 * @test Type conversion from "InternalResult" class to "Result" class.
 *
 * Setting the InternalResult instance with all possible values, and checking if
 * the Result class gets the equivalent values for the checkStatus, and same values
 * for the SMStatus.
 */
TEST(e2e_types_UT, ConvertInternalResultToResult)
{
    // Init
    using IntProfChk = InternalProfileCheckStatus;
    using ProfChk    = ProfileCheckStatus;

    uint8_t const TCCount = 7;
    Result actualResult;

    // Setting test input and expected output
    ClassConversionTest testStruct[TCCount] = {
        {{IntProfChk::kCheckDisabled, SMState::kInit}, {ProfChk::kCheckDisabled, SMState::kInit}},       // TC1
        {{IntProfChk::kError, SMState::kInvalid}, {ProfChk::kError, SMState::kInvalid}},                 // TC2
        {{IntProfChk::kNoNewData, SMState::kNoData}, {ProfChk::kError, SMState::kNoData}},               // TC3
        {{IntProfChk::kNotAvailable, SMState::kNoData}, {ProfChk::kError, SMState::kNoData}},            // TC4
        {{IntProfChk::kOk, SMState::kValid}, {ProfChk::kOk, SMState::kValid}},                           // TC5
        {{IntProfChk::kWrongSequence, SMState::kInvalid}, {ProfChk::kWrongSequence, SMState::kInvalid}}, // TC6
        {{IntProfChk::kRepeated, SMState::kValid}, {ProfChk::kRepeated, SMState::kValid}}                // TC7
    };

    // Running test loop.
    for (auto i = 0; i < TCCount; i++)
    {
        actualResult = testStruct[i].inputResult;

        EXPECT_EQ(actualResult.checkStatus, testStruct[i].outputResult.checkStatus)
            << "Failed in checkStatus TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.checkStatus
            << " Expected: " << (int)testStruct[i].outputResult.checkStatus;
        EXPECT_EQ(actualResult.smStatus, testStruct[i].outputResult.smStatus)
            << "Failed in SMState TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.smStatus
            << " Expected: " << (int)testStruct[i].outputResult.smStatus;
    }
}

/**
 * @brief Testing type conversion from "internalResult" class checkStatus to Errc enum.
 *
 * Setting the internalResult instance with all possible values, and checking if
 * the Result Errc gets the equivalent values for the checkStatus.
 */
TEST(e2e_types_UT, ConvertInternalResultToErrCode)
{
    // Init
    using ProfChk         = InternalProfileCheckStatus;
    using Errc            = E2EErrc;
    uint8_t const TCCount = 7;
    ara::com::e2e::E2EErrc actuale2eErrCode;

    // Setting test input and expected output
    ErrConversionTest testStruct[TCCount] = {
        {{ProfChk::kCheckDisabled, SMState::kValid}, Errc::kOk},            // TC1
        {{ProfChk::kError, SMState::kValid}, Errc::kError},                 // TC2
        {{ProfChk::kNoNewData, SMState::kValid}, Errc::kNoNewData},         // TC3
        {{ProfChk::kNotAvailable, SMState::kValid}, Errc::kNotAvailable},   // TC4
        {{ProfChk::kOk, SMState::kValid}, Errc::kOk},                       // TC5
        {{ProfChk::kWrongSequence, SMState::kValid}, Errc::kWrongSequence}, // TC6
        {{ProfChk::kRepeated, SMState::kValid}, Errc::kRepeated}            // TC7
    };
    for (auto i = 0; i < TCCount; i++)
    {
        actuale2eErrCode = testStruct[i].inputResult;

        EXPECT_EQ(actuale2eErrCode, testStruct[i].outputErrCode)
            << "Failed in TC# " << i + 1 << " Input: " << (int)testStruct[i].inputResult.checkStatus
            << " Expected: " << (int)testStruct[i].outputErrCode;
    }
}

/**
 * @brief Testing the values of MessageType enum.
 *
 * Check the kRequest and kResponse values to be as STD_MESSAGETYPE_REQUEST (0) and STD_MESSAGETYPE_RESPONSE (1)
 */
TEST(e2e_types_UT, MessageTypeEnum)
{
    EXPECT_EQ(static_cast<uint8_t>(MessageType::kRequest), 0u)
        << "kRequest value mismatches AUTOSAR STD_MESSAGETYPE_REQUEST(0)";
    EXPECT_EQ(static_cast<uint8_t>(MessageType::kResponse), 1u)
        << "kResponse value mismatches AUTOSAR STD_MESSAGETYPE_RESPONSE (1)";
}

/**
 * @brief Testing the values of MessageResult enum.
 *
 * Check the kOk and kError values to be as STD_MESSAGERESULT_OK (0) and STD_MESSAGERESULT_ERROR (1)
 */
TEST(e2e_types_UT, MessageResultEnum)
{
    EXPECT_EQ(static_cast<uint8_t>(MessageResult::kOk), 0u) << "kOk value mismatches AUTOSAR STD_MESSAGERESULT_OK(0)";
    EXPECT_EQ(static_cast<uint8_t>(MessageResult::kError), 1u)
        << "kError value mismatches AUTOSAR STD_MESSAGERESULT_ERROR (1)";
}
} // namespace testing
} // namespace e2e
} // namespace com
