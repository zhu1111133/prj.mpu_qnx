/*!
 * \file
 *
 * \brief      Unittest for VersionInfo of coreplugin_dem_srvhdl
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"

#include "VersionInfo_Libdia_coreplugin_dem_srvhdl.h"

namespace dia {

namespace dem_srvhdl {

class UTVersionInfo
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTVersionInfo, getVersionInfo )
{
   const char* versioninfo { VersionInfo_Libdia_coreplugin_dem_srvhdl() };

   ASSERT_NE( nullptr, versioninfo );
   const size_t len { strlen( versioninfo ) };

   EXPECT_NE( 0U, len );
   DIA_TR_INF( "VersionInfo = '%s'", versioninfo );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
