/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagcondition_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagCondition
 *
 */
#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_PROXY_H_INCLUDED

#include <ara/com/types.h>
#include <ara/com/ProxyField.hpp>
#include <com/Types.hpp>
#include <gmock/gmock.h>

using ::testing::_;
using InstanceSpecifier = std::string;

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace condition {

using EConditionState = enum class EConditionState:int32_t
{
   kConditionFalse = 0x00,
   kConditionTrue  = 0x01
};

namespace proxy {

namespace fields {

using M_conditionState = ara::com::ProxyField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::EConditionState>;

} // namespace fields

class CRbDiagConditionProxy
{
public:

   using HandleType = ::com::ServiceHandle;

   CRbDiagConditionProxy( const HandleType& )
   {
      if( nullptr != m_conditionProxyInstance )
      {
         EXPECT_CALL( ( *this ).m_conditionState, SetReceiveHandler( _ ) ).WillOnce( [this](std::function<void (void)> f_handler)
                              {
                                 ara::core::Result<void> result { m_conditionProxyInstance->m_conditionState.SetReceiveHandler( f_handler ) };

                                 if( result.HasValue() )
                                 {
                                    EXPECT_CALL( ( *this ).m_conditionState, Subscribe( _ ) ).WillOnce( [this](std::size_t f_size)
                                    {
                                       return m_conditionProxyInstance->m_conditionState.Subscribe( f_size );
                                    } );
                                 }

                                 return result;
                              } );
      }
   }

   // Default constructor to create the singleton object
   CRbDiagConditionProxy()
   {
   }

   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagConditionProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier instance ) );
   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagConditionProxy::HandleType> handler,
                                                                                    ara::com::InstanceIdentifier instance ) );

   fields::M_conditionState m_conditionState;

   static std::shared_ptr<CRbDiagConditionProxy> m_conditionProxyInstance;
};

} // namespace proxy

} // namespace condition

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_PROXY_H_INCLUDED
