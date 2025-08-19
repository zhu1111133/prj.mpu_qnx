/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockPropertyManager.h"

#include <dia_defsProps.h>
#include <dia_PropertyManager.h>
#include <dia_PropertyBag.h>
#include <dia_PropertyBagRAM.h>
#include <dia_PropertyBagFileSwitches.h>

#include <limits.h>

namespace dia {

namespace props {

//#############################################################################
//#
//# Detailed descriptions of common properties
//#
//#############################################################################

const PropertyInfo
   aUTPropData[] =
{
   //property key                      //prop type         //statMask            //size  //prop. location
   { DIA_PROP_UT_RAM_U32, DIA_PROP_TYPE_U32, SM_NO_STATUS_MASK, 4, DIA_C_UID_PROPBAG_RAM, { 0x25, 0x05, 0x19, 0x66 } },
};

const uint16_t gCountKdsKeys  = 8U;
const uint16_t gCountPropties = 20U;

bool MockPropertyManager::useDefaultSetup = true;

//-----------------------------------------------------------------------------

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( MockPropertyManager )

PropertyManager* UTgetInstanceOfPropertyManager()
{
   return MockPropertyManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfPropertyManager()
{
   MockPropertyManager::deleteInstance();
}

//-----------------------------------------------------------------------------

MockPropertyManager::MockPropertyManager()
{
}

//-----------------------------------------------------------------------------

MockPropertyManager::~MockPropertyManager()
{
}

//-----------------------------------------------------------------------------

tDiaResult MockPropertyManager::setup()
{
   tDiaResult res { DIA_SUCCESS };

   if( useDefaultSetup )
   {
      addPropertyBag( new PropertyBagRAM );

      //! creation of ConfigManager was successful so we can load the common properties now
      if( loadProperties( aUTPropData, static_cast<uint16_t>( sizeof( aUTPropData ) / sizeof( PropertyInfo ) ) ) != DIA_SUCCESS )
      {
         res = DIA_FAILED;
      }
   }

   return res;
}

//-----------------------------------------------------------------------------

tDiaResult MockPropertyManager::tearDown()
{
   tDiaResult res { DIA_SUCCESS };

   if( useDefaultSetup )
   {
      res = PropertyManager::tearDown();
   }

   return res;
}

//-----------------------------------------------------------------------------

std::map<UID, std::set<PropertyNotifier*>>&MockPropertyManager::getPropertyNotifierRepository()
{
   return m_NotifierRepository;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
