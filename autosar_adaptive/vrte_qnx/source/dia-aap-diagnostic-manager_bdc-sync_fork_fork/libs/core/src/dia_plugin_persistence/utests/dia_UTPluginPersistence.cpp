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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PluginPersistence.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <memory>


using namespace ::testing;

namespace dia {

namespace persistence {

class PluginPersistenceTest
   : public PluginPersistence
{
public:
   PluginPersistenceTest()
      : PluginPersistence( "PluginPersistenceTest" )
   {
   }

   virtual ~PluginPersistenceTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return PluginPersistence::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return PluginPersistence::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return PluginPersistence::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return PluginPersistence::factoryMethodDeinstall( f_ctxtId );
   }
};

class UTPluginPersistence
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<PluginPersistenceTest> m_testObj_sp;
};

void UTPluginPersistence::SetUp()
{
   m_testObj_sp = std::make_shared<PluginPersistenceTest>();
}

void UTPluginPersistence::TearDown()
{
   m_testObj_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call setup on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTPluginPersistence, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call shutdown on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTPluginPersistence, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call install on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTPluginPersistence, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call deinstall on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTPluginPersistence, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
}

// ------------------------------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
