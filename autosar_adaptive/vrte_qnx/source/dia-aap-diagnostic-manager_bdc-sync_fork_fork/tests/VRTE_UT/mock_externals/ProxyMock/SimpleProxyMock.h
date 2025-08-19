/*
 * SimpleProxyMock.h
 *
 *  Created on: 11.06.2019
 *      Author: FEB6SI
 */

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_PROXYMOCK_SIMPLEPROXYMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_PROXYMOCK_SIMPLEPROXYMOCK_H_INCLUDED

#include <vector>
#include <cstring>
#include <ara/core/result.h>
#include <ara/com/types.h>
#include <com/Types.hpp>

namespace ara {

namespace com {

class SimpleProxy
{
public:
   using HandleType = ::com::ServiceHandle;

public:
   SimpleProxy()
      : instance( "1234" )
   {
   }

   SimpleProxy( const HandleType& f_handle )
      : instance( f_handle.GetInstanceId() )
   {
   }

   static bool glb_InvalidInstanceId;
   ara::com::SimpleProxy::HandleType& GetInstanceId();

   static ara::core::Result<std::vector<HandleType>> FindService( ara::com::InstanceIdentifier id );

   static std::vector<ara::com::SimpleProxy::HandleType> InstanceIds;
   virtual ~SimpleProxy()
   {
      InstanceIds.clear();
   };

private:
   ara::com::InstanceIdentifier instance;
};

}

}

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_PROXYMOCK_SIMPLEPROXYMOCK_H_INCLUDED
