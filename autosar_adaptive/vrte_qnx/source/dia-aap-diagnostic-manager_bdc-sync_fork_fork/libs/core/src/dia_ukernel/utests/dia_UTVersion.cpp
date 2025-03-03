/*!
 * \file
 *
 * \brief      Unit tests for class ukernel::Version
 *
 * \details    Unit tests for class ukernel::Version
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <memory>

#include "gtest/gtest.h"

#include <dia_Version.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

class UTVersion
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Version> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTVersion::SetUp()
{
   m_TestObj = std::make_shared<Version>( 1U, 2U, 3U );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTVersion::TearDown()
{
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Create new Version object from another one.
///
/// Expected result:
///    Version variables should be equal.
TEST_F( UTVersion, constructor )
{
   Version l_TestObj1( 10U, 20U, 30U );
   Version l_TestObj2( l_TestObj1 );

   ASSERT_EQ( l_TestObj1, l_TestObj2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Compare equal versions.
///
/// Expected result:
///    Test function compare two version vars.
TEST_F( UTVersion, compare_withMethods )
{
   auto l_TestObj = std::make_shared<Version>( 1U, 2U, 3U );

   ASSERT_EQ( l_TestObj->getMajor(), m_TestObj->getMajor() );
   ASSERT_EQ( l_TestObj->getMinor(), m_TestObj->getMinor() );
   ASSERT_EQ( l_TestObj->getPatch(), m_TestObj->getPatch() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Compare different versions.
///
/// Expected result:
///    Test function compare two different version vars.
TEST_F( UTVersion, compare_withMethodsDifferentVersions )
{
   auto l_TestObj = std::make_shared<Version>( 10U, 20U, 30U );

   ASSERT_NE( l_TestObj->getMajor(), m_TestObj->getMajor() );
   ASSERT_NE( l_TestObj->getMinor(), m_TestObj->getMinor() );
   ASSERT_NE( l_TestObj->getPatch(), m_TestObj->getPatch() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Compare equal versions.
///
/// Expected result:
///    Test function compare two version vars.
TEST_F( UTVersion, compareOperator_equal )
{
   Version l_TestObj1( 10U, 20U, 30U );
   Version l_TestObj2( 10U, 20U, 30U );

   ASSERT_EQ( l_TestObj1, l_TestObj2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Compare different versions.
///
/// Expected result:
///    Test function compare two different version vars.
TEST_F( UTVersion, compareOperator_greater )
{
   Version l_TestObj1( 1U, 2U, 3U );
   Version l_TestObj2( 1U, 2U, 4U );
   Version l_TestObj3( 1U, 3U, 3U );
   Version l_TestObj4( 2U, 2U, 3U );

   ASSERT_LT( l_TestObj1, l_TestObj2 );
   ASSERT_LT( l_TestObj1, l_TestObj3 );
   ASSERT_LT( l_TestObj1, l_TestObj4 );

   ASSERT_LT( l_TestObj2, l_TestObj3 );
   ASSERT_LT( l_TestObj2, l_TestObj4 );

   ASSERT_LT( l_TestObj3, l_TestObj4 );

   ASSERT_TRUE( l_TestObj1 < l_TestObj2 );
   ASSERT_FALSE( l_TestObj1 > l_TestObj2 );
   ASSERT_TRUE( l_TestObj1 <= l_TestObj2 );
   ASSERT_TRUE( l_TestObj1 != l_TestObj2 );

   ASSERT_TRUE( l_TestObj2 > l_TestObj1 );
   ASSERT_FALSE( l_TestObj2 < l_TestObj1 );
   ASSERT_TRUE( l_TestObj2 >= l_TestObj1 );

   ASSERT_TRUE( l_TestObj1 == l_TestObj1 );

   ASSERT_TRUE( l_TestObj4 > l_TestObj1 );
   ASSERT_TRUE( l_TestObj3 > l_TestObj1 );
   ASSERT_TRUE( l_TestObj1 < l_TestObj4 );
   ASSERT_TRUE( l_TestObj1 < l_TestObj3 );
   ASSERT_FALSE( l_TestObj1 >= l_TestObj4 );
   ASSERT_FALSE( l_TestObj1 >= l_TestObj3 );
   ASSERT_FALSE( l_TestObj1 >= l_TestObj2 );
   ASSERT_FALSE( l_TestObj1 != l_TestObj1 );
   ASSERT_FALSE( l_TestObj1 == l_TestObj3 );
   ASSERT_FALSE( l_TestObj3 <= l_TestObj1 );
   ASSERT_FALSE( l_TestObj4 <= l_TestObj1 );
   ASSERT_FALSE( l_TestObj2 <= l_TestObj1 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Use assign operator.
///
/// Expected result:
///    Afterwards, Version variables should be equal.
TEST_F( UTVersion, assignOperator )
{
   Version l_TestObj1( 1U, 2U, 3U );
   Version l_TestObj2( 10U, 20U, 30U );

   ASSERT_NE( l_TestObj1, l_TestObj2 );
   l_TestObj1 = l_TestObj2;
   ASSERT_EQ( l_TestObj1, l_TestObj2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
