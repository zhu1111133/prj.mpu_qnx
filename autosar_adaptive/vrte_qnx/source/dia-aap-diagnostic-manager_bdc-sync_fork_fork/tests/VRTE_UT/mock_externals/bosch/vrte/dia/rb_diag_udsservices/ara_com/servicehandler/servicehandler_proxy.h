//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_PROXY_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>

#include <ara/core/instance_specifier.h>
#include <ara/core/string_view.h>
#include "ara/core/result.h"
#include <ara/com/types.h>

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_common.h"
#include "gmock/gmock.h"
#include "mock_delegatee.h"
#include <ara/core/exception.h>

class ComErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr ComErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "ComErrorDomain";
   }

   const char* Message( ara::core::ErrorDomain::CodeType ) const noexcept override
   {
      return "error";
   }

   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<ara::core::Exception>( errorCode );
   }
};

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace proxy {

class ServiceHandlerProxyMock;

class ServiceHandlerProxy
{
public:
   class HandleType
   {
public:
      HandleType( ara::com::InstanceIdentifier& f_instance )
      {
         m_instance = f_instance;
      }

      inline bool operator==( const HandleType& other ) const
      {
         if( m_instance == other.GetInstanceId() )
         {
            return true;
         }
         else
         {
            return false;
         }
      };

      const ara::com::InstanceIdentifier& GetInstanceId() const
      {
         return m_instance;
      };

      ara::com::InstanceIdentifier m_instance;
   };

   ServiceHandlerProxy()
   {
   }

   ServiceHandlerProxy( const HandleType& )
   {
   }

   ServiceHandlerProxy::HandleType& GetInstanceId();
   static ara::core::Result<std::vector<ServiceHandlerProxy::HandleType>> FindService( ara::core::InstanceSpecifier specifier );
   void cancel( ara_diag_instance_specifier_t instanceSpecifier, uint32_t requestId );
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> process( ara_diag_instance_specifier_t instanceSpecifier, uint32_t requestId, request_type_t requestType, request_data_t requestData, meta_info_t metaInfo );
};

class ServiceHandlerProxyMock
   : public MockDelegatee<ServiceHandlerProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ServiceHandlerProxyMock";
   }

   static ServiceHandlerProxyMock& GetDelegatee()
   {
      return MockDelegatee<ServiceHandlerProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<std::vector<ServiceHandlerProxy::HandleType>>, FindService, ( ara::core::InstanceSpecifier specifier ) );
   MOCK_METHOD( ServiceHandlerProxy::HandleType&, GetInstanceId, ( ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess>, process, ( ara_diag_instance_specifier_t, uint32_t, request_type_t, request_data_t, meta_info_t ) );
   MOCK_METHOD( void, cancel, ( ara_diag_instance_specifier_t, uint32_t ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType m_metaInfo;
};

} // namespace proxy

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_SERVICEHANDLER_SERVICEHANDLER_PROXY_H_INCLUDED
