/// @file crbdiagoperationcycle_proxy.cpp
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace operationcycle {

namespace proxy {

ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagOperationCycleProxy::HandleType>> CRbDiagOperationCycleProxy::FindService(
   ara::com::InstanceIdentifier id )
{
   return CRbDiagOperationCycleProxyMock::GetDelegatee().FindService( id );
}

ara::core::Result<ara::com::FindServiceHandle> CRbDiagOperationCycleProxy::StartFindService(
   ara::com::FindServiceHandler<CRbDiagOperationCycleProxy::HandleType> handle )
{
   return CRbDiagOperationCycleProxyMock::GetDelegatee().StartFindService( handle );
}

void CRbDiagOperationCycleProxy::StopFindService(
   ara::com::FindServiceHandle handle )
{
   return CRbDiagOperationCycleProxyMock::GetDelegatee().StopFindService( handle );
}

} // namespace proxy

} // namespace operationcycle

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
