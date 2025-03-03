/// @file crbdiagdtcinformation_proxy.cpp
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_proxy.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace proxy {

ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagDTCInformationProxy::HandleType>> CRbDiagDTCInformationProxy::FindService(
   ara::com::InstanceIdentifier id )
{
   return CRbDiagDTCInformationProxyMock::GetDelegatee().FindService( id );
}

ara::core::Result<ara::com::FindServiceHandle> CRbDiagDTCInformationProxy::StartFindService(
   ara::com::FindServiceHandler<CRbDiagDTCInformationProxy::HandleType> handle )
{
   return CRbDiagDTCInformationProxyMock::GetDelegatee().StartFindService( handle );
}

void CRbDiagDTCInformationProxy::StopFindService(
   ara::com::FindServiceHandle handle )
{
   return CRbDiagDTCInformationProxyMock::GetDelegatee().StopFindService( handle );
}

ara::core::Future<OutputGetCurrentStatus> CRbDiagDTCInformationProxy::GetCurrentStatus( DTCType f_type )
{
   return CRbDiagDTCInformationProxyMock::GetDelegatee().GetCurrentStatus( f_type );
}

ara::core::Future<OutputClear> CRbDiagDTCInformationProxy::Clear( DTCType f_dtcGroup )
{
   return CRbDiagDTCInformationProxyMock::GetDelegatee().Clear( f_dtcGroup );
}

} // namespace proxy

} // namespace dtcinformation

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
