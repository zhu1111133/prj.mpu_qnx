/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_PERSISTENCE_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_PERSISTENCE_MANAGER_H_INCLUDED
//
#include "gmock/gmock.h"
#include "dia_DemPersistenceManager.h"


namespace dia {

namespace dem {

class MockDemPersistenceManager
   : public PersistenceManager
{
public:
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDemPersistenceManager );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MOCK_METHOD2( load, tDiaResult( std::shared_ptr<IPersistentObject> const, const std::string& ) );
   MOCK_METHOD3( save, tDiaResult( std::shared_ptr<IPersistentObject> const, const std::string&, bool ) );


   tDiaResult savePersistently( /*IPersistentObject*,*/ bool forceMode = false );

protected:
   //! protected default class constructor
   MockDemPersistenceManager()
   {
   }

   //! protected class destructor
   ~MockDemPersistenceManager() override
   {
   }
};

extern PersistenceManager* UTgetInstanceOfPersistenceManager();
extern void UTreleaseInstanceOfPersistenceManager();

} // namespace dia

} // namespace dem

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_PERSISTENCE_MANAGER_H_INCLUDED
