/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// Project headers
#include "dia_MockMicroCoreRealMock.h"

namespace dia {

namespace ukernel {

MockMicroCore* MockMicroCore::s_mockMicroCore_p { nullptr };

MicroCore* UTgetInstanceOfMicroCoreRealMock()
{
   if( nullptr == MockMicroCore::s_mockMicroCore_p )
   {
      DIA_TR_ERR( "mockMicroCore_p is nullptr" );

      return nullptr;
   }

   return MockMicroCore::s_mockMicroCore_p->getInstanceOfMicroCore();
}

MicroCore* UTcreateInstanceOfMicroCoreRealMock( Factory& f_Factory )
{
   if( nullptr == MockMicroCore::s_mockMicroCore_p )
   {
      DIA_TR_ERR( "mockMicroCore_p is nullptr" );

      return nullptr;
   }

   return MockMicroCore::s_mockMicroCore_p->createInstanceOfMicroCore( f_Factory );
}

void UTreleaseInstanceOfMicroCoreRealMock()
{
   if( nullptr == MockMicroCore::s_mockMicroCore_p )
   {
      DIA_TR_ERR( "mockMicroCore_p is nullptr" );

      return;
   }
   MockMicroCore::s_mockMicroCore_p->releaseInstanceOfMicroCore();
}

} // namespace ukernel

} // namespace dia
