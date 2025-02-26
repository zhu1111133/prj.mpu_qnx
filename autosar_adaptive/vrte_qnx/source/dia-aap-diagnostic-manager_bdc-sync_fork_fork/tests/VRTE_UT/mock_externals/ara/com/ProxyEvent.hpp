//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ProxyEvent.hpp
/// @brief     Front end class for proxy events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYEVENT_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYEVENT_HPP_INCLUDED

#include <gmock/gmock.h>

#include <cstddef>
#include <functional>

#include <ara/core/result.h>
#include <ara/com/types.h>

namespace ara {

namespace com {

/**
 * \brief Front end class for \see IProxyEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * derefence, as required per AR API specification.
 */
template<typename SampleType_T>
class ProxyEvent
{
public:
   using SampleType    = SampleType_T;
   using SamplePointer = SamplePtr<const SampleType>;

   MOCK_METHOD1_T( Subscribe, ara::core::Result<void>( size_t maxSampleCount ) );

   MOCK_METHOD0_T( Unsubscribe, void() );

   MOCK_CONST_METHOD0_T( GetSubscriptionState, ara::com::SubscriptionState() );

   MOCK_METHOD1_T( SetReceiveHandler, ara::core::Result<void>( ara::com::EventReceiveHandler handler ) );

   MOCK_METHOD0_T( UnsetReceiveHandler, ara::core::Result<void>() );

   MOCK_METHOD2_T( GetNewSamplesMock, ara::core::Result<size_t>( std::function<void (SamplePointer)> f, size_t maxNumberOfSamples ) );
   ara::core::Result<size_t> GetNewSamples( std::function<void (SamplePointer)> f, size_t maxNumberOfSamples = std::numeric_limits<size_t>::max() )
   {
      return GetNewSamplesMock( std::move( f ), maxNumberOfSamples );
   }

   MOCK_METHOD1_T( SetSubscriptionStateChangeHandler, ara::core::Result<void>( ara::com::SubscriptionStateChangeHandler handler ) );

   MOCK_METHOD0_T( UnsetSubscriptionStateChangeHandler, void() );

   MOCK_CONST_METHOD0_T( GetFreeSampleCount, size_t() );
};

} // namespace com

} // namespace ara

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYEVENT_HPP_INCLUDED
