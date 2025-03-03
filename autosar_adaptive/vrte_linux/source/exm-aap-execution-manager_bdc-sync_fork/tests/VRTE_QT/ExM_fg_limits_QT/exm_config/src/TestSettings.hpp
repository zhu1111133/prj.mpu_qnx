//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      TestSettings.hpp
/// @brief     Declaration/Definition of TestSettings
/// @author    baetz
//=============================================================================
#ifndef TESTSETTINGS_HPP_
#define TESTSETTINGS_HPP_

#include "utils/PrimaryConfig.hpp"
namespace exm {

namespace testing {

static constexpr uint32_t MAX_FG_TESTED = 3; // Nr of Function Groups actually filled with processes.
static constexpr uint32_t MAX_FG_STATES_TESTED = 10; // Nr of Function Group states actually filled with processes.
static_assert(MAX_FG_TESTED < utils::MAX_FUNC_GROUP, "Error, trying to test more FGs than allowed.");
static_assert(MAX_FG_STATES_TESTED < utils::MAX_FUNC_GROUP_STATE_PER_FG, "Error, trying to test more FG states than allowed.");
static constexpr uint32_t INCREMENT = utils::MAX_PROCESS_PER_FUNC_GROUP_STATE / (MAX_FG_STATES_TESTED *2) ;
static constexpr uint32_t PROCESSES_IN_FIRST_FG = (MAX_FG_STATES_TESTED * INCREMENT);
static_assert((PROCESSES_IN_FIRST_FG+((MAX_FG_TESTED-1)*MAX_FG_STATES_TESTED))<=(utils::PROCESS_MAX-1),"Number of processes not sufficient for test." );

}  // namespace testing

}  // namespace exm


#endif /* TESTSETTINGS_HPP_ */
