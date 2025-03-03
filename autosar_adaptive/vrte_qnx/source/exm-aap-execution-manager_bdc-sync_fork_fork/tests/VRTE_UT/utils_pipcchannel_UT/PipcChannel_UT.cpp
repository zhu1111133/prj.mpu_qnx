//====================================================================================
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      PipcChannel_UT.cpp
/// @brief     PIPC Channel Testing
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#include "TestMacros.hpp"
#include "utils/IChannelP.hpp"
#include <chrono>

#include "MockClockNow.hpp"
#define protected public
#define private public
#include "src/PipcChannel.cpp"
#undef private
#undef protected
#include "UnmockClockNow.hpp"

#include "gtest/gtest.h"


namespace exm
{

namespace utils
{

class PipcChannel_Test : public PipcChannel
{
public:
    PipcChannel_Test() : PipcChannel::PipcChannel()
    {
        // left empty
    }
};
} // namespace utils

namespace testing
{

    ACTION_P(SetArg0ToVoidPointer, value)
    {
        memcpy(arg0, value, sizeof(*value));
    }


#define protected public
#define private public
/// @brief   Fixture for Pipc Channel unit test

/// @page PipcChannel_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PipcChannel_UT
///      :id: TS_UT_PipcChannel
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of PipcChannel_UT class.
///
///      **Test Design**
///
///         Google test for PipcChannel_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: PipcChannel_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    PipcChannel_UT
class PipcChannel_UT : public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    void SetUp() override
    {
        mock_clock_now = new MockClockNow();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    void TearDown() override
    {
        delete mock_clock_now;
        mock_clock_now = nullptr;
    }

    utils::PipcChannel_Test pipcChannel;
    PipcMessage pipcMessage;
};

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallInitSuccessful)
{
    EXPECT_CALL(pipcChannel.socket, create(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(pipcChannel.socket, connect(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    auto retObject = pipcChannel.Init("server", "client");
    EXPECT_EQ(retObject, StdReturnType::OK);

    EXPECT_CALL(pipcChannel.socket, create(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    retObject = pipcChannel.Init("server", nullptr);
    EXPECT_EQ(retObject, StdReturnType::OK);

    EXPECT_CALL(pipcChannel.socket, connect(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    retObject = pipcChannel.Init(nullptr, "client");
    EXPECT_EQ(retObject, StdReturnType::OK);
}


/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallInitFailed)
{
    auto retObject = pipcChannel.Init(nullptr, nullptr);
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);

    EXPECT_CALL(pipcChannel.socket, create(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kPermissionDenied));

    retObject = pipcChannel.Init("server", nullptr);
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);

    EXPECT_CALL(pipcChannel.socket, connect(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kGeneralError));

    retObject = pipcChannel.Init(nullptr, "client");
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SendMessage Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallSendMessageSuccessful)
{
    EXPECT_CALL(pipcChannel.socket, trySend_(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    auto retObject = pipcChannel.SendMessage(pipcMessage);
    EXPECT_EQ(retObject, StdReturnType::OK);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SendMessage failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallSendMessageFailed)
{
    EXPECT_CALL(pipcChannel.socket, trySend_(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOutOfMemory));

    auto retObject = pipcChannel.SendMessage(pipcMessage);
    EXPECT_EQ(retObject, StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueuedMessagesOverflow**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallQueuedOverflow)
{
    bool expectedOverflowFlag = true;
    EXPECT_CALL(pipcChannel.socket, getOverflowFlag())
        .WillOnce(::testing::Return(expectedOverflowFlag));
    bool ret = pipcChannel.QueuedMessagesOverflow();

    ASSERT_EQ(ret, expectedOverflowFlag);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ReadNextMessage successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallReadNextMessageSuccessful)
{
    EXPECT_CALL(pipcChannel.socket, tryReceive_(::testing::_))
        .WillOnce(::testing::DoAll(
            SetArg0ToVoidPointer(&pipcMessage),
            ::testing::Return(pipc_sa::ReturnCode::kOk)));

    PipcMessage nextMessage;
    auto retObject = pipcChannel.ReadNextMessage(nextMessage);
    ASSERT_EQ(retObject, StdReturnType::OK);
    EXPECT_EQ(pipcMessage.anotherData2, nextMessage.anotherData2);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ReadNextMessage failed**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallReadNextMessageFailed)
{
    EXPECT_CALL(pipcChannel.socket, tryReceive_(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueEmpty));

    auto retObject = pipcChannel.ReadNextMessage(pipcMessage);
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData Successful**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, WaitForNewDataSuccessful)
{
    auto timeNow = std::chrono::steady_clock::now();
    EXPECT_CALL(*mock_clock_now, GetNow())
        .WillOnce(::testing::Return(timeNow))
        .WillOnce(::testing::Return(timeNow + std::chrono::milliseconds(1)));
    EXPECT_CALL(pipcChannel.socket, tryPeek_(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    auto retObject = pipcChannel.WaitForNewData(10);
    EXPECT_EQ(retObject, StdReturnType::OK);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData successful even after error on one Peek**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, WaitForNewDataErrorOnePeek)
{
    auto timeNow = std::chrono::steady_clock::now();
    EXPECT_CALL(*mock_clock_now, GetNow())
        .WillOnce(::testing::Return(timeNow))
        .WillOnce(::testing::Return(timeNow + std::chrono::milliseconds(1)))
        .WillOnce(::testing::Return(timeNow + std::chrono::milliseconds(2)));
    EXPECT_CALL(pipcChannel.socket, tryPeek_(::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kGeneralError))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    auto retObject = pipcChannel.WaitForNewData(10);
    EXPECT_EQ(retObject, StdReturnType::OK);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData returning GeneralError**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, WaitForNewDataFailedGeneralError)
{
    auto timeNow = std::chrono::steady_clock::now();
    EXPECT_CALL(*mock_clock_now, GetNow())
        .WillOnce(::testing::Return(timeNow))
        .WillOnce(::testing::Return(timeNow - std::chrono::milliseconds(1)));
    auto retObject = pipcChannel.WaitForNewData(0);
    EXPECT_EQ(retObject, StdReturnType::GENERAL_ERROR);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForNewData Failed with Timeout error**
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, WaitForNewDataFailedTimeout)
{
    auto timeNow = std::chrono::steady_clock::now();
    EXPECT_CALL(*mock_clock_now, GetNow())
        .WillOnce(::testing::Return(timeNow))
        .WillOnce(::testing::Return(timeNow + std::chrono::milliseconds(15)));
    auto retObject = pipcChannel.WaitForNewData(10);
    EXPECT_EQ(retObject, StdReturnType::TIMEOUT);
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: fail in init*
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, FailInit)
{
    EXPECT_ERR(pipcChannel.Init(nullptr, nullptr));
}

/// @page PipcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: close the socket(no error is expected)*
///
/// @endverbatim
/// @}
TEST_F(PipcChannel_UT, CallClose)
{
    EXPECT_CALL(pipcChannel.socket, close());
    pipcChannel.close();
}


} // namespace testing
} // namespace exm
