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
#include <vector>
#include <future>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_common.h"
#include <ara/diag/diag_error_domain.h>
#include <ara/com/ProxyField.hpp>
#include "bosch/vrte/dia/rb_diag_common/StringHasher.h"

#include <SimpleProxyMock.h>

using ::testing::_;

using namespace bosch::vrte::dia::rb_diag_common;

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace operationcycle {

namespace proxy {

/**
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called fields.
 */
namespace fields {

using M_state = ara::com::ProxyField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType>;

} // namespace fields

class CRbDiagOperationCycleProxy
   : public ara::com::SimpleProxy
{
public:
   CRbDiagOperationCycleProxy( const HandleType& )
   {
      if( nullptr != m_proxyInstance )
      {
         EXPECT_CALL( ( *this ).m_state, Subscribe( _ ) ).WillRepeatedly( [this](std::size_t f_size)
                              {
                                 return m_proxyInstance->m_state.Subscribe( f_size );
                              } );
         EXPECT_CALL( ( *this ).m_state, SetReceiveHandler( _ ) ).WillRepeatedly( [this](std::function<void (void)> f_handler)
                              {
                                 return m_proxyInstance->m_state.SetReceiveHandler( f_handler );
                              } );
      }
   }

   // Default constructor to create the singleton object
   CRbDiagOperationCycleProxy()
   {
   }

   /*fields*/
   fields::M_state m_state;

   // This instance is used to register expect calls. Calls on the object created in subscribe phase will be delegated to this object
   static std::shared_ptr<CRbDiagOperationCycleProxy> m_proxyInstance;
};

} // namespace proxy

} // namespace operationcycle

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
