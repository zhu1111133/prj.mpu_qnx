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
/// @file      ProxyField.hpp
/// @brief     Main class for proxy fields
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYFIELD_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYFIELD_HPP_INCLUDED

#include <gmock/gmock.h>

#include <cstddef>

#include <ara/core/future.h>
#include <ara/core/result.h>
#include <ara/com/types.h>

namespace ara {

namespace com {

/**
 * \brief Main class as a 'frontend' for \see IProxyField.
 *
 * The bridge pattern is used to enable access to field methods without a pointer
 * derefence, as required per AR API specification. The class template can be instantiated
 * with Boolean selectors (e.g. HasGetter) to configure which public methods are available.
 *
 */
template<typename FieldType_T, bool HasGetter = true, bool HasSetter = true, bool HasNotifier = true>
class ProxyField
{
public:
   using FieldType     = FieldType_T;
   using SamplePointer = SamplePtr<const FieldType>;

   /**
    * \brief Redirection to the field implementation's \see Subscribe() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( Subscribe, ara::core::Result<void>( size_t maxSampleCount ) );

   /**
    * \brief Redirection to the field implementation's \see Unsubscribe() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD0_T( Unsubscribe, void() );

   /**
    * \brief Redirection to the field implementation's \see GetSubscriptionState() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_CONST_METHOD0_T( GetSubscriptionState, ara::com::SubscriptionState() );

   /**
    * \brief Redirection to the field implementation's \see SetReceiveHandler() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( SetReceiveHandler, ara::core::Result<void>( ara::com::EventReceiveHandler handler ) );

   /**
    * \brief Redirection to the field implementation's \see UnsetReceiveHandler() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD0_T( UnsetReceiveHandler, ara::core::Result<void>() );

   /**
    * \brief Redirection to the field implementation's \see GetNewSamples() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD2_T( GetNewSamplesMock, ara::core::Result<size_t>( std::function<void (SamplePointer)> f, size_t maxNumberOfSamples ) );
   ara::core::Result<size_t> GetNewSamples( std::function<void (SamplePointer)> f, size_t maxNumberOfSamples = std::numeric_limits<size_t>::max() )
   {
      return GetNewSamplesMock( std::move( f ), maxNumberOfSamples );
   }

   /**
    * \brief Redirection to the field implementation's \see SetSubscriptionStateChangeHandler() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( SetSubscriptionStateChangeHandler, void (ara::com::SubscriptionStateChangeHandler handler) );

   /**
    * \brief Redirection to the field implementation's \see UnsetSubscriptionStateChangeHandler() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD0_T( UnsetSubscriptionStateChangeHandler, void() );

   /**
    * \brief Redirection to the field implementation's \see GetFreeSampleCount() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_CONST_METHOD0_T( GetFreeSampleCount, size_t() );

   /**
    * \brief Redirection to the field implementation's \see Get() method
    *
    * \remark This method only exists, if the field is configured with a getter.
    *
    * \remark
    * @ID{[SWS_CM_00132]}
    */
   MOCK_METHOD0_T( Get, ara::core::Future<FieldType>() );

   /**
    * \brief Redirection to the field implementation's \see Set() method
    *
    * \remark This method only exists, if the field is configured with a setter.
    *
    * \remark
    * @ID{[SWS_CM_00133]}
    */
   MOCK_METHOD1_T( Set, ara::core::Future<FieldType>( const FieldType& value ) );
};

} // namespace com

} // namespace ara

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_PROXYFIELD_HPP_INCLUDED
