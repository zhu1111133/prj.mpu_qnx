/*!
 * \file
 *
 * \brief      Mock for PersistenceManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_DemPersistenceManager.h"
#include "dia_IDemPersistentObject.h"


namespace dia {

namespace dem {

DIA_IMPL_SINGLETON( PersistenceManager )


PersistenceManager::PersistenceManager( void )
{
}

PersistenceManager::~PersistenceManager( void )
{
}

tDiaResult PersistenceManager::load( std::shared_ptr<IPersistentObject> const pObject, std::string const& config )
{
   DIA_TR_SCOPE();

   if( nullptr == pObject )
   {
      DIA_TR_WRN( "pObject is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( nullptr == m_EventMemoryPersistenceModule )
   {
      DIA_TR_WRN( "m_EventMemoryPersistenceModule is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   // gather data to deduce size of file
   std::vector<uint8_t> db;

   pObject->save( db );

   tDiaResult retCode = m_EventMemoryPersistenceModule->restoreEventMemory( db, config );

   // do operations using IDemEventMemoryPersistenceModule
   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "%d bytes read from file!", db.size() );
      // load the data read into objects
      pObject->load( db, db.begin() );
   }
   else
   {
      DIA_TR_INF( "Restore of event memory failed!" );
   }

   return retCode;
}

tDiaResult PersistenceManager::save( std::vector<uint8_t> const& f_Db, std::string const& f_Config )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = saveErrorMemory( f_Db, f_Config, eSaveMode_FFS );

   return retCode;
}

tDiaResult PersistenceManager::save( std::shared_ptr<IPersistentObject> const pObject, const std::string& config, bool forceMode )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( nullptr == pObject )
   {
      DIA_TR_WRN( "pObject is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( forceMode )
   {
      //gather object data
      std::vector<uint8_t> db;
      pObject->save( db );
      retCode = saveErrorMemory( db, config, eSaveMode_FFS );
   }
   else
   {
      // vi81hi: For unforced save, check for future conditions and add them below
      DIA_TR_INF( "Error Memory not saved persistently" );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

tDiaResult PersistenceManager::saveErrorMemory( std::vector<uint8_t> const& f_db, const std::string& f_Config, const eSaveMode /*f_mode*/ )
{
   DIA_TR_SCOPE();
   //vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_SAVE_ERROR_MEMORY_S_01);

   if( nullptr == m_EventMemoryPersistenceModule )
   {
      DIA_TR_WRN( "m_EventMemoryPersistenceModule is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode = m_EventMemoryPersistenceModule->persistEventMemory( f_db, f_Config );

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "successfully written %d bytes to file.", f_db.size() );
   }
   else
   {
      DIA_TR_INF( "Persisting of event memory failed!" );
   }

   return retCode;
}

} // namespace dem

} // namespace dia
