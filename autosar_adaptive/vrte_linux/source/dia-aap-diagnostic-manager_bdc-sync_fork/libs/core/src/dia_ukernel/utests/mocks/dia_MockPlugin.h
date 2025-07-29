/*!
 * \file
 *
 * \brief      Mock for Plugin
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_PLUGIN_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_PLUGIN_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_Plugin.h>

namespace dia {

namespace ukernel {

class MockPlugin
   : public Plugin
{
public:
   MockPlugin( std::string f_Name )
      : Plugin( f_Name )
   {
   }

   MockPlugin()
      : Plugin( "MockPlugin" )
   {
   }

   //! class destructor
   virtual ~MockPlugin()
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( setupPlugin, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD0( shutdownPlugin, tDiaResult() );

   MOCK_METHOD0( install, tDiaResult() );
   MOCK_METHOD0( installPlugin, tDiaResult() );
   MOCK_METHOD0( deinstall, tDiaResult() );
   MOCK_METHOD0( deinstallPlugin, tDiaResult() );

   MOCK_METHOD0( activate, tDiaResult() );
   MOCK_METHOD0( activatePlugin, tDiaResult() );
   MOCK_METHOD0( deactivate, tDiaResult() );
   MOCK_METHOD0( deactivatePlugin, tDiaResult() );
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_PLUGIN_H_INCLUDED
