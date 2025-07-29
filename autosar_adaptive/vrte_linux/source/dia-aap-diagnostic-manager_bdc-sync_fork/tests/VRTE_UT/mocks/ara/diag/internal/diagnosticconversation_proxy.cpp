/*!
 * \file    diagnosticconversation_proxy.cpp
 *
 * \class   DiagnosticConversationProxy
 *
 * \brief   This is a fake DiagnosticConversationProxy for testing purposes to be ara-com independent
 *
 * \ingroup  TODO: add
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "diagnosticconversation_proxy.h"

namespace ara {

namespace diag {

namespace internal {

namespace proxy {

ara::core::Result<ara::com::ServiceHandleContainer<DiagnosticConversationProxy::HandleType>> DiagnosticConversationProxy::FindService( ara::com::InstanceIdentifier id )
{
   return DiagnosticConversationProxyMock::GetDelegatee().FindService( id );
}

ara::core::Result<ara::com::FindServiceHandle> DiagnosticConversationProxy::StartFindService( ara::com::FindServiceHandler<DiagnosticConversationProxy::HandleType> f_serviceHandler,
                                                                                              ara::com::InstanceIdentifier                                          f_instanceIdentifier )
{
   return DiagnosticConversationProxyMock::GetDelegatee().StartFindService( f_serviceHandler, f_instanceIdentifier );
}

void DiagnosticConversationProxy::StopFindService( ara::com::FindServiceHandle f_findServiceHandle )
{
   return DiagnosticConversationProxyMock::GetDelegatee().StopFindService( f_findServiceHandle );
}

}

}

}

}
