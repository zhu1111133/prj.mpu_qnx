/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginProperties.h"
#include "dia_PropertyManager.h"
#include "dia_PropertyBagRAM.h"
#include "dia_PropertyBagFile.h"
#include "dia_PropertyBagFileSwitches.h"
#include <dia_ContextManager.h>
//#include <dia_defsProps.h>
#include <dia_MicroCore.h>
#include "dia_Factory.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

//-----------------------------------------------------------------------------

CorePluginProperties::CorePluginProperties()
   : ukernel::Object(),
     Plugin( "dia_coreplugin_props" )
{
}

//-----------------------------------------------------------------------------

CorePluginProperties::~CorePluginProperties()
{
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginProperties::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginProperties::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginProperties::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   auto const microCore_p = ukernel::getInstanceOfMicroCore();

   if( nullptr != microCore_p )
   {
      ukernel::Factory* factory_p { microCore_p->getFactory() };

      if( nullptr != factory_p )
      {
         auto factoryMethod = factory_p->getFactoryMethod( "makeProperties" );

         if( nullptr != factoryMethod )
         {
            std::vector<std::string> emptyVec;
            factoryMethod( emptyVec );
         }
         else
         {
            DIA_TR_INF( "factoryMethod for MakeProperties is nullptr. This is allowed for certain projects." );
         }
      }
      else
      {
         DIA_TR_ERR( "factory_p is nullptr" );

         return DIA_E_INVALID_POINTER;
      }
   }
   else
   {
      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Creating and Installing PropertyManager !!" );
   m_propMgr_p = getInstanceOfPropertyManager();

   if( nullptr == m_propMgr_p )
   {
      DIA_TR_ERR( "PropertyManager Creation Failed !!" );

      return DIA_FAILED;
   }

   m_propMgr_p->loadProperties( aCommonPropData );

   DIA_TR_LAMBDA_INF( "Creating and Installing PropertyBagRAM !!" );

   m_propMgr_p->addPropertyBag( new PropertyBagRAM );
   m_propMgr_p->addPropertyBag( new PropertyBagFile );
   m_propMgr_p->addPropertyBag( new PropertyBagFileSwitches );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginProperties::factoryMethodActivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with uid %u", getName(), f_uid );

   return DIA_SUCCESS;
}

} // namespace props

} // namespace dia
