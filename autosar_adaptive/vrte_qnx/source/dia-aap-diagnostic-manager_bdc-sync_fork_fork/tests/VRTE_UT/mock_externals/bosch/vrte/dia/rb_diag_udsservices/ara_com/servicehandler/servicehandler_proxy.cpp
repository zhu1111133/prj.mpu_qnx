//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "servicehandler_proxy.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace servicehandler {

namespace proxy {

ServiceHandlerProxy::HandleType& ServiceHandlerProxy::GetInstanceId()
{
   return ServiceHandlerProxyMock::GetDelegatee().GetInstanceId();
}

ara::core::Result<std::vector<ServiceHandlerProxy::HandleType>> ServiceHandlerProxy::FindService( ara::core::InstanceSpecifier specifier )
{
   return ServiceHandlerProxyMock::GetDelegatee().FindService( specifier );
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> ServiceHandlerProxy::process( ara_diag_instance_specifier_t instanceSpecifier, uint32_t requestId, request_type_t requestType, request_data_t requestData, meta_info_t metaInfo )
{
   ServiceHandlerProxyMock::GetDelegatee().m_metaInfo = metaInfo;

   return ServiceHandlerProxyMock::GetDelegatee().process( instanceSpecifier, requestId, requestType, requestData, metaInfo );
}

void ServiceHandlerProxy::cancel( ara_diag_instance_specifier_t instanceSpecifier, uint32_t requestId )
{
   return ServiceHandlerProxyMock::GetDelegatee().cancel( instanceSpecifier, requestId );
}

} // namespace proxy

} // namespace servicehandler

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
