//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       TestMacros.hpp
/// @brief      Macros for Tests
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef COMMON_TESTMACROS_HPP_INCLUDED
#define COMMON_TESTMACROS_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include <gtest/gtest.h>

#define ASSERT_OK(expr) ASSERT_EQ(::exm::StdReturnType::OK, expr)
#define ASSERT_ERR(expr) ASSERT_NE(::exm::StdReturnType::OK, expr)
#define EXPECT_OK(expr) EXPECT_EQ(::exm::StdReturnType::OK, expr)
#define EXPECT_ERR(expr) EXPECT_NE(::exm::StdReturnType::OK, expr)

#endif