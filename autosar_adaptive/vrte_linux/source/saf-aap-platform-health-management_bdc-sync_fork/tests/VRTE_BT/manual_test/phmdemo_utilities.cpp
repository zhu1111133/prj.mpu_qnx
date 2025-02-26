//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "phmdemo_utilities.hpp"

namespace bosch
{
namespace vrte
{
namespace demo
{

timespec PhmDemoUtilities::addTime(const timespec& time1, const timespec& time2) const
{
    timespec resultTime;

    resultTime.tv_sec = time1.tv_sec + time2.tv_sec + ((time1.tv_nsec + time2.tv_nsec) / k_nsecInSec);
    resultTime.tv_nsec = static_cast<uint32_t>((time1.tv_nsec + time2.tv_nsec) % k_nsecInSec);

    return resultTime;
}

}  // namespace demo
}  // namespace vrte
}  // namespace bosch
