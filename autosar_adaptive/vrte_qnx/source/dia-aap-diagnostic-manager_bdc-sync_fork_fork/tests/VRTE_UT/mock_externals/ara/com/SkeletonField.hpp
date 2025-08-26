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
/// @file      SkeletonField.hpp
/// @brief     Main class for proxy fields
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONFIELD_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONFIELD_HPP_INCLUDED

#include <gmock/gmock.h>

#include <functional>

#include <ara/core/result.h>
#include <ara/core/future.h>
#include <ara/com/types.h>

namespace ara {

namespace com {

/**
 * \brief Main class as a 'frontend' for \see ISkeletonField.
 *
 * The bridge pattern is used to enable access to field methods without a pointer
 * derefence, as required per AR API specification. The class template can be instantiated
 * with Boolean selectors (e.g. HasGetter) to configure which public methods are available.
 */
template<typename FieldType_T, bool HasGetter = true, bool HasSetter = true, bool HasNotifier = true>
class SkeletonField
{
public:
   using FieldType = FieldType_T;

   /**
    * \brief Redirection to the field implementation's \see RegisterGetHandler() method
    *
    * \remark This method only exists, if the field is configured with a getter.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( RegisterGetHandler, ara::core::Result<void>( std::function<ara::core::Future<FieldType>( )> getHandler ) );

   /**
    * \brief Redirection to the field implementation's \see RegisterSetHandler() method
    *
    * \remark This method only exists, if the field is configured with a getter.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( RegisterSetHandler, ara::core::Result<void>( std::function<ara::core::Future<FieldType>( const FieldType& value )> setHandler ) );

   /**
    * \brief Redirection to the field implementation's \see Update() method
    *
    * \remark This method only exists, if the field is configured with a notifier.
    *
    * \remark
    * @ID{[SWS_CM_00120]}
    */
   MOCK_METHOD1_T( Update, ara::core::Result<void>( const FieldType& value ) );

   /** \brief Redirection to the field implementation's \see Offer() method */
   MOCK_METHOD0_T( Offer, ara::core::Result<void>() );

   /** \brief Redirection to the field implementation's \see StopOffer() method */
   MOCK_METHOD0_T( StopOffer, void() );
};

} // namespace com

} // namespace ara

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONFIELD_HPP_INCLUDED
