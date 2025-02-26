//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      demo_helper.hpp
/// @brief     Helper file for demo relevant applications
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#ifndef TESTCONFIG_HPP_INCLUDED
#define TESTCONFIG_HPP_INCLUDED

#define TEST_APP_FIFO_POLICY        SCHED_FIFO
#define TEST_APP_FIFO_PRIORITY      (sched_get_priority_min(SCHED_FIFO) + 1)
#define TEST_APP_RR_POLICY          SCHED_RR
#define TEST_APP_RR_PRIORITY        (sched_get_priority_min(SCHED_RR) + 15)
#define TEST_APP_OTHER_POLICY       SCHED_OTHER
#define TEST_APP_OTHER_PRIORITY     sched_get_priority_min(SCHED_OTHER)

#define EXM_POLICY                  SCHED_RR
#define EXM_PRIORITY                11


#endif
