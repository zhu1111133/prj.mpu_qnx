//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef PHMDEMO_UTILITIES_HPP
#define PHMDEMO_UTILITIES_HPP

#include <time.h>

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace demo
{

class PhmDemoUtilities
{
public:
    // API to add the time values in two timespec structures
    timespec addTime(const timespec& time1, const timespec& time2) const;

private:
    const int64_t k_nsecInSec = 1000000000;
};

}  // namespace demo
}  // namespace vrte
}  // namespace bosch

#endif  // PHMDEMO_UTILITIES_HPP
