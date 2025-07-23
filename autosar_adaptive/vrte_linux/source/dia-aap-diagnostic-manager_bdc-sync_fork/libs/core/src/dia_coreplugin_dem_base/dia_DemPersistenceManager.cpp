/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2010-2021 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include "dia_DemPersistenceManager.h"
#include "dia_IDemPersistentObject.h"
#include <dia_utilities.h>


namespace dia {

namespace dem {

DIA_IMPL_SINGLETON( PersistenceManager )

t_PersistenceManagerFP getInstanceOfPersistenceManagerFP = PersistenceManager::getInstance;
t_voidFP releaseInstanceOfPersistenceManagerFP = PersistenceManager::deleteInstance;

// ----------------------------------------------------------------------------------------------------------------- //

void setPersistenceManagerFunctionPointers( t_PersistenceManagerFP getInstanceOfPersistenceManager, t_voidFP releaseInstanceOfPersistenceManager )
{
   getInstanceOfPersistenceManagerFP     = getInstanceOfPersistenceManager;
   releaseInstanceOfPersistenceManagerFP = releaseInstanceOfPersistenceManager;
}

// ----------------------------------------------------------------------------------------------------------------- //

PersistenceManager* getInstanceOfPersistenceManager()
{
   return getInstanceOfPersistenceManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfPersistenceManager()
{
   releaseInstanceOfPersistenceManagerFP();
}

// ----------------------------------------------------------------------------

PersistenceManager::PersistenceManager()
{
}

// ----------------------------------------------------------------------------

PersistenceManager::~PersistenceManager()
{
}

// ----------------------------------------------------------------------------

//
// uint32_t
// PersistenceManager::addSavingStrategy ( vdl_tclSavingStrategyBase* pStrategy )
//{
//    if(!pStrategy)
//        return VDL_PM_FAILED;
//   mStrategies.push_back(pStrategy);
//   return VDL_PM_SUCCESS;
//}
//
//// ----------------------------------------------------------------------------
//
// void
// PersistenceManager::requestBlocking ( bool mode )
//{
//   vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_REQUEST_BLOCKING_S_01);
//   mBlockingMode = mode;
//}
//
//// ----------------------------------------------------------------------------
//
// void
// PersistenceManager::onTimerTick ( void )
//{
//   //vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_TIMER_TICK_S_01);
//   std::list<vdl_tclSavingStrategyBase*>::const_iterator mStrategyIter = mStrategies.begin();
//   for ( ; mStrategyIter.operator != (mStrategies.end()); ++mStrategyIter )
//   {
//      vdl_tclSavingStrategyBase* pStrategy = (*mStrategyIter);
//      if ( pStrategy->isTimerBased() )
//      {
//         vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_TIMER_TICK_S_02);
//         pStrategy->vOnTimerTick();
//      }
//   }
//
//    if ( mNeedToSave )
//    {
//        // now save the error memory to the flash if required
//        save();
//    }
//}
//
//// ----------------------------------------------------------------------------
//
// void
// PersistenceManager::publishEvent ( uint32_t eventID )
//{
//   vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_PUBLISH_EVENT_S_01);
//   std::list<vdl_tclSavingStrategyBase*>::const_iterator mStrategyIter = mStrategies.begin();
//   for ( ; mStrategyIter.operator != (mStrategies.end()); ++mStrategyIter )
//   {
//      vdl_tclSavingStrategyBase* pStrategy = (*mStrategyIter);
//      if ( pStrategy->isEventBased() )
//      {
//         vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_PUBLISH_EVENT_S_02);
//         pStrategy->vOnEvent(eventID);
//      }
//   }
//}
//
//// ----------------------------------------------------------------------------

// FILE* PersistenceManager::open ( std::string const& filename )
//{
//   //vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_OPEN_S_01);
//
//   //uint32_t retCode = VDL_PM_OPEN_FAILED;
//
//   //mIODesc = OSAL_ERROR;
//   //mIODesc = OSAL_IOOpen(filename, OSAL_EN_READWRITE);
//   //if ( mIODesc != OSAL_ERROR )
//   //{
//   //   retCode = VDL_PM_SUCCESS;
//   //}
//
//   //return retCode;
//   return ::fopen(filename.c_str(), "wb");
//}

//// ----------------------------------------------------------------------------
//
// uint32_t
// PersistenceManager::close ( void )
//{
//   vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_CLOSE_S_01);
//
//   uint32_t retCode = VDL_PM_CLOSE_FAILED;
//
//   if ( mIODesc != OSAL_ERROR )
//   {
//      // close flash device
//      mIODesc = OSAL_s32IOClose(mIODesc);
//      mIODesc = OSAL_ERROR;
//      retCode = VDL_PM_SUCCESS;
//   }
//
//   return retCode;
//}
//
//// ----------------------------------------------------------------------------
//
// uint32_t
// PersistenceManager::write (FILE* fd, std::vector<uint8_t> const& db) const
//{
//   DIA_TR_SCOPE();
//   //vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_WRITE_S_01);
//
//   uint32_t retCode = DIA_FAILED;
//
//   //vdDiagLog_tclApp* pApp = vdDiagLog_tclApp::theServer();
//   //if ( pApp )
//   //{
//   //   vdl_tclReportMemoryBase* pErrMem = pApp->m_pReportMemory;
//
//   //   if ( ( pErrMem != 0 ) && ( mIODesc != OSAL_ERROR ) )
//   //   {
//   //      vdl_tclDiagLogObject::tStream oData;
//
//   //      // collect class data
//   //      _BP_TRY_BEGIN
//   //      {
//   //         oData.reserve((pErrMem->roGetITCReports()).size() * 16);
//   //         pErrMem->vSave(oData);
//   //      }
//   //      _BP_CATCH_ALL
//   //      {
//   //         ET_TRACE_ERROR_BIN(DIAGLOG_TRACE_CLASS_INFO, ET_EN_T16 _ DIAGLOG_SAVE_DATABASE_FAIL _ ET_EN_DONE);
//   //         retCode = VDL_PM_DATA_COLLECTION_FAILED;
//   //      }
//   //      _BP_CATCH_END
//
//   //      // write whole vector into file
//   //      if ( OSAL_ERROR != OSAL_s32IOWrite(mIODesc, &oData[0], (uint32_t)(oData.size())))
//   //      {
//   //         vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_WRITE_S_02);
//   //         retCode = VDL_PM_SUCCESS;
//   //             ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"#####################################");
//   //             ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"#");
//   //             ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"# ERROR MEMORY STORED !!");
//   //             ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"#");
//   //             ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"#####################################");
//   //      }
//   //   }
//   //}
//   DIA_TR_INF("Number of bytes to write: %d", db.size());
//   size_t writtenBytes = ::fwrite(&db[0], 1, db.size(), fd);
//   if(writtenBytes == db.size())
//   {
//      DIA_TR_INF("write SUCCESS: %d", db.size());
//      retCode = DIA_SUCCESS;
//   }
//   return retCode;
//}
//

// ----------------------------------------------------------------------------

tDiaResult PersistenceManager::load( std::vector<uint8_t>& f_outDb, const std::string& f_FileName )
{
   DIA_TR_SCOPE();

   if( nullptr == m_EventMemoryPersistenceModule )
   {
      DIA_TR_WRN( "m_EventMemoryPersistenceModule is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   DIA_TR_INF( "Size before read == %zu", f_outDb.size() );
   tDiaResult const retCode { m_EventMemoryPersistenceModule->restoreEventMemory( f_outDb, f_FileName ) };

   DIA_TR_INF( "Size after read  == %zu", f_outDb.size() );

   // do operations using IDemEventMemoryPersistenceModule
   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "%zu bytes read from file!", f_outDb.size() );

      std::string const dbString { ukernel::utils::bin2str( f_outDb, ' ', 100U ) };
      DIA_TR_INF( "HexDump: %s", dbString.c_str() );
   }
   else
   {
      DIA_TR_INF( "Restore of event memory failed with %u 0x%x", retCode, retCode );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult PersistenceManager::load( std::shared_ptr<IPersistentObject> const f_spObject, const std::string& f_FileName )
{
   DIA_TR_SCOPE();

   if( nullptr == f_spObject )
   {
      DIA_TR_WRN( "f_spObject is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( nullptr == m_EventMemoryPersistenceModule )
   {
      DIA_TR_WRN( "m_EventMemoryPersistenceModule is a nullptr" );

      return DIA_E_NOT_AVAILABLE;
   }

   std::vector<uint8_t> db;
   // load information from file into vector
   tDiaResult retCode { this->load( db, f_FileName ) };

   // check if we have a object to pass data to and we got data
   if( ( nullptr != f_spObject ) && ( !db.empty() ) )
   {
      // pass data to object
      f_spObject->load( db, db.begin() );
   }
   else
   {
      DIA_TR_WRN( "Read stream is empty or we passed a nullptr for f_spObject (IPersistentObject)." );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult PersistenceManager::save( std::vector<uint8_t> const& f_Db, const std::string& f_FileName )
{
   DIA_TR_SCOPE();

#if defined ( DIA_ENABLE_DBG_TRACE )
   std::string l_string { ukernel::utils::bin2str( f_Db, ' ' ) };
   DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", f_Db.size(), l_string.c_str() );
#else
   std::string l_string { ukernel::utils::bin2str( f_Db, ' ', 100U ) };
   DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", f_Db.size(), l_string.c_str() );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)

   tDiaResult retCode = saveErrorMemory( f_Db, f_FileName, eSaveMode_FFS );

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult PersistenceManager::save( std::shared_ptr<IPersistentObject> const f_spObject, const std::string& f_FileName, bool f_ForceMode )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_E_STORING_FAILED };

   if( nullptr == f_spObject )
   {
      DIA_TR_WRN( "f_spObject is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   if( f_ForceMode )
   {
      // gather object data
      std::vector<uint8_t> db;
      f_spObject->save( db );

#if defined ( DIA_ENABLE_DBG_TRACE )
      std::string l_string { ukernel::utils::bin2str( db, ' ' ) };
      DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", db.size(), l_string.c_str() );
#else
      std::string l_string { ukernel::utils::bin2str( db, ' ', 100U ) };
      DIA_TR_INF( "Saving %zu Bytes, HexDump: %s", db.size(), l_string.c_str() );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)

      retCode = saveErrorMemory( db, f_FileName, eSaveMode_FFS );
   }
   else
   {
      // vi81hi: For unforced save, check for future conditions and add them below
      DIA_TR_INF( "Error Memory not saved persistently" );
      retCode = DIA_SUCCESS;
   }
   // if ( f_ForceMode )
   //{
   //   vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_SAVE_S_02);
   //   retCode = saveErrorMemory(eSaveMode_FFS);
   //}
   // else
   //{
   //   if ( vdl_tclDiagLogObject::bIsModified() )
   //   {
   //      vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_SAVE_S_03);

   //      if ( !mNeedToSave )
   //      {
   //         vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_SAVE_S_04);
   //         retCode = VDL_PM_SUCCESS;
   //      }
   //      else
   //      {
   //         if ( mBlockingMode == true )
   //         {
   //            vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_SAVE_S_05);
   //            retCode = VDL_PM_SAVE_POSTPONED;
   //         }
   //         else
   //         {
   //            vTracePM(VDL_TRACE_PM_PERSISTENCE_MANAGER_SAVE_S_06);
   //            retCode = saveErrorMemory(eSaveMode_FFS);
   //         }
   //      }
   //   }
   //}

   return retCode;
}

// ----------------------------------------------------------------------------

// uint32_t
// PersistenceManager::save ( eSaveMode mode )
//{
//    vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_SAVE_SPECIAL_S_01);
//    return saveErrorMemory(mode);
//}
//
//// ----------------------------------------------------------------------------
//
// uint32_t
// PersistenceManager::save ( const char* filename )
//{
//    vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_SAVE_FILE_S_01);
//
//    uint32_t retCode = VDL_PM_SAVE_FAILED;
//
//    if ( open(filename) != VDL_PM_SUCCESS )
//    {
//        retCode = VDL_PM_OPEN_FAILED;
//    }
//    else
//    {
//        if ( write() != VDL_PM_SUCCESS )
//        {
//            vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_SAVE_FILE_S_02);
//            retCode = VDL_PM_WRITE_FAILED;
//        }
//        else
//        {
//            mNeedToSave = false;
//            retCode = close();
//
//            publishEvent(VDL_PM_EV_ERRMEM_SAVED);
//        }
//    }
//
//    return retCode;
//}
//
//// ----------------------------------------------------------------------------
//
// const char* fileFFS     = OSAL_C_STRING_DEVICE_FFS1"/diaglog.log";
// const char* fileHistory = OSAL_C_STRING_DEVICE_FFS1"/dlhistry.log";


tDiaResult PersistenceManager::saveErrorMemory( std::vector<uint8_t> const& f_Db, std::string const& f_FileName, const eSaveMode /*f_mode*/ )
{
   DIA_TR_SCOPE();
   // vTraceSimple(VDL_TRACE_FUNC_PERSISTENCE_MANAGER_SAVE_ERROR_MEMORY_S_01);

   if( nullptr == m_EventMemoryPersistenceModule )
   {
      DIA_TR_WRN( "m_EventMemoryPersistenceModule is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   // const char* filename = 0;
   // char szBuffer[128] = { 0 };
   // bool filenameAvailable = true;

   // ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H1 !!");

   // switch ( f_mode )
   //{
   // case eSaveMode_History:
   //     {
   //         ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H2 !!");
   //         //filename = OSAL_C_STRING_DEVICE_FFS1"/dlhistry.log";
   //         filename = fileHistory;
   //     }
   //     break;

   // case eSaveMode_SDCard:
   //     {
   //         ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H3 !!");
   //         OSAL_trTimeDate rCurrentTime = { 0 };
   //         if ( OSAL_OK == OSAL_s32ClockGetTime(&rCurrentTime) )
   //         {
   //             OSAL_s32PrintFormat(
   //                szBuffer,
   //                "/dev/card/diaglog%02d%02d%04d-%02d%02d.log",
   //                rCurrentTime.s32Day,
   //                rCurrentTime.s32Month,
   //                rCurrentTime.s32Year+1900,
   //                rCurrentTime.s32Hour,
   //                rCurrentTime.s32Minute
   //             );
   //         }
   //         else
   //         {
   //             OSAL_s32PrintFormat(szBuffer,"/dev/card/diaglog.log");
   //         }

   //         filename = szBuffer;
   //     }
   //     break;

   // case eSaveMode_FFS:
   //     {
   //         ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H4 !!");
   //         //filename = OSAL_C_STRING_DEVICE_FFS1"/diaglog.log";
   //         filename = fileFFS;
   //     }
   //     break;

   // default:
   //     {
   //         ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H5 !!");
   //         filenameAvailable = false;
   //     }
   //    break;
   //} //lint !e788: not all items of eSaveMode used within defaulted switch

   // if ( filename && filenameAvailable )
   //{
   //     ET_TRACE_ERROR(DIAGLOG_TRACE_CLASS_ERROR,"---------> H6 !! filename=%s" _ filename);

   tDiaResult retCode = m_EventMemoryPersistenceModule->persistEventMemory( f_Db, f_FileName );

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "successfully written %zu bytes to file.", f_Db.size() );
   }
   else
   {
      DIA_TR_INF( "Persisting of event memory failed!" );
   }

   return retCode;
}

} // namespace dem

} // namespace dia
