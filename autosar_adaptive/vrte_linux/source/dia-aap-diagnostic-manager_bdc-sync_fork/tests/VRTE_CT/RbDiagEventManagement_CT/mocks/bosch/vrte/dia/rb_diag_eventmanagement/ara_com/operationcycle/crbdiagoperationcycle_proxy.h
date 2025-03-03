/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagoperationcycle_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagOperationCycle
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_CRBDIAGOPERATIONCYCLE_PROXY_H_INCLUDED
#define SERVICE_CRBDIAGOPERATIONCYCLE_PROXY_H_INCLUDED

#include <utility>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/com/ProxyField.hpp>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <com/Types.hpp>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"

using ::testing::_;

using namespace bosch::vrte::dia::rb_diag_common;

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace operationcycle {

using OperationCycleStateKeyType = enum class OperationCycleStateKeyType:uint8_t
{
   kStart = 0x00U,
   kEnd   = 0x01U
};

namespace proxy {

/**
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called fields.
 */
namespace fields {

using M_state = ara::com::ProxyField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType>;

} // namespace fields

class CRbDiagOperationCycleProxy
{
public:

   /**
    * @brief The Proxy's HandleType.
    */
   using HandleType = ::com::ServiceHandle;

   // Default constructor to create the singleton object
   CRbDiagOperationCycleProxy()
   {
   }

   CRbDiagOperationCycleProxy( const HandleType& f_handle )
      : instance( f_handle.GetInstanceId() )
   {
   }

   static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService( ara::com::InstanceIdentifier );
   static ara::core::Result<ara::com::FindServiceHandle> StartFindService( ara::com::FindServiceHandler<CRbDiagOperationCycleProxy::HandleType> );

   static void StopFindService( ara::com::FindServiceHandle );

   /*fields*/
   static fields::M_state       m_state;
   ara::com::InstanceIdentifier instance;
};

class CRbDiagOperationCycleProxyMock
   : public MockDelegatee<CRbDiagOperationCycleProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagOperationCycleProxyMock";
   }

   static CRbDiagOperationCycleProxyMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagOperationCycleProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagOperationCycleProxy::HandleType> ) );
   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagOperationCycleProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle ) );
};

} // namespace proxy

} // namespace operationcycle

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
