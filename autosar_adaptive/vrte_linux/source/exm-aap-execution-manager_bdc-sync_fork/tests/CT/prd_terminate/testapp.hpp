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
///  @file        testapp.hpp
///  @brief       helper functions for testing application crashes

#ifndef TEST_COMPONENT_PRD_PROCESSDRIVER_TESTAPP_HPP_
#define TEST_COMPONENT_PRD_PROCESSDRIVER_TESTAPP_HPP_

void testapp_exitSuccess();
void testapp_exitFailure();
void testapp_delayedStart();
void testapp_invalidAppid();
void testapp_exitAppCrash(const char* vector);

#endif
