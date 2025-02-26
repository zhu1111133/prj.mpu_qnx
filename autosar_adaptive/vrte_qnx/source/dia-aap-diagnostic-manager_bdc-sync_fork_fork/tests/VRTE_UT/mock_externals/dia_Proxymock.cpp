#include <ProxyMock/SimpleProxyMock.h>

namespace ara {

namespace com {

bool ara::com::SimpleProxy::glb_InvalidInstanceId = false;

std::vector<ara::com::SimpleProxy::HandleType> ara::com::SimpleProxy::InstanceIds;
// Currently we cannot take SimpleProxyMock.cpp implementation due to limitation of Instance Ids
//! Returns for all instance ids
ara::core::Result<std::vector<ara::com::SimpleProxy::HandleType>> ara::com::SimpleProxy::FindService( ara::com::InstanceIdentifier id )
{
   std::vector<ara::com::SimpleProxy::HandleType> instIdVec;

   if( ara::com::SimpleProxy::glb_InvalidInstanceId == false )
   {
      HandleType l_handle( id );
      instIdVec.push_back( l_handle );
   }

   return ara::core::Result<std::vector<ara::com::SimpleProxy::HandleType>>( instIdVec );
}

ara::com::SimpleProxy::HandleType& ara::com::SimpleProxy::GetInstanceId()
{
   return SimpleProxy::InstanceIds[0];
}

}

}
