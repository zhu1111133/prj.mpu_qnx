/*!
 * \file
 *
 * \brief      UT for PluginManifest
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_PluginManifest.h>

namespace dia {

namespace ukernel {

class UTPluginManifest
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string              m_Name { "UT_Manifest" };
   std::vector<std::string> m_Libs { "UT_Manifest_Lib" };
   std::string              m_Version { "0.0.1" };
};

// ------------------------------------------------------------------

void UTPluginManifest::SetUp()
{
}

// ------------------------------------------------------------------

void UTPluginManifest::TearDown()
{
}

// ------------------------------------------------------------------

//! Test all fields of the Manifest
//!
TEST_F( UTPluginManifest, checkValues )
{
   std::shared_ptr<PluginManifest> l_TestObj { std::make_shared<PluginManifest>( m_Name, m_Libs, m_Version ) };

   std::string l_outName { l_TestObj->getName() };

   ASSERT_EQ( m_Name, l_outName );

   std::string l_outVersion { l_TestObj->getVersion() };

   ASSERT_EQ( m_Version, l_outVersion );

   std::vector<std::string> l_outLibs { l_TestObj->getLibNames() };
   size_t                   l_LibsSize { m_Libs.size() };
   size_t                   l_outLibsSize { l_outLibs.size() };

   ASSERT_EQ( l_LibsSize, l_outLibsSize );

   bool l_isEqual = std::equal( m_Libs.begin(), m_Libs.end(), l_outLibs.begin() );

   ASSERT_TRUE( l_isEqual );
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
