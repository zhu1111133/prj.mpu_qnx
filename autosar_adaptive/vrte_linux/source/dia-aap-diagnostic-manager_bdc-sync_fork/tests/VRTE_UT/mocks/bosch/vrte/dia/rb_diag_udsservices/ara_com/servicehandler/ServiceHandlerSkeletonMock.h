//! @copyright 2022-2023 ETAS GmbH. All rights reserved.

#ifndef SERVICE_SERVICEHANDLER_SKELETON_MOCK_H_INCLUDED
#define SERVICE_SERVICEHANDLER_SKELETON_MOCK_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <mock_delegatee.h>
#include <ara/core/result.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace skeleton {

// forward declaration
class ServiceHandlerSkeleton;

class ServiceHandlerSkeletonMock
   : public MockDelegatee<ServiceHandlerSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ServiceHandlerSkeletonMock";
   }

   static ServiceHandlerSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<ServiceHandlerSkeletonMock>::GetDelegatee();
   }

   // This method gets the this pointer to the ServiceHandlerSkeleton object. This can be stored to later call the process() function of the ServiceHandlerSkeleton object.
   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ServiceHandlerSkeleton* ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
};

} // namespace skeleton

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif // SERVICE_SERVICEHANDLER_SKELETON_MOCK_H_INCLUDED
