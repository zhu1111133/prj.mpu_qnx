//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file       TestMacros.hpp
/// @brief      Macros for Tests
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Christopher Serr

#ifndef COMMON_TESTMACROS_HPP_INCLUDED
#define COMMON_TESTMACROS_HPP_INCLUDED

#include "utils/StdReturnType.hpp"
#include <gtest/gtest.h>

#define ASSERT_OK(expr)  ASSERT_EQ(::exm::StdReturnType::OK, expr)
#define ASSERT_ERR(expr) ASSERT_NE(::exm::StdReturnType::OK, expr)
#define EXPECT_OK(expr)  EXPECT_EQ(::exm::StdReturnType::OK, expr)
#define EXPECT_ERR(expr) EXPECT_NE(::exm::StdReturnType::OK, expr)

#endif