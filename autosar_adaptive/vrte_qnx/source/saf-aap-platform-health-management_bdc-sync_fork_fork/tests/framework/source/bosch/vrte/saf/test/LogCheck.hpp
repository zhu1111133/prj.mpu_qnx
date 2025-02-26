//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 - 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef LOGCHECK_HPP_INCLUDED
#define LOGCHECK_HPP_INCLUDED

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace test
{

/// @brief Logging to std::cout check
/// @details Provides basic gtest based functionality to analyze and expect std::cout logs
/// Steps for using the LogCheck class for log message evaluation
///    1. Create an object of the LogCheck class in the required UT
///    2. Call LogCheck capture()
///....3. Call the test function which uses PhmLogger LogDebug(), LogError(),...
///       The log message is now captured.
///    4. Call LogCheck expectLogs() with test parameters
///       such as __LINE__ and specific substrings such as "ERROR", "OK",...depending on log message.
///    5. During test execution, expectLogs() would cause failure if the specified log message was not found.
class LogCheck
{
public:
    // Constants for asserting the log level in captured messages
    static constexpr const char* const FATAL = "FATAL";
    static constexpr const char* const ERROR = "ERROR";
    static constexpr const char* const WARNING = "WARNING";
    static constexpr const char* const INFO = "INFO";
    static constexpr const char* const VERBOSE = "VERBOSE";
    static constexpr const char* const DEBUG = "DEBUG";

    /// @brief Destructor
    /// @details Checks for missing expectLog(s) call
    ~LogCheck()
    {
        if (isCapturing)
        {
            captureWithoutExpect();
        }
    }

    /// @brief Start capturing std::cout
    /// @details Capture call is required before expectLog(s)
    void capture()
    {
        if (isCapturing)
        {
            captureWithoutExpect();
        }
        else
        {
            testing::internal::CaptureStdout();
            isCapturing = true;
        }
    }

    /// @brief Expect captured Logs
    /// @param f_line           Line of the function call typically __LINE__
    /// @param f_expectedLogs   Vector of expected logs, each expected log can be checked for a vector of substrings
    ///                         e.g. {{"Substrings of", "log", "message 1"}, {"Substrings of", "message 2"}}
    /// @param f_permissive     If false, expectations are expected for every captured log message. If true, only
    /// the provided expectations are validated, but additional captured log messages without any matching expectations
    /// are tolerated
    void expectLogs(int f_line, std::vector<std::vector<std::string>> f_expectedLogs, bool f_permissive = false)
    {
        if (isCapturing)
        {
            std::vector<std::string> logs{getCaptured()};
            for (const auto& log : logs)
            {
                std::cout << log << std::endl;
            }

            if ((!f_permissive) && (logs.size() != f_expectedLogs.size()))
            {
                std::cerr << "Actual logs are:" << std::endl;
                for (const auto& log : logs)
                {
                    std::cerr << log << std::endl;
                }
                ASSERT_EQ(logs.size(), f_expectedLogs.size()) << "    ERROR: expectLogs() line: " << f_line;
            }

            if (!f_permissive)
            {
                // Check each log message against its expectation
                for (size_t index{0}; index < logs.size(); index++)
                {
                    std::vector<std::string> expectedSubStrings{f_expectedLogs.at(index)};
                    for (auto& subString : expectedSubStrings)
                    {
                        ASSERT_THAT(logs.at(index), testing::HasSubstr(subString))
                            << "    ERROR: expectLogs(...) line: " << f_line;
                    }
                }
            }
            else
            {
                // Only check that expected logs appear, however additional logs are also tolerated
                for (const auto& expectedSubStrings : f_expectedLogs)
                {
                    const bool foundAnyMatchingLog = hasSubstr(logs, expectedSubStrings);
                    if (!foundAnyMatchingLog)
                    {
                        std::cerr << "Actual logs are:" << std::endl;
                        for (const auto& log : logs)
                        {
                            std::cerr << log << std::endl;
                        }
                        std::stringstream ss;
                        for (const auto& expectedSubStr : expectedSubStrings)
                        {
                            ss << "\"" << expectedSubStr << "\"\n";
                        }
                        FAIL() << "\nDid not find any matching log for the sub strings:\n"
                               << ss.str() << "\n"
                               << "ERROR: expectLogs() line: " << f_line;
                    }
                }
            }
        }
        else
        {
            expectWithoutCapture(f_line);
        }
    }

    /// @brief Expect that no captured log matches any substring of the given list
    /// @param [in] f_line               Line of the function call typically __LINE__
    /// @param [in] f_noMatchList_r      The substrings that must not match any log message
    void expectNoMatch(int f_line, const std::vector<std::string>& f_noMatchList_r)
    {
        if (!isCapturing)
        {
            expectWithoutCapture(f_line);
        }

        std::vector<std::string> logs{getCaptured()};
        for (const auto& log : logs)
        {
            std::cout << log << std::endl;
        }

        const bool foundAnyMatchingLog = hasSubstr(logs, f_noMatchList_r);
        if (foundAnyMatchingLog)
        {
            std::stringstream ss;
            for (const auto& unexpectedSubStr : f_noMatchList_r)
            {
                ss << "\"" << unexpectedSubStr << "\"\n";
            }
            FAIL() << "Found log message matching all unexpected substrings:\n"
                   << ss.str() << "\n"
                   << "ERROR: expectNoMatch() line: " << f_line;
        }
    }

    /// @brief Expect no logs to be captured
    void expectNoLogs(int f_line)
    {
        if (isCapturing)
        {
            std::vector<std::string> logs{getCaptured()};
            ASSERT_EQ(logs.size(), 0);
        }
        else
        {
            expectWithoutCapture(f_line);
        }
    }

    /// @brief Expect captured Logs
    /// @param f_line           Line of the function call typically __LINE__
    /// @param f_expectedLogs   Vector of substrings expected in the log message
    ///                         e.g. {"Substrings of", "log", "message"}
    /// @param permissive       If true, will assert that at least one log matches the substring
    ///                         If false, will assert that only a single log message was logged which must match the
    ///                         substrings
    void expectLog(int f_line, std::vector<std::string> f_expectedSubStrings, bool permissive = false)
    {
        if (!isCapturing)
        {
            expectWithoutCapture(f_line);
            return;
        }

        std::vector<std::string> logs{getCaptured()};
        if (!permissive)
        {
            ASSERT_THAT(logs.size(), ::testing::Eq(1)) << "    ERROR: expectLog() line: " << f_line;
            for (const auto& subString : f_expectedSubStrings)
            {
                ASSERT_THAT(logs.at(0), testing::HasSubstr(subString)) << "    ERROR: expectLog() line: " << f_line;
            }
        }
        else
        {
            ASSERT_GE(logs.size(), 1) << "    ERROR: expectLog() line: " << f_line;
            // check if any log matches all substrings
            if (hasSubstr(logs, f_expectedSubStrings))
            {
                return;
            }
            // Build error messages
            std::string substringsMsg = "";
            for (const auto& substring : f_expectedSubStrings)
            {
                substringsMsg += "\t> " + substring + "\n";
            }
            std::string captured = "";
            for (const auto& line : logs)
            {
                captured += "\t> " + line + "\n";
            }
            FAIL() << "ERROR: expectLog() line: " << f_line << "\n"
                   << "None of the captured logs matches all of the substrings: \n"
                   << substringsMsg << "\n"
                   << "Captured logs:\n"
                   << captured;
        }
    }

private:
    /// @brief Check if any of the given log matches all provided substrings
    /// @param f_logs_r The logs to check for substring
    /// @param f_expectedSubStrings_r The substrings to compare against
    /// @return True if all substrings are found in any of the logs, else false
    bool hasSubstr(const std::vector<std::string>& f_logs_r, const std::vector<std::string>& f_expectedSubStrings_r)
    {
        for (const std::string& log : f_logs_r)
        {
            if (hasSubstr(log, f_expectedSubStrings_r))
            {
                return true;
            }
        }
        return false;
    }

    /// @brief Check if the given log matches all provided substrings
    /// @param f_log_r The log to check for substring
    /// @param f_expectedSubStrings_r The substrings to compare against
    /// @return True if all substrings are found in the log, else false
    bool hasSubstr(const std::string& f_log_r, const std::vector<std::string>& f_expectedSubStrings_r)
    {
        for (const auto& subString : f_expectedSubStrings_r)
        {
            if (f_log_r.find(subString) == std::string::npos)
            {
                return false;
            }
        }
        return true;
    }

    /// @brief Get captured std::cout logs
    /// @return     Vector of strings, each vector element is one capture std::cout line
    std::vector<std::string> getCaptured()
    {
        std::vector<std::string> logs;
        std::stringstream logsStream(testing::internal::GetCapturedStdout());
        std::string log;
        while (getline(logsStream, log))
        {
            logs.push_back(log);
        }

        isCapturing = false;

        return logs;
    }

    /// @brief Error reaction: Capture without ExpectLogs(s)
    void captureWithoutExpect()
    {
        std::cerr << "    ERROR: capture() was called without expectLog(s)()!" << std::endl;
        exit(EXIT_FAILURE);
    }

    /// @brief Error reaction: ExpectLogs(s) without Capture
    void expectWithoutCapture(int f_line)
    {
        std::cerr << "    ERROR: expectLog(s)() was called without capture()! line: " << f_line << std::endl;
        exit(EXIT_FAILURE);
    }

    /// @brief Status of std::cout capturing
    bool isCapturing{false};
};

}  // namespace test
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
