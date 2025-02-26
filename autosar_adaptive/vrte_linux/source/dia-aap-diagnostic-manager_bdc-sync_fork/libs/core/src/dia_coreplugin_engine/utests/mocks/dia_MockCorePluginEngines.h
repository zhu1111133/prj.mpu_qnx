/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_DEM_MOCKCOREPLUGINENGINES_H_INCLUDED
#define DIA_DEM_MOCKCOREPLUGINENGINES_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>
#include "dia_CorePluginEngines.h"

namespace dia {

namespace engine {

class MockCorePluginEngines
   : public CorePluginEngines
{
public:
   MockCorePluginEngines()
   {
   }

   ~MockCorePluginEngines() override
   {
   }

//   virtual tDiaResult setup ( void );
//   virtual tDiaResult shutdown ( void );
//
//   virtual tDiaResult install ( void );
//   virtual tDiaResult deinstall ( void );
//
//   virtual tDiaResult activate ( void );
//   virtual tDiaResult deactivate ( void );

   // void mock_setEngine ( Engine* pEngine ) { m_pEngine = pEngine; }
};

}

}
#endif // DIA_DEM_MOCKCOREPLUGINENGINES_H_INCLUDED
