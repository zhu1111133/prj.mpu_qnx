//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_PROXY_H_INCLUDED

#include <ara/core/future.h>
#include <gmock/gmock.h>
#include <mock_delegatee.h>
#include <com/Types.hpp>
#include "impl_type_udsservicerequesttype.h"
#include "impl_type_udsnegativeresponsecode.h"
#include "impl_type_metainfotype.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

using HandleType         = ::com::ServiceHandle;
using OutputprocessReset = struct OutputprocessReset
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode response_code;
};
using MetaInfoType          = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType;
using UdsServiceRequestType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;

namespace proxy {

class EcuResetHandlerProxyMock
   : public MockDelegatee<EcuResetHandlerProxyMock>
{
public:

   static inline const char* GetMockName()
   {
      return "EcuResetHandlerProxyMock";
   }

   static EcuResetHandlerProxyMock& GetDelegatee()
   {
      return MockDelegatee<EcuResetHandlerProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( void, constructor, ( const HandleType& handle ) );
   MOCK_METHOD( ( ara::core::Future<OutputprocessReset, ara::core::ErrorCode> ), processReset, ( uint32_t request_id, UdsServiceRequestType request_type, uint8_t reset_type, MetaInfoType meta_info ) );
   MOCK_METHOD( void, cancelReset, ( uint32_t request_id ) );
};

class EcuResetHandlerProxy
{
public:
   EcuResetHandlerProxy( const HandleType& handle )
   {
      //call EcuResetHandlerProxyMock via getdelegatee the constructor method
      EcuResetHandlerProxyMock::GetDelegatee().constructor( handle );
   }

   ara::core::Future<OutputprocessReset, ara::core::ErrorCode> processReset( uint32_t request_id, UdsServiceRequestType request_type, uint8_t reset_type, MetaInfoType meta_info )
   {
      return EcuResetHandlerProxyMock::GetDelegatee().processReset( request_id, request_type, reset_type, std::move( meta_info ) );
   }

   void cancelReset( uint32_t request_id )
   {
      return EcuResetHandlerProxyMock::GetDelegatee().cancelReset( request_id );
   }
};

} //namespace proxy

} // namespace servicehandler

} //namespace ara_com

} //namespace rb_diag_udsservices

} //namespace dia

} //namespace vrte

} //namespace bosch
#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_ECURESETHANDLER_PROXY_H_INCLUDED
