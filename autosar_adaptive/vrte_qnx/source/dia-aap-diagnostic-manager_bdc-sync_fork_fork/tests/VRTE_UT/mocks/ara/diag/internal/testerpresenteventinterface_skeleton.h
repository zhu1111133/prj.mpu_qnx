#ifndef LIBS_DIA_VRTEPLUGIN_DIA_TESTERPRESENTEVENTINTERFACESKELETON
#define LIBS_DIA_VRTEPLUGIN_DIA_TESTERPRESENTEVENTINTERFACESKELETON

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>

#include <ara/core/result.h>
#include <ara/com/types.h>

namespace ara {

namespace diag {

namespace internal {

using TesterPresentType = struct TesterPresentType
{
   bool isFunctional;
};

namespace skeleton {

class TesterPresentEventInterfaceSkeletonMock
   : public MockDelegatee<TesterPresentEventInterfaceSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "TesterPresentEventInterfaceSkeletonMock";
   }

   static TesterPresentEventInterfaceSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<TesterPresentEventInterfaceSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
   MOCK_METHOD( ara::core::Result<void>, Send, ( TesterPresentType ) );
};


namespace events {

class TesterPresentEvent
{
public:
   TesterPresentEvent()
   {
   }

   ~TesterPresentEvent()
   {
   }

   ara::core::Result<void> Send( TesterPresentType f_val )
   {
      return TesterPresentEventInterfaceSkeletonMock::GetDelegatee().Send( f_val );
   }
};

} // namespace events


class TesterPresentEventInterfaceSkeleton
{
public:

   TesterPresentEventInterfaceSkeleton( ara::core::String instanceID ){ (void)instanceID; }

   ~TesterPresentEventInterfaceSkeleton(){}

   ara::core::Result<void> OfferService()
   {
      return TesterPresentEventInterfaceSkeletonMock::GetDelegatee().OfferService();
   }

   void StopOfferService()
   {
      TesterPresentEventInterfaceSkeletonMock::GetDelegatee().StopOfferService();
   }

   events::TesterPresentEvent TesterPresentEvent;
};

} // namespace skeleton

} // namespace internal

} // namespace diag

} // namespace ara

#endif /* LIBS_DIA_VRTEPLUGIN_DIA_TESTERPRESENTEVENTINTERFACESKELETON */
