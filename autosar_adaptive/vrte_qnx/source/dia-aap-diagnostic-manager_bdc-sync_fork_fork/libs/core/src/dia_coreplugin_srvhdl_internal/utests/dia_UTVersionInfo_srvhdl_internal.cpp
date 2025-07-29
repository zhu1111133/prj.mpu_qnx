/*!
 * \file
 *
 * \brief      Unittest for VersionInfo of coreplugin_srvhdl_internal
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"

#include "VersionInfo_Libdia_coreplugin_srvhdl_internal.h"

namespace dia {

namespace srvhdl_internal {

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
   const char* versioninfo { VersionInfo_Libdia_coreplugin_srvhdl_internal() };

   ASSERT_NE( nullptr, versioninfo );
   const size_t len { strlen( versioninfo ) };

   EXPECT_NE( 0U, len );
   DIA_TR_INF( "VersionInfo = '%s'", versioninfo );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace srvhdl_internal

} // namespace dia
