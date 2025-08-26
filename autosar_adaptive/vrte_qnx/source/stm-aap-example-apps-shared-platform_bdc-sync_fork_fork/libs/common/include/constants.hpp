//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      constants.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef CONSTANTS_HPP_INCLUDED
#define CONSTANTS_HPP_INCLUDED

#include <chrono>

// Interval to use when polling Subscribe() or FindSevice()
static constexpr std::chrono::milliseconds c_aracomPollInterval{100};

// Number of retries to use when polling Subscribe()
static constexpr size_t                    c_aracomSubcribeRetries{100};

// Interval for the loop that waits for SIGTERM in a main.
static constexpr std::chrono::milliseconds c_waitForSigtermInterval{250};

// Directory to create named pipes for IPC with test scripts in.
static constexpr char c_namedPipesDir[] = "/opt/vrte/share/test/stm/";

#endif  // CONSTANTS_HPP_INCLUDED
