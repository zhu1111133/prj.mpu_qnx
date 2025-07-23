//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
#define COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP

#include "binding/SerializedSample.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonEvent.hpp"
#include "pipc/pub_sub/LoanPublisher.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ISerializer.hpp"

namespace com
{
namespace binding_pipc
{
inline namespace stub
{
/** \brief Stub class for EventPublisherSerialized */
template<size_t N, typename SampleType_T, typename Publisher = pipc::pub_sub::LoanPublisher<binding::SerializedSample>>
class EventPublisherSerialized : public testing::NiceMock<ara::com::testing::Mock_ISkeletonEvent<SampleType_T>>
{
public:
    template<typename... Args>
    EventPublisherSerialized(const Args&...)
    {
    }
};

} // namespace stub
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_EVENT_PUBLISHER_SERIALIZED_HPP
