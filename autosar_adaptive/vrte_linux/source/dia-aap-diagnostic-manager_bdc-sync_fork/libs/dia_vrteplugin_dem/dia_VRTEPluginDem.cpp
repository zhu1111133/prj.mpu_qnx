//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// project headers
#include "dia_VRTEPluginDem.h"
#include "dia_DemEventMemoryPersistenceModuleAraPer.h"

// 3rd library headers
#include <dia_InterfaceManager.h>
#include <dia_DemPersistenceManager.h>
#include <dia_ContextManager.h>

// C++ standard library headers
namespace dia {

VrtePluginDem::VrtePluginDem( void )
   : ukernel::Object(),
     Plugin( "VrtePluginDem" )
{
}

VrtePluginDem::~VrtePluginDem( void )
{
}

tDiaResult VrtePluginDem::setup( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginDem::shutdown( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginDem::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   DIA_TR_INF( "########################################################" );
   DIA_TR_INF( "# Create and register ARA::PER module" );
   DIA_TR_INF( "########################################################" );

   auto demEventMemoryPersistenceModule = std::make_unique<dem::DemEventMemoryPersistenceModuleAraPer>();

   dem::PersistenceManager::getInstance()->setDemEventMemoryPersistenceModule( std::move( demEventMemoryPersistenceModule ) );

   return DIA_SUCCESS;
}

} // namespace dia
