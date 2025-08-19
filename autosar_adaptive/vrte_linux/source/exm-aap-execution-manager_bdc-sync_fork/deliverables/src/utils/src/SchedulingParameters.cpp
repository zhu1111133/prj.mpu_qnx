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
/// @file      SchedulingParameter.cpp
/// @brief     Definition for SchedulingParameter
/// @author    Avnish Kasbi
//=============================================================================

#include "utils/SchedulingParameters.hpp"

namespace exm 
{
namespace utils
{
    
const Integer SchedulingParameters::SCHED_FIFO_MIN = sched_get_priority_min(SCHED_FIFO);
const Integer SchedulingParameters::SCHED_RR_MIN = sched_get_priority_min(SCHED_RR);
const Integer SchedulingParameters::SCHED_OTHER_MIN = sched_get_priority_min(SCHED_OTHER);

const Integer SchedulingParameters::SCHED_FIFO_MAX = sched_get_priority_max(SCHED_FIFO);
const Integer SchedulingParameters::SCHED_RR_MAX = sched_get_priority_max(SCHED_RR);
const Integer SchedulingParameters::SCHED_OTHER_MAX = sched_get_priority_max(SCHED_OTHER);

} // namespace utils
} // namespace exm