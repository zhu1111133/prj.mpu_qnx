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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_MockPropertyManager.h>

#include <dia_PropertyNotifier.h>
#include <gtest/gtest.h>

using namespace ::testing;

namespace dia {

namespace props {

class TestPropertyNotifier
   : public PropertyNotifier
{
public:
   TestPropertyNotifier( std::string const& f_Name )
      : PropertyNotifier( f_Name.c_str() )
   {
   }

   tDiaResult onPropertyUpdate( uint32_t /*propID*/ ) override
   {
      ++mNumUpdates;

      return DIA_SUCCESS;
   }

public:
   uint32_t mNumUpdates { 0 };
};

//-----------------------------------------------------------------------------

class UTPropertyNotifier
   : public ::testing::Test
{
public:
   bool isInVector( UID id, std::vector<UID> const& ids )
   {
      auto iter { std::find( ids.begin(), ids.end(), id ) };

      return iter != ids.end();
   }

protected:
   virtual void SetUp() override
   {
   }

   virtual void TearDown() override
   {
   }
};

//-----------------------------------------------------------------------------


TEST_F( UTPropertyNotifier, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   TestPropertyNotifier propNotifier( "MyTestNotifier" );

   ASSERT_EQ( "MyTestNotifier", propNotifier.getName() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>add remove and query property.</dd>
///<dt>Expected result</dt><dd>query properties reflects the currently added properties</dd>
TEST_F( UTPropertyNotifier, AddRemoveQuery )
{
   TestPropertyNotifier propNotifier( "MyTestNotifier" );

   // notifier should hold no properties
   ASSERT_FALSE( propNotifier.queryProperty( 42u ) );
   std::vector<UID> props;

   propNotifier.getProperties( props );
   ASSERT_EQ( (size_t) 0u, props.size() );

   // add property 42
   ASSERT_EQ( DIA_SUCCESS, propNotifier.addProperty( 42u ) );
   ASSERT_TRUE( propNotifier.queryProperty( 42u ) );
   propNotifier.getProperties( props );
   ASSERT_EQ( (size_t) 1u, props.size() );
   ASSERT_TRUE( isInVector( 42u, props ) );

   // try to remove not existing prop
   ASSERT_EQ( DIA_E_KEY_NOT_FOUND, propNotifier.removeProperty( 43u ) );
   ASSERT_TRUE( propNotifier.queryProperty( 42u ) );

   // remove existing prop
   ASSERT_EQ( DIA_SUCCESS, propNotifier.removeProperty( 42u ) );
   ASSERT_FALSE( propNotifier.queryProperty( 42u ) );
   propNotifier.getProperties( props );
   ASSERT_EQ( (size_t) 0, props.size() );
}

} // namespace props

} // namespace dia
