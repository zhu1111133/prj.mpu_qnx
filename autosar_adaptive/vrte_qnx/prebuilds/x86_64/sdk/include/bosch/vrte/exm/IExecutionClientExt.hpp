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
//
/// @file      IExecutionClientExt.hpp
/// @brief     ExecutionClientExt Interface to ExecutionClientExt
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author
//====================================================================================

#ifndef _IEXECUTIONCLIENTEXT_HPP_INCLUDED
#define _IEXECUTIONCLIENTEXT_HPP_INCLUDED

namespace bosch
{
namespace vrte
{
namespace exm
{

/// @brief Interface to ExecutionClientExt class
class IExecutionClientExt
{
public:
    /// @brief Destructor
    virtual ~IExecutionClientExt() = default;

    /// @brief Function to retrieve the executableVersion
    /// @return  const char*        executableVersion. On error, an empty string is returned
    virtual const char* GetExecutableVersion() const = 0;

    /// @brief Function to retrieve the logTraceDefaultLogLevel
    /// @return  const char*        logTraceDefaultLogLevel. On error, an empty string is returned
    virtual const char* GetlogTraceDefaultLogLevel() const = 0;

    /// @brief Function to retrieve the logTraceFilePath
    /// @return  const char*        logTraceFilePath. On error, an empty string is returned
    virtual const char* GetLogTraceFilePath() const = 0;

    /// @brief Function to retrieve the logTraceFileSize
    /// @return  const char*        logTraceFileSize. On error, an empty string is returned
    virtual const char* GetLogTraceFileSize() const = 0;

    /// @brief Function to retrieve the logTraceLogMode
    /// @return  const char*        logTraceLogMode as comma-separated values. On error, an empty string is returned
    virtual const char* GetLogTraceLogMode() const = 0;

    /// @brief Function to retrieve the logTraceProcessDesc
    /// @return  const char*        logTraceProcessDesc. On error, an empty string is returned
    virtual const char* GetLogTraceProcessDesc() const = 0;

    /// @brief Function to retrieve the logTraceProcessId
    /// @return  const char*        logTraceProcessId. On error, an empty string is returned
    virtual const char* GetlogTraceProcessId() const = 0;

    /// @brief Function to retrieve the Process Identifier
    /// Each Process has a unique Identifier which is defined by the Execution Manager. This Identifier can
    /// be retrieved by the Process using this function
    /// @return  const char*        Process Identifer. On error, an empty string is returned
    virtual const char* GetProcessIdentifier() const = 0;

}; // class IExecutionClientExt
} // namespace exm
} // namespace vrte
} // namespace bosch
#endif
