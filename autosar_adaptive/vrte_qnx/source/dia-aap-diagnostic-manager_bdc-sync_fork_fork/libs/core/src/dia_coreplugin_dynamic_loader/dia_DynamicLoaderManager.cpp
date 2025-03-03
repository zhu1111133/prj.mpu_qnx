/*!
 * \file
 *
 * \brief      Dynamic Loader Manager
 *
 * \details    Manager will handle dynamic loading of Plugins
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_DynamicLoaderManager.h"
#include "dia_DynamicLoaderModule.h"

#include <dia_FileDir.h>
#include <dia_MicroCore.h>
#include <dia_InterfaceManager.h>

#include <unistd.h>
#include <cstring>
#include <memory>
#include <algorithm>

namespace dia {

namespace dynamic_loader {

constexpr uint16_t MAX_BUFFER_SIZE { 1024U };

// implementation of the singleton methods
DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( DynamicLoaderManager )

t_DynamicLoaderManagerFP g_getInstanceOfDynamicLoaderManagerFP { DynamicLoaderManager::getInstance };
t_voidFP g_releaseInstanceOfDynamicLoaderManagerFP { DynamicLoaderManager::deleteInstance };

void setDynamicLoaderManagerFunctionPointers( t_DynamicLoaderManagerFP getInstanceOfDynamicLoaderManager,
                                              t_voidFP                 releaseInstanceOfDynamicLoaderManager )
{
   g_getInstanceOfDynamicLoaderManagerFP     = getInstanceOfDynamicLoaderManager;
   g_releaseInstanceOfDynamicLoaderManagerFP = releaseInstanceOfDynamicLoaderManager;
}

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderManager* getInstanceOfDynamicLoaderManager()
{
   DIA_TR_SCOPE();

   return g_getInstanceOfDynamicLoaderManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfDynamicLoaderManager()
{
   DIA_TR_SCOPE();
   g_releaseInstanceOfDynamicLoaderManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderManager::DynamicLoaderManager()
   : ukernel::Object(),
     Manager<ukernel::Plugin, UID>( "dia::dynamic_loader::DynamicLoaderManager" ),
     dynamic_loader::IDynamicLoaderManager()
{
   DIA_TR_SCOPE();
   DynamicLoaderManager::setup();
}

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderManager::~DynamicLoaderManager() noexcept
{
   m_pluginRep.clear();
   this->tearDown();
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult DynamicLoaderManager::setup()
{
   DIA_TR_SCOPE();

   // get instance of our PluginManager (to ensure the Manager exists)
   m_pPluginManager = ukernel::getInstanceOfPluginManager();

   if( nullptr == m_pPluginManager )
   {
      DIA_TR_WRN( "Unable to retrieve pointer to PluginManager." );

      return DIA_FAILED;
   }

   tDiaResult const result { ukernel::setInterface<IDynamicLoaderManager>( this ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_WRN( "setInterface failed (retcode = 0x%0x).", result );
   }

   return result;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult DynamicLoaderManager::tearDown()
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterface<IDynamicLoaderManager>( this );

   return DIA_SUCCESS;
}

std::shared_ptr<DynamicLoaderModule> DynamicLoaderManager::makeDynamicLoaderModule( std::string const& f_Name )
{
   return std::make_shared<DynamicLoaderModule>( f_Name );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult DynamicLoaderManager::scanFolderForModulesAndInstall( std::string const& f_folderName )
{
   DIA_TR_SCOPE();

   tDiaResult const retCode { scanFolderForModules( f_folderName ) };

   DIA_TR_INF( "Loaded Modules: %u", m_spModuleRepLoaded.size() );

   if( DIA_SUCCESS == retCode )
   {
      // get instance of our ukernel to send an Event to the Queue
      ukernel::MicroCore* pKernel { ukernel::getInstanceOfMicroCore() };

      // create Functor from Type dia_uCoreFSM::evLoadPlugins for uCore
      auto pFunctor = std::make_shared<ukernel::FunctorTwoArgsNoReturnValue<ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
         pKernel, &ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evLoadPlugins, nullptr );
      // create Event Event EV_UCORE_FSM_EVENT for uCore with Functor
      auto pEvent = std::make_shared<ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );
      // post Event to uCore
      (void) pKernel->postEvent( pEvent );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! TODO use C++17 if we can
//! \Note: use of POSIX calls
tDiaResult DynamicLoaderManager::scanFolderForModules( std::string const& f_folderName )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   DIA_TR_INF( "Clearing Module Repo before loading new ones ... " );
   m_spModuleRepLoaded.clear();
   DIA_TR_INF( "done " );

   ukernel::FileDir dir( f_folderName );

   if( !dir.doesExist() )
   {
      DIA_TR_WRN( "The folder which shall be scanned for Plugins does not exists: %s", f_folderName );

      return DIA_E_FILE_DOES_NOT_EXIST;
   }

   std::string const cmdString { "ls " + f_folderName + "/*.so" }; // command used to retrieve the list of shared libraries in the given folder
   FILE*             cmdPipe { ukernel::popen( cmdString.c_str(), "r" ) };

   if( nullptr == cmdPipe )
   {
      ukernel::perror( "popen" );
      DIA_TR_ERR( "popen failed." );

      return DIA_E_FILE_OPEN_FAILED;
   }

   char buffer[MAX_BUFFER_SIZE] {};
   char libName[MAX_BUFFER_SIZE] {};

   DIA_TR_INF( "Scanning folder '%s'", f_folderName.c_str() );

   bool isNotDone { true };

   while( isNotDone && ukernel::fgets( buffer, MAX_BUFFER_SIZE, cmdPipe ) )
   {
      // trim off the whitespace
      char* whitespace { ukernel::strpbrk( buffer, " \t\n" ) };

      if( whitespace )
      {
         *whitespace = '\0';
      }
      // append "$f_folderName/" to the front of the library name
      (void) ::sprintf( libName, "%s", buffer );

      std::string fullLibName( libName );
      size_t      found { fullLibName.find_last_of( "/\\" ) };
      std::string strippedLibName( fullLibName.substr( found + 1 ) ); /*substr(0, fullLibName.find_last_of("\\/")));*/
      DIA_TR_INF( "  + Found library '%s'", strippedLibName.c_str() );

      auto spModule = makeDynamicLoaderModule( strippedLibName );

      // add module to class repo and open this module (dlopen)
      if( nullptr != spModule )
      {
         m_spModuleRep.push_back( spModule );

         retCode = spModule->open( f_folderName.c_str() );

         if( retCode != DIA_SUCCESS )
         {
            DIA_TR_ERR( "FAILED TO LOAD SYMBOLS FROM %s", std::string( libName ) );
            retCode   = DIA_E_DYNLOAD_OPEN_FAILED;
            isNotDone = false;
         }
         else
         {
            m_spModuleRepLoaded.push_back( spModule );
         }
      }
      else
      {
         DIA_TR_WRN( "spModule is a nullptr." );
         retCode = DIA_E_MEMALLOC_FAILED;
      }
   }

   if( -1 == ukernel::pclose( cmdPipe ) )
   {
      DIA_TR_ERR( "pclose error" );
      retCode = DIA_E_FILE_CLOSE_FAILED;
   }

   return retCode;
}

} // namespace dynamic_loader

} // namespace dia
