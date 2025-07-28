/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2010-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_PersistenceManager.h"
#include "dia_IPersistentObject.h"
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace persistence {

DIA_IMPL_SINGLETON( PersistenceManager )

t_PersistenceManagerFP getInstanceOfPersistenceManagerFP = PersistenceManager::getInstance;
t_voidFP releaseInstanceOfPersistenceManagerFP = PersistenceManager::deleteInstance;

// ------------------------------------------------------------------------------------------------

void setPersistenceManagerFunctionPointers( t_PersistenceManagerFP getInstanceOfPersistenceManager, t_voidFP releaseInstanceOfPersistenceManager )
{
   getInstanceOfPersistenceManagerFP     = getInstanceOfPersistenceManager;
   releaseInstanceOfPersistenceManagerFP = releaseInstanceOfPersistenceManager;
}

// ------------------------------------------------------------------------------------------------

PersistenceManager* getInstanceOfPersistenceManager()
{
   return getInstanceOfPersistenceManagerFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfPersistenceManager()
{
   releaseInstanceOfPersistenceManagerFP();
}

// ------------------------------------------------------------------------------------------------

PersistenceManager::PersistenceManager()
{
}

// ------------------------------------------------------------------------------------------------

PersistenceManager::~PersistenceManager()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceManager::load( std::vector<uint8_t>& f_outDb, const std::string& f_fileName )
{
   DIA_TR_SCOPE();

   if( nullptr == m_persistenceModule_up )
   {
      DIA_TR_WRN( "m_persistenceModule_up is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Size before read == %zu", f_outDb.size() );
   tDiaResult const retCode { m_persistenceModule_up->restore( f_outDb, f_fileName ) };

   DIA_TR_INF( "Size after read  == %zu", f_outDb.size() );

   // do operations using IPersistenceModule
   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "%zu bytes read from file!", f_outDb.size() );

      std::string const dbString { ukernel::utils::bin2str( f_outDb, ' ', 100U ) };
      DIA_TR_INF( "HexDump: %s", dbString.c_str() );
   }
   else
   {
      DIA_TR_INF( "Restore of data failed with %u 0x%x", retCode, retCode );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceManager::load( std::shared_ptr<IPersistentObject> const f_object_sp, const std::string& f_fileName )
{
   DIA_TR_SCOPE();

   if( nullptr == f_object_sp )
   {
      DIA_TR_WRN( "f_object_sp is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( nullptr == m_persistenceModule_up )
   {
      DIA_TR_WRN( "m_persistenceModule_up is a nullptr" );

      return DIA_E_NOT_AVAILABLE;
   }

   std::vector<uint8_t> db;
   // load information from file into vector
   tDiaResult retCode { this->load( db, f_fileName ) };

   // check if we have a object to pass data to and we got data
   if( ( nullptr != f_object_sp ) && ( !db.empty() ) )
   {
      // pass data to object
      f_object_sp->load( db, db.begin() );
   }
   else
   {
      DIA_TR_WRN( "Read stream is empty or we passed a nullptr for f_object_sp (IPersistentObject)." );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceManager::save( std::vector<uint8_t> const& f_db, const std::string& f_fileName )
{
   DIA_TR_SCOPE();

// #if defined ( DIA_ENABLE_DBG_TRACE )
//    std::string l_string { ukernel::utils::bin2str( f_db, ' ' ) };
//    DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", f_db.size(), l_string.c_str() );
// #else
//    std::string l_string { ukernel::utils::bin2str( f_db, ' ', 100U ) };
//    DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", f_db.size(), l_string.c_str() );
// #endif // #if defined (DIA_ENABLE_DBG_TRACE)

   tDiaResult retCode = saveData( f_db, f_fileName, eSaveMode_FFS );

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceManager::save( std::shared_ptr<IPersistentObject> const f_object_sp, const std::string& f_fileName, bool f_forceMode )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_E_STORING_FAILED };

   if( nullptr == f_object_sp )
   {
      DIA_TR_WRN( "f_object_sp is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( f_forceMode )
   {
      // gather object data
      std::vector<uint8_t> db;
      f_object_sp->save( db );

#if defined ( DIA_ENABLE_DBG_TRACE )
      std::string l_string { ukernel::utils::bin2str( db, ' ' ) };
      DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", db.size(), l_string.c_str() );
#else
      std::string l_string { ukernel::utils::bin2str( db, ' ', 100U ) };
      DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", db.size(), l_string.c_str() );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)

      retCode = saveData( db, f_fileName, eSaveMode_FFS );
   }
   else
   {
      // vi81hi: For unforced save, check for future conditions and add them below
      DIA_TR_INF( "Data not saved persistently" );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PersistenceManager::saveData( std::vector<uint8_t> const& f_db, std::string const& f_fileName, const eSaveMode /*f_mode*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == m_persistenceModule_up )
   {
      DIA_TR_WRN( "m_persistenceModule_up is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode = m_persistenceModule_up->persist( f_db, f_fileName );

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "successfully written %zu bytes to file.", f_db.size() );
   }
   else
   {
      DIA_TR_INF( "Persisting of event memory failed!" );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
