/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MANAGER_H_INCLUDED
// project headers
#include "dia_PersistenceManager.h"

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers


namespace dia {

namespace persistence {

class MockPersistenceManager
   : public PersistenceManager
{
public:
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockPersistenceManager );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MOCK_METHOD2( load, tDiaResult( std::shared_ptr<IPersistentObject> const, const std::string& ) );
   MOCK_METHOD3( save, tDiaResult( std::shared_ptr<IPersistentObject> const, const std::string&, bool ) );

   tDiaResult mock_load( std::vector<uint8_t>& f_outDb, std::string const& f_fileName )
   {
      return PersistenceManager::load( f_outDb, f_fileName );
   };

   tDiaResult savePersistently( /*IPersistentObject*,*/ bool forceMode = false );

protected:
   //! protected default class constructor
   MockPersistenceManager()
   {
   }

   //! protected class destructor
   ~MockPersistenceManager() override
   {
   }
};

extern PersistenceManager* UTgetInstanceOfPersistenceManager();
extern void UTreleaseInstanceOfPersistenceManager();

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MANAGER_H_INCLUDED
