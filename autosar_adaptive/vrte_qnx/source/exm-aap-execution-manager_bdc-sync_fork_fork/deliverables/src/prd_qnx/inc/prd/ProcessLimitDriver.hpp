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

/// @file      ProcessLimits.hpp
/// @brief     Implementation of process limit driver (posix rlimits) for QNX
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yohan Pistor

#ifndef _PROCESSLIMITDRIVER_HPP_INCLUDED
#define _PROCESSLIMITDRIVER_HPP_INCLUDED

#include "utils/ProcessLimits.hpp"

namespace exm
{
namespace prd
{

/// @class    ProcessLimitDriver
/// @brief    Implementation of process limit driver (posix rlimits) for QNX
class ProcessLimitDriver
{
public:
    /// @brief Constructor
    ProcessLimitDriver() = default;

    /// @brief Destructor
    virtual ~ProcessLimitDriver() = default;

    // rule of five
    ProcessLimitDriver(const ProcessLimitDriver&) = delete;
    ProcessLimitDriver(ProcessLimitDriver&&) = delete;
    ProcessLimitDriver& operator=(const ProcessLimitDriver&) = delete;
    ProcessLimitDriver& operator=(ProcessLimitDriver&&) = delete;

    /// @brief Sets the limits for the calling process
    /// @traceid{SWS_EM_02102}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02106}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02107}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02108}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @traceid{SWS_EM_02103}@tracestatus{implemented}
    /// @uptrace{RS_EM_00005}
    /// @param[in] plimits Process limits to be set
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of an error
    static StdReturnType SetProcessLimits(const utils::ProcessLimits& plimits);

    /// @brief Gets the current limits of the calling process
    /// @param[out] plimits Reference to process limits of the calling process
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of an error
    static StdReturnType GetProcessLimits(utils::ProcessLimits& plimits);

private:
    /// @brief Maps a process limit type to the corresponding posix rlimit type id
    /// @param[in] plimit_type Process limit type
    /// @param[out] rlimit_type Posix rlimit type id
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of an error
    static StdReturnType MapProcessLimitTypeToRlimitType(utils::ProcessLimit::LimitType plimit_type, int32_t& rlimit_type);

    /// @brief Sets the rlimit for the calling process
    /// @param[in] plimits Reference to process limits
    /// @param[in] plimit_type Rlimit type to be set
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of an error
    static StdReturnType SetRLimit(const utils::ProcessLimits& plimits, utils::ProcessLimit::LimitType plimit_type);

    /// @brief Gets and pushes the rlimit of the calling process
    /// @param[in] plimits Reference to process limits
    /// @param[in] plimit_type Rlimit type to be read
    /// @return StdReturnType::OK for success, StdReturnType::GENERAL_ERROR in case of an error
    static StdReturnType GetRLimit(utils::ProcessLimits& plimits, utils::ProcessLimit::LimitType plimit_type);

}; // class ResourceGroupMgmt
} // namespace prd
} // namespace exm

#endif
