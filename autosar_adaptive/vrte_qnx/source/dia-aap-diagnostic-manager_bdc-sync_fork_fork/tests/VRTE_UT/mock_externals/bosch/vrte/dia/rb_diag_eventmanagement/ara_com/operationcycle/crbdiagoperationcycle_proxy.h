//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_PROXY_H_INCLUDED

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

#include <ProxyMock/SimpleProxyMock.h>

using ::testing::_;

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


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_OPERATIONCYCLE_CRBDIAGOPERATIONCYCLE_PROXY_H_INCLUDED
