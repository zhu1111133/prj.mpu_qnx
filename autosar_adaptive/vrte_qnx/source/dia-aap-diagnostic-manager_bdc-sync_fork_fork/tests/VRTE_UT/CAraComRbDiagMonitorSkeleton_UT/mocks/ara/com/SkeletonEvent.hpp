//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef ARA_COM_SKELETON_EVENT_HPP
#define ARA_COM_SKELETON_EVENT_HPP

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara {

namespace com {

/**
 * \brief Front end class for \see ISkeletonEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * dereference, as required per AR API specification.
 *
 */
template<typename SampleType_T>
class SkeletonEvent
{
   // Make the Skeleton Factory a friend class
   //template<ara::com::NetworkBindingEnum NetworkBinding>
   //friend class ::com::service_deployment::SkeletonFactory;

public:
   using SampleType = SampleType_T;

   //using ParentTypeUniquePtr = UniquePtr<ISkeletonEvent<SampleType>>;
   //bool varSendStatus=false;
   /** \brief Default constructor */
   SkeletonEvent() = default;

   /** \brief Redirection to the event implementation's \see Send() method */
   MOCK_METHOD( ara::core::Result<void>, Send, ( const SampleType& value ) );
};

} // namespace com

} // namespace ara

#endif // ARA_COM_SKELETON_EVENT_HPP_
