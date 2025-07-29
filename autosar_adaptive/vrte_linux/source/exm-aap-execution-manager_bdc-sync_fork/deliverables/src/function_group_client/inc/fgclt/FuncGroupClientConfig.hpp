//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupClientConfig.hpp
/// @brief     Configuration for the Function Group Client
/// @copyright Robert Bosch GmbH  2018
/// @author    baetz

#ifndef EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED
#define EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{

namespace fgclt
{

namespace config
{

static constexpr uint8_t maxNrOfParallelJobs
    = utils::MAX_FUNC_GROUP_PARALLEL_REQUEST; ///< Maximum number of jobs the client can handle in
                                              ///< parallel.
static constexpr uint32_t defaultGetStateTimeoutMs
    = 50000U; ///< Default timeout for a single GetState request to get a response.
static constexpr uint32_t defaultRequestStateTimeoutMs
    = 50000U; ///< Default timeout for a single RequestState request to get a response.
static constexpr uint32_t defaultWaitTimeReadThreadMs
    = 200U; ///< Default time the read thread unblocks waiting for messages.
static constexpr uint64_t waitTimeBetweenBlockingGetStatesMs
    = 100U; ///< Time the read thread blocks before retrying a get state call with timeout.
static constexpr uint32_t defaultGetExecutionErrorTimeoutMs
    = 50000U; ///< Default timeout for a single GetExecutionError request to get a response.

} // namespace config
} // namespace fgclt
} // namespace exm

#endif // EXM_FUNCGROUPCLIENTCONFIG_HPP_INCLUDED
