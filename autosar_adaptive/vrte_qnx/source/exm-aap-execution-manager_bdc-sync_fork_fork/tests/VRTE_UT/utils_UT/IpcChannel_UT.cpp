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
/// @file      IpcChannel_UT.cpp
/// @brief     Unit tests for the IpcChannel class
/// @author    Cristopher Schwager
//====================================================================================

#include "gtest/gtest.h"

#include "utils/IpcChannel.hpp"

#include "TestMacros.hpp"
#include "function_replacement/Fcntl.hpp"
#include "function_replacement/Stdio.hpp"
#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

namespace exm
{
namespace testing
{

/// @brief Fixture for IpcChannel and IpcClient unit testing
///
/// @page IpcChannel_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IpcChannel_UT
///      :id: TS_UT_IpcChannel
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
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
///         This test is focusing on IpcChannel and IpcClient class.
///
///      **Test Design**
///
///         Google test for IpcChannel and IpcClient class.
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
///      .. doxygenpage:: IpcChannel_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    IpcChannel_UT
class IpcChannel_UT : public ::testing::Test
{
public:
    /*! \brief UTILS Ipc Test Constructor
     *
     */
    IpcChannel_UT() : ipcChannel_1(nullptr), ipcChannel_2(nullptr) {}

    /*! \brief UTILS Ipc Test Destructor
     *
     */
    virtual ~IpcChannel_UT()
    {
        delete ipcChannel_1;
        delete ipcChannel_2;
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        int32_t rv;

        // All descriptors are nonblocking.
        rv = pipe(fds_1);
        ASSERT_EQ(rv, 0);
        rv = pipe(fds_2);
        ASSERT_EQ(rv, 0);

        ipcChannel_1 = new utils::IpcChannel();
        ipcChannel_1->Init(fds_1[0], fds_2[1], true);
        ipcChannel_2 = new utils::IpcChannel();
        ipcChannel_2->Init(fds_2[0], fds_1[1], true);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        int32_t rv = -1;
        rv = close(fds_1[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_1[1]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[1]);
        EXPECT_EQ(rv, 0);
    }

    /// \brief Component Under Test 1
    utils::IpcChannel* ipcChannel_1;
    /// \brief Component Under Test 2
    utils::IpcChannel* ipcChannel_2;

    /// \brief File descriptor to set up pipe for communication.
    int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    int fds_2[2];
};

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assigning same object for increasing coverage**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, AssigningSameIpcChannelObject)
{
    utils::IpcChannel ipcChannel;
    ipcChannel = ipcChannel;
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic sending and receiving of data through channels - single threaded. Also boundary test for message size.**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, SendingAndReceiving)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    int lib_rv = -1;
    uint8_t bufferSend[PIPE_BUF];
    uint8_t bufferRead[PIPE_BUF];
    uint32_t bytesRead = 0;

    memset(bufferSend, 0, sizeof(bufferSend));
    memset(bufferRead, 0, sizeof(bufferRead));

    // Step 1 - There shall be no data available on both ends of the channel

    rv = ipcChannel_1->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    rv = ipcChannel_2->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    // Step 2 - Communication from 1 --> 2

    for (uint32_t i = 0u; i < PIPE_BUF; i++)
    {
        bufferSend[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }

    rv = ipcChannel_1->Write(bufferSend, sizeof(bufferSend));
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = ipcChannel_2->Read(bufferRead, &bytesRead, sizeof(bufferRead));
    // Should receive as many bytes as were sent.
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(bytesRead, sizeof(bufferSend));
    // Compare received data with sent.
    lib_rv = memcmp(bufferSend, bufferRead, sizeof(bufferSend));
    ASSERT_EQ(lib_rv, 0);

    // Check if buffer is empty
    rv = ipcChannel_2->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    // Step 3 - Communication from 2 --> 1
    rv = ipcChannel_2->Write(bufferSend, sizeof(bufferSend));
    ASSERT_EQ(rv, StdReturnType::OK);

    // Clear read buffer again.
    memset(bufferRead, 0, sizeof(bufferRead));

    rv = ipcChannel_1->Read(bufferRead, &bytesRead, sizeof(bufferRead));
    // Should receive as many bytes as were sent.
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(bytesRead, sizeof(bufferSend));
    // Compare received data with sent.
    lib_rv = memcmp(bufferSend, bufferRead, sizeof(bufferSend));
    ASSERT_EQ(lib_rv, 0);

    // Check if buffer is empty
    rv = ipcChannel_1->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sending of packets of variable size including boundary checks for sizes, too large and negative values. Single-threaded**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, VariableSizeSending)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint8_t bufferSend[PIPE_BUF];
    uint8_t bufferRead[PIPE_BUF];
    uint32_t bytesRead = 0;
    int lib_rv = -1;

    memset(bufferSend, 0, sizeof(bufferSend));
    memset(bufferRead, 0, sizeof(bufferRead));

    // Step 1 - There shall be no data available on both ends of the channel

    rv = ipcChannel_1->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    rv = ipcChannel_2->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    // Step 2 - Send various-sized bytes from 1 --> 2 and check if reception works.

    for (uint32_t i = 0u; i < sizeof(bufferSend); i++)
    {
        bufferSend[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }

    for (uint32_t i = 0u; i < sizeof(bufferSend); i += 100)
    {
        rv = ipcChannel_1->Write(bufferSend, i);
        ASSERT_EQ(rv, StdReturnType::OK);

        memset(bufferRead, 0, sizeof(bufferRead));
        rv = ipcChannel_2->Read(bufferRead, &bytesRead, sizeof(bufferRead));
        // Should receive as many bytes as were sent.
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(bytesRead, i);
        // Compare received data with sent.
        lib_rv = memcmp(bufferSend, bufferRead, i);
        ASSERT_EQ(lib_rv, 0);

        // Check if buffer is empty
        rv = ipcChannel_2->WaitForNewData(0);
        ASSERT_EQ(rv, StdReturnType::TIMEOUT);
    }

    // Step 3: Try sending large value and -1 (input is unsigned, so this will be MAX_UINT)
    uint8_t largeBuffer[PIPE_BUF + 1];
    for (uint32_t i = 0u; i < sizeof(largeBuffer); i++)
    {
        largeBuffer[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }
    rv = ipcChannel_1->Write(largeBuffer, sizeof(largeBuffer));
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);

    rv = ipcChannel_1->Write(largeBuffer, -1);
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);

    // Step 4: nullptr as buffer for read / write
    // Write NULL
    rv = ipcChannel_1->Write(nullptr, sizeof(largeBuffer));
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);
    // Read NULL: Put valid data in first.
    rv = ipcChannel_1->Write(largeBuffer, sizeof(largeBuffer) - 1);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = ipcChannel_2->Read(nullptr, &bytesRead, sizeof(bufferRead));
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);

    rv = ipcChannel_2->Read(bufferRead, nullptr, sizeof(bufferRead));
    EXPECT_EQ(rv, StdReturnType::GENERAL_ERROR);

    // Read data anyway, to avoid polluting test fixture.
    rv = ipcChannel_2->Read(bufferRead, &bytesRead, sizeof(bufferRead));
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(bytesRead, sizeof(largeBuffer) - 1);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing full duplex capabilities. Sending on both channels first, then reading data**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, FullDuplex)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint8_t bufferSend1[PIPE_BUF];
    uint8_t bufferRead1[PIPE_BUF];
    uint8_t bufferSend2[PIPE_BUF];
    uint8_t bufferRead2[PIPE_BUF];
    uint32_t bytesRead = 0;
    int lib_rv = -1;

    memset(bufferSend1, 0, sizeof(bufferSend1));
    memset(bufferRead1, 0, sizeof(bufferRead1));
    memset(bufferSend2, 0, sizeof(bufferSend2));
    memset(bufferRead2, 0, sizeof(bufferRead2));
    // Step 1 - There shall be no data available on both ends of the channel

    rv = ipcChannel_1->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    rv = ipcChannel_2->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    // Step 2 - Send random data in both directions
    for (uint32_t i = 0u; i < sizeof(bufferSend1); i++)
    {
        bufferSend1[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
        bufferSend2[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }

    rv = ipcChannel_1->Write(bufferSend1, sizeof(bufferSend1));
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = ipcChannel_2->Write(bufferSend2, sizeof(bufferSend2));
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 3 - Read data, check with original data.
    rv = ipcChannel_1->Read(bufferRead1, &bytesRead, sizeof(bufferRead1));
    // Should receive as many bytes as were sent.
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(bytesRead, sizeof(bufferSend2));
    // Compare received data with sent.
    lib_rv = memcmp(bufferSend2, bufferRead1, sizeof(bufferSend2));
    ASSERT_EQ(lib_rv, 0);

    rv = ipcChannel_2->Read(bufferRead2, &bytesRead, sizeof(bufferRead2));
    // Should receive as many bytes as were sent.
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(bytesRead, sizeof(bufferSend1));
    // Compare received data with sent.
    lib_rv = memcmp(bufferSend1, bufferRead2, sizeof(bufferSend1));
    ASSERT_EQ(lib_rv, 0);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing multiple writes to and reads from a Channel**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, MultiWriteRead)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint8_t bufferSend[PIPE_BUF];
    uint8_t bufferRead[PIPE_BUF];
    uint32_t bytesRead = 0;
    int lib_rv = -1;

    memset(bufferSend, 0, sizeof(bufferSend));
    memset(bufferRead, 0, sizeof(bufferRead));

    // Step 1 - There shall be no data available on both ends of the channel

    rv = ipcChannel_1->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    rv = ipcChannel_2->WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);

    // Step 2 - Send random data in both directions
    for (uint32_t i = 0u; i < sizeof(bufferSend); i++)
    {
        bufferSend[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }

    // Step 3 - Write bytes to pipe in n steps.
    static const uint32_t STEP = 100;
    for (uint32_t count = 0u; count < (sizeof(bufferSend) - STEP); count += STEP)
    {
        rv = ipcChannel_1->Write(bufferSend + count, STEP);
        ASSERT_EQ(rv, StdReturnType::OK);
    }

    // Step 4 - Read data, check if all was received.
    for (uint32_t count = 0u; count < (sizeof(bufferSend) - STEP); count += STEP)
    {
        // Override start of bufferRead, data not needed anymore after check.
        rv = ipcChannel_2->Read(bufferRead, &bytesRead, STEP);
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(bytesRead, STEP);
        // Compare received data with sent.
        lib_rv = memcmp(bufferSend + count, bufferRead, STEP);
        ASSERT_EQ(lib_rv, 0);
    }

    // We do not test writing until the pipe is full, as this depends on the true size of the pipe,
    // which is not defined by POSIX.
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Small test to do a real IPC with the Channels**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, InterProcess)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint8_t writeBuffer[PIPE_BUF];
    uint32_t bytesRead = 0;
    int lib_rv = -1;

    for (uint32_t i = 0u; i < sizeof(writeBuffer); i++)
    {
        writeBuffer[i] = static_cast<uint8_t>(rand() % UINT8_MAX);
    }
    pid_t cpid = fork();
    ASSERT_NE(cpid, -1);

    if (cpid == 0)
    {
        // Child first waits for data, then reads, then writes.
        uint8_t buffer[PIPE_BUF];
        rv = ipcChannel_2->WaitForNewData(2000);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = ipcChannel_2->Read(buffer, &bytesRead, sizeof(buffer));
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(bytesRead, sizeof(writeBuffer));
        lib_rv = memcmp(writeBuffer, buffer, sizeof(writeBuffer));
        ASSERT_EQ(lib_rv, 0);
        rv = ipcChannel_2->Write(writeBuffer, sizeof(writeBuffer));
        ASSERT_EQ(rv, StdReturnType::OK);

        _exit(EXIT_SUCCESS);
    }
    else
    {
        // Parent first writes data, then waits for data, then reads.
        rv = ipcChannel_1->Write(writeBuffer, sizeof(writeBuffer));
        ASSERT_EQ(rv, StdReturnType::OK);
        uint8_t buffer[PIPE_BUF];
        rv = ipcChannel_1->WaitForNewData(2000);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = ipcChannel_1->Read(buffer, &bytesRead, sizeof(buffer));
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(bytesRead, sizeof(writeBuffer));
        lib_rv = memcmp(writeBuffer, buffer, sizeof(writeBuffer));
        ASSERT_EQ(lib_rv, 0);
        // Wait for child
        wait(NULL);
    }
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test fixture that provokes POSIX errors**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, PosixErrors)
{
    int32_t posixRv;
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // For Init, valid descriptors are necessary.
    int32_t invalidFds[2] = {0};
    posixRv = pipe(invalidFds);
    ASSERT_EQ(posixRv, 0);

    utils::IpcChannel testChannel;

    rv = testChannel.Init(invalidFds[0], invalidFds[1], false);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Close FDs to make them invalid.
    posixRv = close(invalidFds[0]);
    ASSERT_EQ(posixRv, 0);
    posixRv = close(invalidFds[1]);
    ASSERT_EQ(posixRv, 0);

    // Go on anyway.
    uint8_t writeBuffer[PIPE_BUF];
    uint8_t readBuffer[PIPE_BUF];
    uint32_t bytesRead = 0;

    rv = testChannel.Write(writeBuffer, sizeof(writeBuffer));
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
    rv = testChannel.WaitForNewData(1000);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
    rv = testChannel.Read(readBuffer, &bytesRead, sizeof(readBuffer));
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test fixture to test failed and missing IpcChannel initialization**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, MissedInit)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    int32_t invalidFds[2];
    // Some random number, but not 0 or 1 as they are stdout etc.
    invalidFds[0] = 1024;
    invalidFds[1] = 1025;

    int32_t validFds[2] = {0};
    int32_t posixRv = pipe(validFds);
    ASSERT_EQ(posixRv, 0);

    utils::IpcChannel testChannel;

    uint8_t writeBuffer[PIPE_BUF];
    uint8_t readBuffer[PIPE_BUF];
    uint32_t bytesRead = 0;

    // Not initialized write
    rv = testChannel.Write(writeBuffer, sizeof(writeBuffer));
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    // Not initialized read
    rv = testChannel.Read(readBuffer, &bytesRead, sizeof(writeBuffer));
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    // Init with broken read descriptor
    rv = testChannel.Init(invalidFds[0], validFds[1], false);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    // Init with broken write descriptor
    rv = testChannel.Init(validFds[0], invalidFds[1], false);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);

    posixRv = close(validFds[0]);
    ASSERT_EQ(posixRv, 0);
    posixRv = close(validFds[1]);
    ASSERT_EQ(posixRv, 0);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails non-blocking initialization when fcntl fails**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, FailsNonBlockingInitializationWhenFcntlFails)
{
    int32_t posixRv;

    int32_t fds[2] = {0};
    posixRv = pipe(fds);
    ASSERT_EQ(posixRv, 0);

    utils::IpcChannel testChannel;

    FailFcntlIn(2);
    EXPECT_ERR(testChannel.Init(fds[0], fds[1], true));

    posixRv = close(fds[0]);
    EXPECT_EQ(posixRv, 0);
    posixRv = close(fds[1]);
    EXPECT_EQ(posixRv, 0);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Write Retries On Interrupt**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, WriteRetriesOnInterrupt)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    FailWriteIn(1, -1);
    errno = EINTR;
    EXPECT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Write Max Over Size**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, WriteMaxOverSize)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    FailWriteIn(1, 4294967296);
    errno = EINTR;
    EXPECT_ERR(ipcChannel_1->Write(buf, sizeof(buf)));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Write When Posix Write Is Broken**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, FailsWriteWhenPosixWriteIsBroken)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    FailWriteIn(1, -2);
    EXPECT_ERR(ipcChannel_1->Write(buf, sizeof(buf)));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construct Ipc Client With Fd**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, ConstructIpcClientWithFD)
{
    utils::IpcClient client(fds_2[1]);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read Retries On Interrupt**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, ReadRetriesOnInterrupt)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    uint32_t bytesRead = 0u;
    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailReadIn(1, -1, EINTR);
    EXPECT_OK(ipcChannel_2->Read(buf, &bytesRead, sizeof(buf)));
    EXPECT_EQ(bytesRead, sizeof(buf));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read Max Over Size**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, ReadMaxOverSize)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    uint32_t bytesRead = 0u;
    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailReadIn(1, 4294967296, EINTR);
    EXPECT_ERR(ipcChannel_2->Read(buf, &bytesRead, sizeof(buf)));
    EXPECT_NE(bytesRead, sizeof(buf));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Read Reaches Eof**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, ReadReachesEOF)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    uint32_t bytesRead = 0u;
    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailReadIn(1, 0);
    EXPECT_OK(ipcChannel_2->Read(buf, &bytesRead, sizeof(buf)));
    EXPECT_EQ(bytesRead, 0u);
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Waiting For New Data On Empty Channel**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, FailsWaitingForNewDataOnEmptyChannel)
{
    utils::IpcChannel channel;
    EXPECT_ERR(channel.WaitForNewData(100u));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify that the IpcChannel copy constructor is successful**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, CopyConstructorChannel)
{
    utils::IpcChannel channel;
    utils::IpcChannel channel2;

    channel2 = channel;
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to verify that the IpcClient copy constructor is successful**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, CopyConstructorClient)
{
    utils::IpcClient channel;
    utils::IpcClient channel2;

    channel2 = channel;
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Wait For New Data Retries On Interrupt**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, WaitForNewDataRetriesOnInterrupt)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailPollIn(1, -1);
    errno = EINTR;
    EXPECT_OK(ipcChannel_2->WaitForNewData(100u));

    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailPollIn(1, -1);
    errno = EAGAIN;
    EXPECT_OK(ipcChannel_2->WaitForNewData(100u));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Wait For New Data Fails When Poll Errors**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, WaitForNewDataFailsWhenPollErrors)
{
    uint8_t buf[4] = {1, 2, 3, 4};
    ASSERT_OK(ipcChannel_1->Write(buf, sizeof(buf)));
    FailPollIn(1, -1);
    errno = EFAULT;
    EXPECT_ERR(ipcChannel_2->WaitForNewData(100u));
}

/// @page IpcChannel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construct Ipc Server With Fd**
///
/// @endverbatim
/// @}
TEST_F(IpcChannel_UT, ConstructIpcServerWithFD)
{
    utils::IpcServer server(fds_2[0]);
}

} // namespace testing
} // namespace exm
