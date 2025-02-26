//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_ISkeletonEvent.hpp
/// @brief     Declaration/Definition of Mock_ISkeletonEvent
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_ISKELETON_EVENT_HPP
#define ARA_COM_TESTING_MOCK_ISKELETON_EVENT_HPP

#include "ara/com/ISkeletonEvent.hpp"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
template<typename SampleType_T>
class Mock_ISkeletonEvent : public ISkeletonEvent<SampleType_T>
{
public:
    using SampleType         = SampleType_T;
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;
    
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());

    MOCK_METHOD1_T(Send, ara::core::Result<void>(const SampleType& data));
    MOCK_METHOD1_T(Send, ara::core::Result<void>(SampleAllocateePtr data));

    ara::core::Result<ara::com::SampleAllocateePtr<SampleType>> Allocate() override
    {
        return ara::com::SampleAllocateePtr<SampleType>(nullptr);
    }
    MOCK_METHOD0_T(Offer, ara::core::Result<void>());
    MOCK_METHOD0_T(StopOffer, void());
};

} // namespace testing
} // namespace com
} // namespace ara

#endif // ARA_COM_TESTING_MOCK_ISKELETON_EVENT_HPP
