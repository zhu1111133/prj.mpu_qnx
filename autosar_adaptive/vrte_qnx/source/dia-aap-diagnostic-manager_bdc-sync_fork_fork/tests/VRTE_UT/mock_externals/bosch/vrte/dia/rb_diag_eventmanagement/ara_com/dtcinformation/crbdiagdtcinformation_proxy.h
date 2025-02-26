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
 * \\file  crbdiagdtcinformation_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagDTCInformation
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_PROXY_H_INCLUDED

#include <utility>
#include <vector>
#include <future>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_common.h"
#include <ara/diag/diag_error_domain.h>
#include "ara/com/ProxyEvent.hpp"

#include <ProxyMock/SimpleProxyMock.h>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace proxy {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */
namespace events {

using M_dtcStatusChanged = ara::com::ProxyEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType>;

} // namespace events


class CRbDiagDTCInformationProxy
   : public ara::com::SimpleProxy
{
public:
   CRbDiagDTCInformationProxy()
   {
   };
   ~CRbDiagDTCInformationProxy() override = default;

   CRbDiagDTCInformationProxy( const HandleType& )
   {
   };

   // mock for com method
   MOCK_METHOD1( GetCurrentStatus, ara::core::Future<OutputGetCurrentStatus>( DTCType dtc ) );
   MOCK_METHOD( ara::core::Future<OutputClear>, Clear, ( DTCType f_dtcGroup ) );

   // mock for com event class
   events::M_dtcStatusChanged m_dtcStatusChanged;
};

} // namespace proxy

} // namespace dtcinformation

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_DTCINFORMATION_CRBDIAGDTCINFORMATION_PROXY_H_INCLUDED
