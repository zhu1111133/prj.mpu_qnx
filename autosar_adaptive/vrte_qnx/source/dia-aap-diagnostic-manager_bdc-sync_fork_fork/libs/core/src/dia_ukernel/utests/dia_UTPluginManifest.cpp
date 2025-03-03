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
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PluginManifest.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

class UTPluginManifest
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string              m_name { "UT_Manifest" };
   std::vector<std::string> m_libs { "UT_Manifest_Lib" };
   std::string              m_version { "0.0.1" };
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
   std::shared_ptr<PluginManifest> testObj { std::make_shared<PluginManifest>( m_name, m_libs, m_version ) };

   std::string outName { testObj->getName() };

   ASSERT_EQ( m_name, outName );

   std::string outVersion { testObj->getVersion() };

   ASSERT_EQ( m_version, outVersion );

   std::vector<std::string> outLibs { testObj->getLibNames() };
   size_t                   libsSize { m_libs.size() };
   size_t                   outLibsSize { outLibs.size() };

   ASSERT_EQ( libsSize, outLibsSize );

   bool isEqual { std::equal( m_libs.begin(), m_libs.end(), outLibs.begin() ) };

   ASSERT_TRUE( isEqual );
}

// ------------------------------------------------------------------

// This test is for coverage of PluginManifest::setFileName() and PluginManifest::getFileName()
TEST_F( UTPluginManifest, setFileName )
{
   PluginEntryObject testObject {};
   std::string       testFileName { "test_file_name" };

   testObject.setFileName( testFileName );

   EXPECT_EQ( testFileName, testObject.getFileName() );
}

// ------------------------------------------------------------------

// This test is for coverage of PluginEntryObject::setLoaderFlags() and PluginEntryObject::getLoaderFlags()
TEST_F( UTPluginManifest, getLoaderFlags )
{
   PluginEntryObject testObject {};
   std::string       testFileName { "test_file_name" };

   testObject.setLoaderFlags( 0x123U );
   EXPECT_EQ( 0x123U, testObject.getLoaderFlags() );
}

} // namespace ukernel

} // namespace dia
