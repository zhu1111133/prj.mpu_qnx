//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      testconfig.hpp
/// @brief     Test configuration file
/// @copyright Robert Bosch GmbH 2018
/// @author    Jyothi Kuntegowda
//=============================================================================

#ifndef TESTCONFIG_HPP_INCLUDED
#define TESTCONFIG_HPP_INCLUDED

#include <stdint.h>
#include <sys/sched_aps.h>
#include <sys/neutrino.h>
#include <errno.h>

const char* MachineResourceGroup = "System";
constexpr uint16_t window_size = 100;
constexpr uint16_t AppPartition_maxBudget = 80;
constexpr uint16_t AppPartition_minBudget = 5;
char *expected_partition_name = nullptr;
#endif
