//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Test_Config.hpp
/// @brief     Declaration/Definition of Test_Config
/// @author    baetz
//=============================================================================
#ifndef _TEST_CONFIG_HPP_
#define _TEST_CONFIG_HPP_

#include <sched.h>

// Global variable that is used for the
extern int criticalErrorCounter;


namespace exm
{
namespace testing
{

enum class Config
{
    DoNothing = 0,
    EmptyInstall,
    BasicInstall,
    GroupNotAvailable,
    StateNotAvailable,
    NoStateManager,
    TwoStateManagers,
    SchedulingPolicyNegative,
    SchedulingPolicyTooHigh,
    SchedulingFIFO_PrioNegative,
    SchedulingFIFO_PrioMinMINUSOne,
    SchedulingFIFO_PrioMin,
    SchedulingFIFO_PrioMax,
    SchedulingFIFO_PrioMaxPLUSone,
    SchedulingRR_PrioNegative,
    SchedulingRR_PrioMinMINUSOne,
    SchedulingRR_PrioMin,
    SchedulingRR_PrioMax,
    SchedulingRR_PrioMaxPLUSone,
    SchedulingOTHER_PrioNegative,
    SchedulingOTHER_PrioMinMINUSOne,
    SchedulingOTHER_PrioMin,
    SchedulingOTHER_PrioMax,
    SchedulingOTHER_PrioMaxPLUSone,
    SchedulingBADReturntype,
    SchedulingNOTAPPLICABLE
};

struct ScheduleParameters
{
    int sch_policy;
    int sch_priority;
};

extern const  ScheduleParameters SchedulingPolicyNegative_p        ;
extern const  ScheduleParameters SchedulingPolicyTooHigh_p         ;
extern const  ScheduleParameters SchedulingFIFO_PrioNegative_p     ;
extern const  ScheduleParameters SchedulingFIFO_PrioMinMINUSOne_p  ;
extern const  ScheduleParameters SchedulingFIFO_PrioMin_p          ;
extern const  ScheduleParameters SchedulingFIFO_PrioMax_p          ;
extern const  ScheduleParameters SchedulingFIFO_PrioMaxPLUSone_p   ;
extern const  ScheduleParameters SchedulingRR_PrioNegative_p       ;
extern const  ScheduleParameters SchedulingRR_PrioMinMINUSOne_p    ;
extern const  ScheduleParameters SchedulingRR_PrioMin_p            ;
extern const  ScheduleParameters SchedulingRR_PrioMax_p            ;
extern const  ScheduleParameters SchedulingRR_PrioMaxPLUSone_p     ;
extern const  ScheduleParameters SchedulingOTHER_PrioNegative_p    ;
extern const  ScheduleParameters SchedulingOTHER_PrioMinMINUSOne_p ;
extern const  ScheduleParameters SchedulingOTHER_PrioMin_p         ;
extern const  ScheduleParameters SchedulingOTHER_PrioMax_p         ;
extern const  ScheduleParameters SchedulingOTHER_PrioMaxPLUSone_p  ;
extern const  ScheduleParameters SchedulingBADReturntype_p         ;
extern const  ScheduleParameters SchedulingNOTAPPLICABLE_p         ;

}
} /* all namespaces */

extern exm::testing::Config MfeConfig;

#endif // _TEST_CONFIG_HPP_
