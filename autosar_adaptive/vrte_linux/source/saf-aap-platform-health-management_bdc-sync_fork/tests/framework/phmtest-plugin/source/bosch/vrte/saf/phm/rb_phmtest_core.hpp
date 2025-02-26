//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_PHMTEST_CORE_HPP_INCLUDED
#define RB_PHMTEST_CORE_HPP_INCLUDED

#include <pthread.h>

#include <cstddef>
#include <cstdint>
#include <string>

#include "bosch/vrte/saf/phm/rb_phmtest.hpp"
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"
#include "bosch/vrte/saf/ted/utils/rb_stringparser.hpp"

using namespace bosch::vrte::saf;

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

void initTest(CPhmPlugin* f_plugin_p);
void cleanupTest(void);
void setResultDetailsBuffer(std::string* f_resultDetails_p);
void fillResultDetailsBuffer(const std::string& f_resultDetails_r);
int createThread(size_t f_stackSize);
int terminateThread(pthread_t f_threadId);
int getThreadStatus(pthread_t f_threadId);
int testThread(ted::utils::CStringParser& f_parser_r);
int connectPhm(void);
int disconnectPhm(void);
void showConfig(void);
int defineFlowSimulation(ted::utils::CStringParser& f_parser_r);
int defineFlowSimulationCommands(ted::utils::CStringParser& f_parser_r, ted::CommandQueue& queue);
int clearFlowSimulation(ted::utils::CStringParser& f_parser_r);
int showFlowSimulation(ted::utils::CStringParser& f_parser_r);
int startFlowSimulation(ted::utils::CStringParser& f_parser_r);
int stopFlowSimulation(ted::utils::CStringParser& f_parser_r);
int leaveFlowSimulation(ted::utils::CStringParser& f_parser_r);
#ifdef ENABLE_HEALTH_CHANNEL
int testHealthStatus(const std::string& f_arg_r);
#endif

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_PHMTEST_CORE_HPP_INCLUDED
