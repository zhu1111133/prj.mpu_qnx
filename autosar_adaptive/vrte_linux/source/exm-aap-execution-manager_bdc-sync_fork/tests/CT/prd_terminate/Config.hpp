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

#ifndef TEST_COMPONENT_PRD_TERMINATE_CONFIG_HPP_
#define TEST_COMPONENT_PRD_TERMINATE_CONFIG_HPP_

#include <sched.h>

#include "utils/AppInstId.hpp"

namespace exm {
namespace testing {

/* defining constants to be used within this test */
static constexpr uint32_t STRSIZE = 100;
static constexpr uint8_t ARRSIZE = 100;
static constexpr int SCHED_POLICY_INVALID = 49;
static constexpr int SCHED_DEFAULT = SCHED_OTHER;
static constexpr uid_t UID_NONROOT = 1000;
static constexpr uid_t UID_UNKNOWN = 5000;
static constexpr int WAIT_US = 1000;
static constexpr char BINARY_DEFAULT[] = "./APPID_DEFAULT";

static constexpr AppInstId APPID_DEFAULT = static_cast<AppInstId>(0);
static constexpr AppInstId APPID_UNKNOWN = static_cast<AppInstId>(5000);
static constexpr AppInstId APPID_argvSingle = static_cast<AppInstId>(1);
static constexpr AppInstId APPID_argvMax = static_cast<AppInstId>(2);
static constexpr AppInstId APPID_envpSingle = static_cast<AppInstId>(3);
static constexpr AppInstId APPID_envpMax = static_cast<AppInstId>(4);
static constexpr AppInstId APPID_cpuMax = static_cast<AppInstId>(5);
static constexpr AppInstId APPID_schedRRMin = static_cast<AppInstId>(6);
static constexpr AppInstId APPID_schedRRMax = static_cast<AppInstId>(7);
static constexpr AppInstId APPID_schedFIFOMin = static_cast<AppInstId>(8);
static constexpr AppInstId APPID_schedFIFOMax = static_cast<AppInstId>(9);
static constexpr AppInstId APPID_schedOTHERMin = static_cast<AppInstId>(10);
static constexpr AppInstId APPID_schedOTHERMax = static_cast<AppInstId>(11);
static constexpr AppInstId APPID_fdARA = static_cast<AppInstId>(12);
static constexpr AppInstId APPID_fdSM = static_cast<AppInstId>(13);
static constexpr AppInstId APPID_fdNoNull = static_cast<AppInstId>(14);
static constexpr AppInstId APPID_maxEnvFd = static_cast<AppInstId>(15);
static constexpr AppInstId APPID_faInit = static_cast<AppInstId>(16);
static constexpr AppInstId APPID_faClose = static_cast<AppInstId>(17);
static constexpr AppInstId APPID_NORMAL = static_cast<AppInstId>(18);
static constexpr AppInstId APPID_killNORMAL = static_cast<AppInstId>(19);
static constexpr AppInstId APPID_SIGTERM = static_cast<AppInstId>(20);
static constexpr AppInstId APPID_killSIGTERM = static_cast<AppInstId>(21);
static constexpr AppInstId APPID_SIGKILL = static_cast<AppInstId>(22);
static constexpr AppInstId APPID_killSIGKILL = static_cast<AppInstId>(23);
static constexpr AppInstId APPID_ReleaseError = static_cast<AppInstId>(24);
static constexpr AppInstId APPID_allOK = static_cast<AppInstId>(25);

}} // namespaces

#endif /* header include protection */
