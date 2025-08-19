//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_UTILS_OBJECT_STORAGE_HPP
#define COM_UTILS_OBJECT_STORAGE_HPP

#include "mockins/pipc/loan/SamplePtr.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace utils
{
template<size_t N, typename SampleType>
class ObjectStorage
{
public:
    MOCK_METHOD0_T(getSampleAllocateePtr, pipc::loan::SamplePtr<SampleType>());
    MOCK_METHOD0_T(getLoanedPtr, pipc::loan::LoanedSamplePtr<SampleType>());
    MOCK_CONST_METHOD0(getUsed, uint32_t());
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_OBJECT_STORAGE_HPP
