//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef SERVICE_CRBDIAGEVENT_SKELETON_H_INCLUDED
#define SERVICE_CRBDIAGEVENT_SKELETON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "ara/runtime.h"
#include <ara/com/SkeletonField.hpp>
#include <ara/core/instance_specifier.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace event {

using EventStatusType = uint8_t;

namespace skeleton {

namespace fields {

using EventStatus           = ara::com::SkeletonField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>;
using FaultDetectionCounter = ara::com::SkeletonField<int8_t>;

} // namespace fields

class CRbDiagEventSkeletonMock
   : public MockDelegatee<CRbDiagEventSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagEventSkeletonMock";
   }

   static CRbDiagEventSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagEventSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};
class CRbDiagEventSkeleton
{
public:

   /**
    * Ctor taking instance specifier as parameter.
    */
   CRbDiagEventSkeleton( const ara::core::InstanceSpecifier&, const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
   {
      (void) mode;
   }

   /**
    * The middleware implementer should care in his dtor implementation,
    * that he internally triggers the functionality of
    * StopOfferService() in case this service instance
    * has been offered before. This is a convenient cleanup functionality.
    */
   ~CRbDiagEventSkeleton()
   {
   };

   /**
    * Offer the service instance.
    * method is idempotent - could be called repeatedly.
    **/
   ara::core::Result<void> OfferService()
   {
      return CRbDiagEventSkeletonMock::GetDelegatee().OfferService();
   }

   /**
    * Stop Offering the service instance.
    * method is idempotent - could be called repeatedly.
    *
    * if service instance gets destroyed - it is expected that the middleware implementation
    * calls StopOfferService() internally.
    **/
   void StopOfferService()
   {
      return CRbDiagEventSkeletonMock::GetDelegatee().StopOfferService();
   }

   /*fields*/
   static fields::EventStatus           EventStatus;
   static fields::FaultDetectionCounter FaultDetectionCounter;
};

} // namespace skeleton

} // namespace event

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif
