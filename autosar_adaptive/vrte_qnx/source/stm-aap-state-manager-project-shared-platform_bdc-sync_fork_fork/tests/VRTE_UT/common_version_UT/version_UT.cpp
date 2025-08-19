//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_version_UT/version_UT.cpp
/// @brief     Unit tests for version.cpp
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for version.cpp.</ts_dd>

#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/version.hpp"
#include <gtest/gtest.h>

using namespace bosch::vrte::stm;

/// <dt>Description</dt><dd>Check GitHash() function.</dd>
/// <dt>Expected result</dt><dd>Returns a valid string (not null).</dd>
TEST(Version_Test, GitHash__notNull)
{
    EXPECT_NE(GitHash(), nullptr);
}
