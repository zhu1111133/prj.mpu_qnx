/// @file crbdiagevent_proxy.cpp
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent_proxy.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace event {

namespace proxy {

ara::core::Result<ara::com::FindServiceHandle> CRbDiagEventProxy::StartFindService(
   ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> handle )
{
   return CRbDiagEventProxyMock::GetDelegatee().StartFindService( handle );
}

void CRbDiagEventProxy::StopFindService(
   ara::com::FindServiceHandle handle )
{
   return CRbDiagEventProxyMock::GetDelegatee().StopFindService( handle );
}

ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagEventProxy::HandleType>> CRbDiagEventProxy::FindService(
   ara::com::InstanceIdentifier id )
{
   return CRbDiagEventProxyMock::GetDelegatee().FindService( id );
}

} // namespace proxy

} // namespace event

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
