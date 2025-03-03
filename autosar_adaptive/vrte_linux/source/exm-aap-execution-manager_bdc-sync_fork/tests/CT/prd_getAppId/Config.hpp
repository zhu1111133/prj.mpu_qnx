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

#ifndef TEST_GETAPPID_CONFIG_HPP_
#define TEST_GETAPPID_CONFIG_HPP_

#include <sched.h>

#include "utils/AppInstId.hpp"

namespace exm {
namespace testing {

/* defining constants to be used within this test */
static constexpr uint32_t STRSIZE = 100;
static constexpr uint8_t ARRSIZE = 100;
static constexpr uint8_t DIRSIZE = 100U;
static constexpr int WAIT_US = 1000;

static constexpr char WORKINGDIR_DEFAULT[] = "./"; //Current working directory by default

static constexpr AppInstId APPID_UNKNOWN = static_cast<AppInstId>(5000);
static constexpr AppInstId APPID_testapp = static_cast<AppInstId>(1);

}} // namespaces

#endif /* header include protection */
