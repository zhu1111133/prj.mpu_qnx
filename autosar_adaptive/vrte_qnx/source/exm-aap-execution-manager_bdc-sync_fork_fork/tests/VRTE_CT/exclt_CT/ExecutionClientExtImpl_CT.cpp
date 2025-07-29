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
/// @file      ExecutionClientExtImpl_CT.cpp
/// @brief     Component test for the ExecutionClientExtImpl.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

#include <cstdlib>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "exclt/ExecutionClientExtImpl.hpp"

#ifdef __QNX__
#include <unistd.h>
#include <limits.h>
#endif // QNX

using testing::_;
using ::testing::Return;

#ifdef __linux__
static size_t size = 1 << 22; /* 4 MB */
#else
#ifdef __QNX__
static size_t size = sysconf(_SC_ARG_MAX);
#endif // QNX
#endif // linux

namespace exm
{
namespace testing
{

class EXCLT_EXT_CT : public ::testing::Test
{
public:
    EXCLT_EXT_CT() {}

    void SetUp() override {}

    void TearDown() override {}
};

TEST_F(EXCLT_EXT_CT, GetExecutableVersion)
{
    char expectedValue[] = {"Mocked Executable Version Env"};
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, expectedValue, 1);
    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetExecutableVersion();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, "", 1);
}

TEST_F(EXCLT_EXT_CT, GetExecutableVersionEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, "", 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetExecutableVersion();

    ASSERT_STRCASEEQ(actualValue, expectedValue);
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, "", 1);
}

TEST_F(EXCLT_EXT_CT, GetExecutableVersionTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetExecutableVersion();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
    setenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR, "", 1);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceDefaultLogLevel)
{
    char expectedValue[] = {"Mocked Log Trace Default Level"};
    setenv(::exm::utils::LOGTRACE_DEFAULTLOGLEVEL_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceDefaultLogLevel();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceDefaultLogLevelEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_DEFAULTLOGLEVEL_ENV_VAR, "", 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceDefaultLogLevel();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceDefaultLogLevelTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_DEFAULTLOGLEVEL_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceDefaultLogLevel();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFilePath)
{
    char expectedValue[] = {"Mocked Log Trace File Path"};
    setenv(::exm::utils::LOGTRACE_FILEPATH_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFilePath();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFilePathEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_FILEPATH_ENV_VAR, "", 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFilePath();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFilePathTooLong)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_FILEPATH_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFilePath();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFileSize)
{
    char expectedValue[] = {"Mocked Log Trace File Size"};
    setenv(::exm::utils::LOGTRACE_FILESIZE_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFileSize();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFileSizeEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_FILESIZE_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFileSize();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceFileSizeTooLong)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_FILESIZE_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceFileSize();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceLogMode)
{
    char expectedValue[] = {"Mocked Log Trace Log Mode"};
    setenv(::exm::utils::LOGTRACE_LOGMODE_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceLogMode();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceLogModeEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_LOGMODE_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceLogMode();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceLogModeTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_LOGMODE_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceLogMode();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceProcessDesc)
{
    char expectedValue[] = {"Mocked Log Trace Process Description"};
    setenv(::exm::utils::LOGTRACE_PROCESSDESC_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceProcessDesc();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceProcessDescEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_PROCESSDESC_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceProcessDesc();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetLogTraceProcessDescTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_PROCESSDESC_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetLogTraceProcessDesc();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetlogTraceProcessId)
{
    char expectedValue[] = {"Mocked Log Trace Process Id"};
    setenv(::exm::utils::LOGTRACE_PROCESSID_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceProcessId();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetlogTraceProcessIdEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_PROCESSID_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceProcessId();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetlogTraceProcessIdTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::LOGTRACE_PROCESSID_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetlogTraceProcessId();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetProcessIdentifier)
{
    char expectedValue[] = {"Mocked Log Trace Process Identifier"};
    setenv(::exm::utils::PROCESS_IDENTIFIER_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetProcessIdentifier();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetProcessIdentifierEmpty)
{
    char expectedValue[] = {""};
    setenv(::exm::utils::PROCESS_IDENTIFIER_ENV_VAR, expectedValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetProcessIdentifier();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

TEST_F(EXCLT_EXT_CT, GetProcessIdentifierTooLarge)
{
    char envValue[size];
    for (unsigned int i = 0; i < size; i++)
    {
        envValue[i] = 'A';
    }
    envValue[size - 1] = '\0';
    char expectedValue[] = {""};
    setenv(::exm::utils::PROCESS_IDENTIFIER_ENV_VAR, envValue, 1);

    bosch::vrte::exm::ExecutionClientExtImpl objUnderTest;
    const char* actualValue = objUnderTest.GetProcessIdentifier();
    ASSERT_STRCASEEQ(actualValue, expectedValue);
}

} // namespace testing
} // namespace exm