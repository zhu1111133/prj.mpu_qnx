/*!
 * \file
 *
 * \brief      UT for Cond Var Class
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
#include <dia_CondVar.h>

namespace dia {

namespace ukernel {

class UTCondVar
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<CondVar> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTCondVar::SetUp()
{
   m_TestObj.reset( new CondVar( "UT_CondVar" ) );
}

// ------------------------------------------------------------------

void UTCondVar::TearDown()
{
   // m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTCondVar, dummy )
{
   // m_TestObj->checkSignal( 0U );
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
