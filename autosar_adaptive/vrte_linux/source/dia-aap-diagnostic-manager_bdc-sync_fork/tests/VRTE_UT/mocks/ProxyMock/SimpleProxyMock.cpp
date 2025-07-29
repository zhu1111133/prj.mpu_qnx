/*
 * SimpleProxyMock.cpp
 *
 *  Created on: 11.06.2019
 *      Author: FEB6SI
 */


#include "SimpleProxyMock.h"


namespace ara {

namespace com {

std::vector<ara::com::SimpleProxy::HandleType> ara::com::SimpleProxy::InstanceIds;

//! Returns only if Instance Identifier = 100
ara::core::Result<std::vector<ara::com::SimpleProxy::HandleType>> ara::com::SimpleProxy::FindService( ara::com::InstanceIdentifier id )
{
   if( id.ToString() == "100" )
   {
      InstanceIdentifier l_instance( "100" );
      HandleType         h_instance( l_instance );
      InstanceIds.push_back( h_instance );
   }

   return InstanceIds;
}

ara::com::SimpleProxy::HandleType& ara::com::SimpleProxy::GetInstanceId()
{
   return SimpleProxy::InstanceIds[0];
}

}

}
