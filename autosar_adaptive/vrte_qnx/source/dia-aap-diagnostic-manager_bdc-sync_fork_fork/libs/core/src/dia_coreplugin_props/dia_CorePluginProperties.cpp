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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

CorePluginProperties::CorePluginProperties( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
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

tDiaResult CorePluginProperties::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   auto const microCore_p = ukernel::getInstanceOfMicroCore();

   if( nullptr != microCore_p )
   {
      ukernel::Factory& factory { microCore_p->getFactoryRef() };

      auto factoryMethod = factory.getFactoryMethod( "makeProperties" );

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

tDiaResult CorePluginProperties::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   return DIA_SUCCESS;
}

} // namespace props

} // namespace dia
