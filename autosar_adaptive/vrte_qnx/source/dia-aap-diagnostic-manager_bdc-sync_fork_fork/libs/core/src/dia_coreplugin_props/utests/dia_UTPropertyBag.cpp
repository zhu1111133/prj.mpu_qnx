/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2016-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_PropertyBag.h>
#include "dia_MockPropertyBag.h"
#include <gtest/gtest.h>

#include <limits.h>

using namespace ::testing;

namespace dia {

namespace props {

class UTPropertyBag
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      m_TestObj = std::make_shared<MockPropertyBag>( "TestPropertyBag" );
      ASSERT_NE( nullptr, m_TestObj );
   }

   virtual void TearDown() override
   {
      m_TestObj = nullptr;
   }

protected:

   std::shared_ptr<MockPropertyBag> m_TestObj;
};


TEST_F( UTPropertyBag, open_OK )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->open() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPropertyBag, close_OK )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->close() );
}

// ----------------------------------------------------------------------------------------------------------------- //


TEST_F( UTPropertyBag, isDirty_noParam )
{
   EXPECT_FALSE( m_TestObj->PropertyBag::isDirty() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPropertyBag, flush )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->flush() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace props

} // namespace dia
