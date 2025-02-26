//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      SkeletonEvent.hpp
/// @brief     Front end class for skeleton events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONEVENT_HPP_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONEVENT_HPP_INCLUDED

#include <gmock/gmock.h>

#include <ara/core/result.h>
#include <ara/com/types.h>

namespace ara {

namespace com {

/**
 * \brief Front end class for \see ISkeletonEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * derefence, as required per AR API specification.
 *
 */
template<typename SampleType_T>
class SkeletonEvent
{
public:
   using SampleType = SampleType_T;


   /** \brief Redirection to the event implementation's \see Send() method */
   MOCK_METHOD1_T( Send, ara::core::Result<void>( const SampleType& ) );

   /** \brief Redirection to the event implementation's \see Send() method */
   MOCK_METHOD1_T( Send, ara::core::Result<void>( ara::com::SampleAllocateePtr<SampleType> ) );

   /** \brief Redirection to the event implementation's \see Allocate() method */
   MOCK_METHOD0_T( Allocate, ara::com::SampleAllocateePtr<SampleType>() );

   /** \brief Redirection to the event implementation's \see Offer() method */
   MOCK_METHOD0_T( Offer, ara::core::Result<void>() );

   /** \brief Redirection to the event implementation's \see StopOffer() method */
   MOCK_METHOD0_T( StopOffer, void() );
};

} // namespace com

} // namespace ara

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_ARA_COM_SKELETONEVENT_HPP_INCLUDED
