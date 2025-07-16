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
#ifndef DIA_PLUGIN_PERSISTENCE_DIA_PERSISTENCE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_DIA_PERSISTENCE_MANAGER_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_IPersistenceModule.h"
#include "dia_IPersistentObject.h"

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <map>

namespace dia {

namespace persistence {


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

   //! Load the data content from a file
   //!
   //! \param[in] f_object_sp -- Object we will call load and pass the data to
   //! \param[in] f_fileName -- Name of the file where information is read from
   virtual tDiaResult load( std::shared_ptr<IPersistentObject> const f_object_sp, std::string const& f_fileName );

   //! write data content to a file
   virtual tDiaResult save( std::shared_ptr<IPersistentObject> const f_object_sp, std::string const& f_fileName, bool f_forceMode = false );
   virtual tDiaResult save( std::vector<uint8_t> const& f_db, std::string const& f_fileName );

   //! Set a new module for persistence handling.
   //!
   //! \param[in] f_persistenceModule -- new persistence module
   void setPersistenceModule( std::unique_ptr<IPersistenceModule> f_persistenceModule_up )
   {
      DIA_TR_SCOPE();
      m_persistenceModule_up = std::move( f_persistenceModule_up );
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
   //! \param[in]  f_fileName -- Name of the file where information is read from
   tDiaResult load( std::vector<uint8_t>& f_outDb, std::string const& f_fileName );

   //! Save current Memory db. "mode" defines method and place to store db.
   //!
   //! \param[in] f_db     -- database which will be stored
   //! \param[in] f_mode   -- defines method for writing and storage location
   //!
   //! \return state of the operation
   //!
   tDiaResult saveData( std::vector<uint8_t> const& f_db, const std::string& f_fileName, const eSaveMode f_mode = eSaveMode_Unknown );

private:
   std::unique_ptr<IPersistenceModule> m_persistenceModule_up;   //!< Persistence Handling Module
};

PersistenceManager* getInstanceOfPersistenceManager();
void releaseInstanceOfPersistenceManager();

using t_PersistenceManagerFP = PersistenceManager * ( * ) ();
using t_voidFP               = void ( * ) ();

extern t_PersistenceManagerFP getInstanceOfPersistenceManagerFP;
extern t_voidFP               releaseInstanceOfPersistenceManagerFP;

void setPersistenceManagerFunctionPointers( t_PersistenceManagerFP getInstanceOfPersistenceManager, t_voidFP releaseInstanceOfPersistenceManager );

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_DIA_PERSISTENCE_MANAGER_H_INCLUDED
