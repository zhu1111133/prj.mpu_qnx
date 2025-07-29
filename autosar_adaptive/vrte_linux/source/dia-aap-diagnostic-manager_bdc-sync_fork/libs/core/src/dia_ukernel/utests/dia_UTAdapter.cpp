/*!
 * \file
 *
 * \brief      UT for Adapter Class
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

#include <dia_core.h>
#include "../dia_Adapter.h"

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

class UTAdapter
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Adapter> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTAdapter::SetUp()
{
   m_TestObj.reset( new Adapter( "UT_TestAdapter" ) );
}

// ------------------------------------------------------------------

void UTAdapter::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, setup )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->setup() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, shutdown )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->shutdown() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, install )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->install() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, deinstall )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->deinstall() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, activate )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->activate() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, deactivate )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->deactivate() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, isReadyForInstallationFalse )
{
   EXPECT_FALSE( m_TestObj->isReadyForInstallation() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, isReadyForInstallationTrue )
{
   m_TestObj->readyForInstallation();
   EXPECT_TRUE( m_TestObj->isReadyForInstallation() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, isReadyForActivationFalse )
{
   EXPECT_FALSE( m_TestObj->isReadyForActivation() );
}

// ------------------------------------------------------------------

TEST_F( UTAdapter, isReadyForActivationTrue )
{
   m_TestObj->readyForActivation();
   EXPECT_TRUE( m_TestObj->isReadyForActivation() );
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
