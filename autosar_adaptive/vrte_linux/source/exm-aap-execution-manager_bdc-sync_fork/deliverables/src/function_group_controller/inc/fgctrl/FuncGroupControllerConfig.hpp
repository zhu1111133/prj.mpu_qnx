//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FuncGroupControllerConfig.hpp
/// @brief     Declaration/Definition of Config
/// @author    baetz
//=============================================================================
#ifndef EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED
#define EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED

#include <stdint.h>
#include "utils/PrimaryConfig.hpp"

namespace exm
{
namespace fgctrl
{
namespace config
{

    static constexpr uint32_t maxNrOfSupportedChannels = utils::MAX_FUNC_GROUP_CHANNEL;     ///< Maximum number of channels for incoming state client requests.
    static constexpr uint32_t maxNrOfRequests = utils::MAX_FUNC_GROUP_PARALLEL_REQUEST * maxNrOfSupportedChannels;    ///< Calculated configuration parameter for worst case amount of requests handled in parallel.
    static constexpr uint32_t pollLoopTimeMs = utils::SYSCALL_TIMEOUT;  ///< Time interval for the polling loop in the controller.

}  // namespace config
}  // namespace fgctrl
}  // namespace exm

#endif // EXM_FUNCGROUPCONTROLLERCONFIG_HPP_INCLUDED
