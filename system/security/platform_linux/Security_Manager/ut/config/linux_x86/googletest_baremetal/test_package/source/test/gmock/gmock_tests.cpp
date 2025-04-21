//=============================================================================
//  C O P Y R I G H T
//-----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
// Maintainer(s): Hua Minh Tri (RBVH/EDA1)
//-----------------------------------------------------------------------------


// clang-format off
/** @file gmock_validation_tests.cpp
 * /brief
 * Validationtests for tool qualification of googlemock framwork.
 *
 * | Version | Date       | Description                                     | Author         |
 * | :----:  | :--------  | :-----------------------------------------------| :------------- |
 * | 0.1     | 22.05.2019 | Initial Version of Test Source File             | M. Ruebesam    |
 * | 1.0     | 10.08.2021 | Update qualificationtest for Google test 1.11   | HTR1HC         |
 *
 */
// clang-format on

//\cond
#include "Mock_Class.h"
#include <iostream>
#include <limits>
#include <stddef.h>
#include <string>
#include <vector>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#if defined(GTEST_OS_WINDOWS)
#include <objbase.h>
#endif

#include "gmock/internal/gmock-port.h"
#include "gtest/gtest-spi.h"

#define MOCK_MATCHERS
#define MOCK_TESTS
//\endcond
