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
/// @author    Daniel Unger
//=============================================================================

#ifndef TESTCONFIG_HPP_INCLUDED
#define TESTCONFIG_HPP_INCLUDED

#include <unistd.h>

// Common values for ExMConfig and application
constexpr uid_t APPLICATION_UID = 1002;
constexpr gid_t APPLICATION_GID = 1001;

constexpr uid_t EXM_UID = 0; // not possible to spawn with a value different than 0! To be defined how to fix this!
constexpr gid_t EXM_GID = 50;

constexpr uid_t BOB_UID = 2000;
constexpr gid_t BOB_GID = 20;
#define BOB_N_SUPPL_GRP 7
#define BOB_SUPPL_GRP   20, 100, 101, 102, 103, 104, 105

constexpr uid_t EVE_UID = 3000;
constexpr gid_t EVE_GID = 30;
#define EVE_N_SUPPL_GRP 5
#define EVE_SUPPL_GRP   30, 100, 101, 102, 103

constexpr uid_t ALICE_UID = 4000;
constexpr gid_t ALICE_GID = 106;
#define ALICE_N_SUPPL_GRP 1
#define ALICE_SUPPL_GRP   106

constexpr uid_t TED_UID = 5000;
constexpr gid_t TED_GID = 106;
#define TED_N_SUPPL_GRP 1
#define TED_SUPPL_GRP   106


#define LIST_OF_EXM_GRP  51,52,53,54,55
#define N_EXM_GRP        5

extern bool last_test_finished;

#endif
