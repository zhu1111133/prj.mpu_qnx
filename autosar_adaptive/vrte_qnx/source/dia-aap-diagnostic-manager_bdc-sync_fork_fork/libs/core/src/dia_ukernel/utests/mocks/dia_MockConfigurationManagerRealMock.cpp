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
// Project includes
#include <dia_MockConfigurationManagerRealMock.h>
#include <dia_MockConfigurationManager.h>

// 3rd party includes
// -

namespace dia {

namespace ukernel {

MockConfigurationManagerRealMock* MockConfigurationManagerRealMock::s_mockConfigurationManager_p { nullptr };

// mocks for global functions under ConfigurationManager
ConfigurationManager* UTgetInstanceOfConfigurationManagerRealMock()
{
   if( nullptr == MockConfigurationManagerRealMock::s_mockConfigurationManager_p )
   {
      DIA_TR_ERR( "s_mockConfigurationManager_p is nullptr" );

      return nullptr;
   }

   return MockConfigurationManagerRealMock::s_mockConfigurationManager_p->mock_getInstanceOfConfigurationManager();
}

void UTreleaseInstanceOfConfigurationManagerRealMock()
{
   if( nullptr == MockConfigurationManagerRealMock::s_mockConfigurationManager_p )
   {
      DIA_TR_ERR( "s_mockConfigurationManager_p is nullptr" );

      return;
   }

   return MockConfigurationManagerRealMock::s_mockConfigurationManager_p->mock_releaseInstanceOfConfigurationManager();
}

} // ukernel

} // dia
