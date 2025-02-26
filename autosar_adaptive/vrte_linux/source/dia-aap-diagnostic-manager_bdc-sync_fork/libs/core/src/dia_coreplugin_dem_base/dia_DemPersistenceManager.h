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
 * \copyright  (c) 2010-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_PERSISTENCE_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_PERSISTENCE_MANAGER_H_INCLUDED

#include <dia_core.h>

#include "dia_IDemEventMemoryPersistenceModule.h"

#include <vector>

namespace dia {

namespace dem {

//const uint32_t VDL_PM_SUCCESS = 0;
//const uint32_t VDL_PM_FAILED = 1;
//const uint32_t VDL_PM_DATA_COLLECTION_FAILED = 2;
//const uint32_t VDL_PM_OPEN_FAILED = 4;
//const uint32_t VDL_PM_CLOSE_FAILED = 5;
//const uint32_t VDL_PM_WRITE_FAILED = 6;
//const uint32_t VDL_PM_SAVE_FAILED = 7;
//const uint32_t VDL_PM_SAVE_POSTPONED = 8;
//const uint32_t VDL_PM_SAVE_NO_FILENAME = 9;
//
//const uint32_t VDL_PM_EV_ERRMEM_SAVED = 1;

enum eSaveMode : uint8_t
{
   eSaveMode_Unknown = 0,
   eSaveMode_FFS,
   eSaveMode_SDCard,
   eSaveMode_History,
   eSaveMode_Count
};

class IPersistentObject;

class PersistenceManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( PersistenceManager );
public:
   //! singleton constructor and accessor
//   static PersistenceManager* getInstance ();

   //! Load the error memory content from a file
   //!
   //! \param[in] f_spObject -- Object we will call load and pass the data to
   //! \param[in] f_FileName -- Name of the file where information is read from
   virtual tDiaResult load( std::shared_ptr<IPersistentObject> const f_spObject, std::string const& f_FileName );

   //! write the error memory content to a file
   virtual tDiaResult save( std::shared_ptr<IPersistentObject> const f_spObject, std::string const& f_FileName, bool f_ForceMode = false );
   virtual tDiaResult save( std::vector<uint8_t> const& f_db, std::string const& f_FileName );

   // //! write the error memory content to a media (FFS, SDCard, ...), always forces a write operation
   // uint32_t save ( eSaveMode mode );
   // //! write the error memory content to the given file, always forces a write operation
   // uint32_t save ( const char* filename );

   ////! notification from a saving strategy that the error memory need to be saved
   // void requestSaveOperation (  ) { mNeedToSave = true; }
   ////! notification that saving shall be blocked or unblocked
   // void requestBlocking ( bool mode );

   // void onTimerTick (  );

   ////! add a new saving strategy
   //uint32_t addSavingStrategy ( vdl_tclSavingStrategyBase* pStrategy );

   //! Set a new Module for Event Memory Persistence Handling.
   //!
   //! \param[in] f_evMemPer -- new Event Memory Persistence Module
   void setDemEventMemoryPersistenceModule( std::unique_ptr<IDemEventMemoryPersistenceModule> f_evMemPer )
   {
      DIA_TR_SCOPE();
      m_EventMemoryPersistenceModule = std::move( f_evMemPer );
   }

protected:
   // operations
   //! protected default class constructor
   PersistenceManager();

   //! protected class destructor
   virtual ~PersistenceManager();

   //! Load from file into vector
   //!
   //! \param[out] f_outDb    -- Data from file will be loaded into this vector
   //! \param[in]  f_FileName -- Name of the file where information is read from
   tDiaResult load( std::vector<uint8_t>& f_outDb, std::string const& f_FileName );

   //!
   //FILE* open ( std::string const& filename );
   ////!
   //uint32_t close (  );
   //!
   //uint32_t write (FILE*, std::vector<uint8_t> const&) const;

   //void publishEvent ( uint32_t eventID );

   //! Save current Memory db. "mode" defines method and place to store db.
   //!
   //! \param[in] f_Db     -- database which will be stored
   //! \param[in] f_Mode   -- defines method for writing and storage location
   //!
   //! \return state of the operation
   //!
   tDiaResult saveErrorMemory( std::vector<uint8_t> const& f_Db, const std::string& f_FileName, const eSaveMode f_Mode = eSaveMode_Unknown );

   // attributes
   ////!
//   static PersistenceManager* mpInstance;
   ////! map of saving strategies
   //std::list<vdl_tclSavingStrategyBase*> mStrategies;

   ////
   //bool mNeedToSave;
   ////
   //bool mBlockingMode;
   ////! file descriptor used to write the error memory to a file
   ////OSAL_tIODescriptor mIODesc;

private:
   std::unique_ptr<IDemEventMemoryPersistenceModule> m_EventMemoryPersistenceModule = nullptr;   //!< Event Memory Persistence Handling Module
};

PersistenceManager* getInstanceOfPersistenceManager();
void releaseInstanceOfPersistenceManager();

typedef PersistenceManager*( * t_PersistenceManagerFP )();
typedef void ( * t_voidFP )();

extern t_PersistenceManagerFP getInstanceOfPersistenceManagerFP;
extern t_voidFP               releaseInstanceOfPersistenceManagerFP;

void setPersistenceManagerFunctionPointers( t_PersistenceManagerFP getInstanceOfPersistenceManager, t_voidFP releaseInstanceOfPersistenceManager );

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_PERSISTENCE_MANAGER_H_INCLUDED
