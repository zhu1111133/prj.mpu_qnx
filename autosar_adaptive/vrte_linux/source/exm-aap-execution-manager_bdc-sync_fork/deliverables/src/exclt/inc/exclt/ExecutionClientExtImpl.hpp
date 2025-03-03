//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClientExtImpl.hpp
/// @brief     ExecutionClientExtImpl Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda

#ifndef _EXECUTIONCLIENTIMPL_HPP_INCLUDED
#define _EXECUTIONCLIENTIMPL_HPP_INCLUDED

#include "bosch/vrte/exm/ExecutionClientExt.hpp"
#include "utils/EnVariables.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/String.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{
/// @class   ExecutionClientImpl
/// @brief   ExecutionClient Implementation class
class ExecutionClientExtImpl : public bosch::vrte::exm::IExecutionClientExt
{
public:
    /// @brief Destructor
    ~ExecutionClientExtImpl() override;

    /// @brief Constructor
    ExecutionClientExtImpl();

    /// @brief No copy constructor needed.
    ExecutionClientExtImpl(const ExecutionClientExtImpl&) = delete;

    /// @brief No copy assignment operator needed.
    ExecutionClientExtImpl& operator=(const ExecutionClientExtImpl&) = delete;

    // rule of five
    ExecutionClientExtImpl(ExecutionClientExtImpl&&) = delete;
    ExecutionClientExtImpl& operator=(ExecutionClientExtImpl&&) = delete;

    /// @brief Function to retrieve the executableVersion
    /// @return  const char*        executableVersion. On error, an empty string is returned
    const char* GetExecutableVersion() const noexcept override;

    /// @brief Function to retrieve the logTraceDefaultLogLevel
    /// @return  const char*        logTraceDefaultLogLevel. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetlogTraceDefaultLogLevel() const noexcept override;

    /// @brief Function to retrieve the logTraceFilePath
    /// @return  const char*        logTraceFilePath. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetLogTraceFilePath() const noexcept override;

    /// @brief Function to retrieve the logTraceFileSize
    /// @return  const char*        logTraceFileSize. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetLogTraceFileSize() const noexcept override;

    /// @brief Function to retrieve the logTraceLogMode
    /// @return  const char*        logTraceLogMode. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetLogTraceLogMode() const noexcept override;

    /// @brief Function to retrieve the logTraceProcessDesc
    /// @return  const char*        logTraceProcessDesc. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetLogTraceProcessDesc() const noexcept override;

    /// @brief Function to retrieve the logTraceProcessId
    /// @return  const char*        logTraceProcessId. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetlogTraceProcessId() const noexcept override;

    /// @brief Function to retrieve the Process Identifier
    /// Each Process has a unique Identifier which is defined by the Execution Manager. This Identifier can
    /// be retrieved by the Process using this function
    /// @return  const char*        Process Identifer. On error, an empty string is returned
    /// @brief DEPRECATED !! NPOT TO BE USED!!
    /// @deprecated
    const char* GetProcessIdentifier() const noexcept override;

private:
    /// @brief Max size of the stored strings
    static constexpr uint32_t STR_MAX_SIZE = ::exm::utils::INSTANCE_NAME_SIZE;

    /// @brief Stores the received executable version info
    ::exm::utils::String<STR_MAX_SIZE> executableVersion;

    /// @brief Stores the received default log level
    ::exm::utils::String<STR_MAX_SIZE> logTraceDefaultLogLevel;

    /// @brief Stores the received log file path
    ::exm::utils::String<STR_MAX_SIZE> logTraceFilePath;

    /// @brief Stores the received log file size
    ::exm::utils::String<STR_MAX_SIZE> logTraceFileSize;

    /// @brief Stores the received log mode
    ::exm::utils::String<STR_MAX_SIZE> logTraceLogMode;

    /// @brief Stores the received process description
    ::exm::utils::String<STR_MAX_SIZE> logTraceProcessDesc;

    /// @brief Stores the received log trace id
    ::exm::utils::String<STR_MAX_SIZE> logTraceProcessId;

    /// @brief Stores the received unique process identifier
    ::exm::utils::String<STR_MAX_SIZE> processIdentifier;

}; /* class ExecutionClientImpl */
} /* namespace exm */
} /* namespace vrte */
} /* namespace bosch */
#endif
