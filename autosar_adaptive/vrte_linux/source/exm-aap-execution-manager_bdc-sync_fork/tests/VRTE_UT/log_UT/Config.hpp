//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Config.hpp
/// @brief  Definition of class Config
//=============================================================================

#ifndef TEST_COMPONENT_LOG_CONFIG_HPP_
#define TEST_COMPONENT_LOG_CONFIG_HPP_

#include <sched.h>

#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm {
namespace testing {

/* defining constants to be used within this test */
static constexpr uint32_t STRSIZE = 100;

static constexpr AppInstId APPID_DEFAULT = static_cast<AppInstId>(0);
static constexpr AppInstId APPID_UNKNOWN = static_cast<AppInstId>(5000);
static constexpr AppInstId APPID_allOK = static_cast<AppInstId>(25);

FuncGroupId group1_Id = static_cast<FuncGroupId>(1); ///< Definition of a FG ID for testing purposes.
FuncGroupId groupInvalid_Id = static_cast<FuncGroupId>(500); ///< Definition of a FG ID for testing purposes.

FuncGroupStateId state1_Id = static_cast<FuncGroupStateId>(1); ///< Definition of a FG State ID for testing purposes.
FuncGroupStateId stateInavlid_Id = static_cast<FuncGroupStateId>(500); ///< Definition of a FG State ID for testing purposes.

static constexpr const char* GROUP1_NAME = "FuncGroup1"; ///< Definition of a FG Name for testing purposes.

static constexpr const char* state1_Name = "Startup"; ///< Definition of a FG State Name for testing purposes.
static constexpr const char* stateInvalid = "InavlidState"; ///< Definition of a FG State Name for testing purposes.

}
} // namespaces

#endif /* header include protection */

