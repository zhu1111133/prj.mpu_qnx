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
 * \\file  crbdiagcondition_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagCondition
 *
 */
#ifndef BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_PROXY_INCLUDED
#define BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CONDITION_CRBDIAGCONDITION_PROXY_INCLUDED


#include <utility>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/com/types.h>
#include <com/Types.hpp>
#include <ara/core/result.h>
#include <ara/com/ProxyField.hpp>
#include "mock_delegatee.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace condition {

enum class EConditionState : std::uint8_t
{
   kConditionFalse = 0x00,  ///< condition is set to false
   kConditionTrue  = 0x01,  ///< condition is set to true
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
   }

   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagConditionProxy::HandleType> ) );
   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagConditionProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle ) );

   /* Fields */
   fields::M_conditionState m_conditionState {};
};

} // namespace proxy

} // namespace condition

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
