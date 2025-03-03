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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_IPersistentObject.h>
#include <dia_utilities.h>
#include <dia_MockPersistenceManager.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <memory>
#include <string>


using namespace ::testing;

namespace dia {

namespace persistence {

class UTPersistenceManager
   : public ::testing::Test,
     public PersistenceManager
{
protected:
   void SetUp() override;
   void TearDown() override;

   MockPersistenceManager* m_testObj_p { nullptr };
};

//-----------------------------------------------------------------------------

void UTPersistenceManager::SetUp()
{
   persistence::MockPersistenceManager::useMockSingleton = false;
   m_testObj_p                                           = static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() );
}

//-----------------------------------------------------------------------------

void UTPersistenceManager::TearDown()
{
   persistence::releaseInstanceOfPersistenceManager();
   m_testObj_p = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceManager, store_objIsNullptr )
{
   std::shared_ptr<IPersistentObject> object_sp { nullptr };
   std::string                        fileName { "" };
   bool                               forceMode { false };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->save( object_sp, fileName, forceMode ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceManager, double_releaseInstance )
{
   persistence::releaseInstanceOfPersistenceManager();
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceManager, load_objIsNullptr )
{
   std::shared_ptr<IPersistentObject> object_sp { nullptr };
   std::string                        fileName { "" };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->load( object_sp, fileName ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTPersistenceManager, load_internalObjIsNullptr )
{
   std::string          fileName { "" };
   std::vector<uint8_t> outDb {};

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->mock_load( outDb, fileName ) );
}

//-----------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
