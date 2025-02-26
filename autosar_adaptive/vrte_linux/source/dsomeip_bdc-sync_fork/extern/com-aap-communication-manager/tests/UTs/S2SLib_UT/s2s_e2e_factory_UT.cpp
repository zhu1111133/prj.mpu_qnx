#include "s2s_e2e_factory.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace s2s
{
namespace testing
{
///
/// @defgroup UT_S2SE2EFactory_tests S2S E2E unit tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SE2EFactory_UT
///     :id: TS_UT_S2SE2EFactory
///     :status: accepted
///     :tests: 
///
///         **Test Design**
///      
///            Testing that the getProtector and getChecker are working correctly.
///
///         .. doxygengroup:: S2SE2EFactory_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class S2SE2EFactory_UT : public ::testing::Test
{
public:
    S2SE2EFactory_UT()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        resetMaps();
    }
    virtual void TearDown() override
    {
    }

    void resetMaps()
    {
        descProfile04.profileName = "PROFILE_04";
        descProfile04.maxDeltaCounter = 2;
        descProfile04.windowSizeValid = 5;
        descProfile04.windowSizeInvalid = 5;
        descProfile04.windowSizeInit = 5;
        descProfile04.clearFromValidToInvalid = true;
        descProfile04.maxErrorStateInit = 3;
        descProfile04.maxErrorStateInvalid = 3;
        descProfile04.maxErrorStateValid = 3;
        descProfile04.minOkStateInit = 2;
        descProfile04.minOkStateInvalid = 2;
        descProfile04.minOkStateValid = 2;

        propProfile04.dataIds.push_back(1234);
        propProfile04.minDataLength = 96;
        propProfile04.maxDataLength = 32768;

        descProfile05.profileName = "PROFILE_05";
        descProfile05.maxDeltaCounter = 1;
        descProfile05.windowSizeValid = 5;
        descProfile05.windowSizeInvalid = 5;
        descProfile05.windowSizeInit = 5;
        descProfile05.clearFromValidToInvalid = true;
        descProfile05.maxErrorStateInit = 3;
        descProfile05.maxErrorStateInvalid = 3;
        descProfile05.maxErrorStateValid = 3;
        descProfile05.minOkStateInit = 2;
        descProfile05.minOkStateInvalid = 2;
        descProfile05.minOkStateValid = 2;

        propProfile05.dataIds.push_back(1234);
        propProfile05.dataLength = 24;

        descProfile06.profileName = "PROFILE_06";
        descProfile06.maxDeltaCounter = 1;
        descProfile06.windowSizeValid = 5;
        descProfile06.windowSizeInvalid = 5;
        descProfile06.windowSizeInit = 5;
        descProfile06.clearFromValidToInvalid = true;
        descProfile06.maxErrorStateInit = 3;
        descProfile06.maxErrorStateInvalid = 3;
        descProfile06.maxErrorStateValid = 3;
        descProfile06.minOkStateInit = 2;
        descProfile06.minOkStateInvalid = 2;
        descProfile06.minOkStateValid = 2;

        propProfile06.dataIds.push_back(1234);
        propProfile06.minDataLength = 40;
        propProfile06.maxDataLength = 32768;

        descProfile07.profileName = "PROFILE_07";
        descProfile07.maxDeltaCounter = 2;
        descProfile07.windowSizeValid = 5;
        descProfile07.windowSizeInvalid = 5;
        descProfile07.windowSizeInit = 5;
        descProfile07.clearFromValidToInvalid = true;
        descProfile07.maxErrorStateInit = 3;
        descProfile07.maxErrorStateInvalid = 3;
        descProfile07.maxErrorStateValid = 3;
        descProfile07.minOkStateInit = 2;
        descProfile07.minOkStateInvalid = 2;
        descProfile07.minOkStateValid = 2;

        propProfile07.dataIds.push_back(1234);
        propProfile07.minDataLength = 0xA0;
        propProfile07.maxDataLength = 0xF8;

        descProfile11.profileName = "PROFILE_11";
        descProfile11.dataIdMode = ::com::e2e::DataIdMode::ALL_16_BIT;
        descProfile11.maxDeltaCounter = 1;
        descProfile11.windowSizeValid = 5;
        descProfile11.windowSizeInvalid = 5;
        descProfile11.windowSizeInit = 5;
        descProfile11.clearFromValidToInvalid = true;
        descProfile11.maxErrorStateInit = 3;
        descProfile11.maxErrorStateInvalid = 3;
        descProfile11.maxErrorStateValid = 3;
        descProfile11.minOkStateInit = 2;
        descProfile11.minOkStateInvalid = 2;
        descProfile11.minOkStateValid = 2;

        propProfile11.dataIds.push_back(1234);
        propProfile11.dataLength = 0x40;

        descProfileInvalid.profileName = "Invalid";
    }

public:
    EndToEndTransformationDescription descProfile04;
    EndToEndTransformationISignalProps propProfile04;

    EndToEndTransformationDescription descProfile05;
    EndToEndTransformationISignalProps propProfile05;

    EndToEndTransformationDescription descProfile06;
    EndToEndTransformationISignalProps propProfile06;

    EndToEndTransformationDescription descProfile07;
    EndToEndTransformationISignalProps propProfile07;

    EndToEndTransformationDescription descProfile11;
    EndToEndTransformationISignalProps propProfile11;

    EndToEndTransformationDescription descProfileInvalid;
    EndToEndTransformationISignalProps propProfileInvalid;
};

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Get Protector.
///
/// **Test Steps**
///
///  1. Call getProtector with configuration of E2E Profile04
///  2. Call getProtector with configuration of E2E Profile05
///  3. Call getProtector with configuration of E2E Profile06
///  4. Call getProtector with configuration of E2E Profile07
///  5. Call getProtector with configuration of E2E Profile011
///  6. Call getProtector with configuration of E2E invalid Profile
///
/// **Expected Result:**
///
///  1. Return the Protector
///  2. Return the Protector
///  3. Return the Protector
///  4. Return the Protector
///  5. Return the Protector
///  6. Return nullptr
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, GetProtector)
{
    // get Protector of E2E Profile04
    S2SE2EConfig cfgProfile04 = {"GRP1", 0, 1, descProfile04, propProfile04};
    com::e2e::IE2EProtector* protectorProfile04 = getProtector(cfgProfile04);
    EXPECT_NE(protectorProfile04, nullptr);

    // get Protector of E2E Profile05
    S2SE2EConfig cfgProfile05 = {"GRP2", 0, 1, descProfile05, propProfile05};
    com::e2e::IE2EProtector* protectorProfile05 = getProtector(cfgProfile05); 
    EXPECT_NE(protectorProfile05, nullptr);

    // get Protector of E2E Profile06
    S2SE2EConfig cfgProfile06 = {"GRP3", 0, 1, descProfile06, propProfile06};
    com::e2e::IE2EProtector* protectorProfile06 = getProtector(cfgProfile06); 
    EXPECT_NE(protectorProfile06, nullptr);

    // get Protector of E2E Profile07
    S2SE2EConfig cfgProfile07 = {"GRP4", 0, 1, descProfile07, propProfile07};
    com::e2e::IE2EProtector* protectorProfile07 = getProtector(cfgProfile07); 
    EXPECT_NE(protectorProfile07, nullptr);

    // get Protector of E2E Profile11
    S2SE2EConfig cfgProfile11 = {"GRP5", 0, 1, descProfile11, propProfile11};
    com::e2e::IE2EProtector* protectorProfile11 = getProtector(cfgProfile11); 
    EXPECT_NE(protectorProfile11, nullptr);

    // get Protector of E2E ProfileInvalid
    S2SE2EConfig cfgProfileInvalid = {"GRP6", 0, 1, descProfileInvalid, propProfileInvalid};
    com::e2e::IE2EProtector* protectorProfileInvalid = getProtector(cfgProfileInvalid); 
    EXPECT_EQ(protectorProfileInvalid, nullptr);
}

/// @addtogroup S2SE2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Get Checker
///
/// **Test Steps**
///
///  1. Call getChecker with configuration of E2E Profile04
///  2. Call getChecker with configuration of E2E Profile05
///  3. Call getChecker with configuration of E2E Profile06
///  4. Call getChecker with configuration of E2E Profile07
///  5. Call getChecker with configuration of E2E Profile011
///  6. Call getChecker with configuration of E2E invalid Profile
///
/// **Expected Result:**
///
///  1. Return the Checker
///  2. Return the Checker
///  3. Return the Checker
///  4. Return the Checker
///  5. Return the Checker
///  6. Return nullptr
///
/// @endverbatim
TEST_F(S2SE2EFactory_UT, GetChecker)
{
    // get Checker of E2E Profile04
    S2SE2EConfig cfgProfile04 = {"GRP1", 0, 1, descProfile04, propProfile04};
    com::e2e::IE2EChecker* checkerProfile04 = getChecker(cfgProfile04);
    EXPECT_NE(checkerProfile04, nullptr);

    // get Checker of E2E Profile05
    S2SE2EConfig cfgProfile05 = {"GRP2", 0, 1, descProfile05, propProfile05};
    com::e2e::IE2EChecker* checkerProfile05 = getChecker(cfgProfile05);
    EXPECT_NE(checkerProfile05, nullptr);

    // get Checker of E2E Profile06
    S2SE2EConfig cfgProfile06 = {"GRP3", 0, 1, descProfile06, propProfile06};
    com::e2e::IE2EChecker* checkerProfile06 = getChecker(cfgProfile06);
    EXPECT_NE(checkerProfile06, nullptr);

    // get Checker of E2E Profile07
    S2SE2EConfig cfgProfile07 = {"GRP4", 0, 1, descProfile07, propProfile07};
    com::e2e::IE2EChecker* checkerProfile07 = getChecker(cfgProfile07);
    EXPECT_NE(checkerProfile07, nullptr);

    // get Checker of E2E Profile11
    S2SE2EConfig cfgProfile11 = {"GRP5", 0, 1, descProfile11, propProfile11};
    com::e2e::IE2EChecker* checkerProfile11 = getChecker(cfgProfile11);
    EXPECT_NE(checkerProfile11, nullptr);

    // get Checker of E2E ProfileInvalid
    S2SE2EConfig cfgProfileInvalid = {"GRP6", 0, 1, descProfileInvalid, propProfileInvalid};
    com::e2e::IE2EChecker* checkerProfileInvalid = getChecker(cfgProfileInvalid);
    EXPECT_EQ(checkerProfileInvalid, nullptr);
}

} // namespace testing
} // namespace s2s
} // namespace com
