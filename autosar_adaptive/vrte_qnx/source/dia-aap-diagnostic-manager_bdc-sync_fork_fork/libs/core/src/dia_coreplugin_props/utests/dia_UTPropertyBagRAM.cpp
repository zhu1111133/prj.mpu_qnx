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
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_PropertyBagRAM.h>
#include <dia_utilities.h>
#include <dia_UTHelpers.h>
#include <gtest/gtest.h>

#include <limits.h>

using namespace ::testing;

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

class UTPropertyBagRAM
   : public ::testing::Test
{
protected:
   virtual void SetUp() override
   {
      DIA_TR_INF( "UTPropertyBagRAM::SetUp" );

      ukernel::ut::setRawData( mRawData100, 100U );
      mPropertyBagInfo[0u] = 0u;
   }

   virtual void TearDown( void ) override
   {
   }

   template<class T>
   void makePropertyBagInfo( T& val )
   {
      mPropertyBagInfo[0u] = reinterpret_cast<uint64_t>( &val );
   }

protected:
   std::vector<uint8_t> mRawData100;
   PropertyBagInfo      mPropertyBagInfo { 0ull };
};

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>getProperty: Error because PropertyBagInfo is missing (for all types)</dd>
///<dt>Expected result</dt><dd>return failure, value cleared or set to 0</dd>
TEST_F( UTPropertyBagRAM, Err_Get_Nullptr )
{
   PropertyBagRAM propBag;

   uint64_t             gotU64 { 42U };
   std::vector<uint8_t> gotVector { 1U, 4U, 5U };
   std::string          gotString { "should not be there" };

   mPropertyBagInfo[0U] = 0U;

   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotU64 ) );
   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotVector ) );
   ASSERT_NE( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotString ) );

   ASSERT_EQ( 0U, gotU64 );
   ASSERT_EQ( 0U, gotVector.size() );
   ASSERT_EQ( 0U, gotString.size() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>setProperty: Error because PropertyBagInfo is missing (for all types)</dd>
///<dt>Expected result</dt><dd>return failure, value cleared or set to 0</dd>
TEST_F( UTPropertyBagRAM, Err_Set_Nullptr )
{
   PropertyBagRAM propBag;

   uint64_t             wantU64 { 42U };
   std::vector<uint8_t> wantVector { 1U, 4U, 5U };
   std::string          wantString { "should not be there" };

   mPropertyBagInfo[0U] = 0U;

   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantU64 ) );
   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantVector ) );
   ASSERT_NE( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantString ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyU64_OK</dd>
///<dt>Expected result</dt><dd>return success, provide correct value</dd>
TEST_F( UTPropertyBagRAM, GetPropertyU64_OK )
{
   PropertyBagRAM propBag;
   uint64_t       wantVal = 42U;

   makePropertyBagInfo( wantVal );

   uint64_t gotVal { 0U };

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotVal ) );

   //check content
   ASSERT_EQ( wantVal, gotVal );
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyVector_OK</dd>
///<dt>Expected result</dt><dd>return success, provide correct value</dd>
TEST_F( UTPropertyBagRAM, GetPropertyVector_OK )
{
   PropertyBagRAM       propBag;
   std::vector<uint8_t> wantVal { mRawData100 };
   std::vector<uint8_t> gotVal { mRawData100 };

   makePropertyBagInfo( wantVal );

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotVal ) );

   //check content
   ASSERT_EQ( wantVal, gotVal );
}
//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>GetPropertyString_OK</dd>
///<dt>Expected result</dt><dd>return success, provide correct value</dd>
TEST_F( UTPropertyBagRAM, GetPropertyString_OK )
{
   PropertyBagRAM propBag;
   std::string    wantVal { "Hallo Wald" };
   std::string    gotVal;

   makePropertyBagInfo( wantVal );

   ASSERT_EQ( DIA_SUCCESS, propBag.getProperty( mPropertyBagInfo, gotVal ) );

   //check content
   ASSERT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyU64_OK</dd>
///<dt>Expected result</dt><dd>return success, set RAM with correct value</dd>
TEST_F( UTPropertyBagRAM, SetPropertyU64_OK )
{
   PropertyBagRAM propBag;
   uint64_t       ramVal  = 43U;
   uint64_t       wantVal = 42U;

   makePropertyBagInfo( ramVal );

   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantVal ) );

   //check content
   ASSERT_EQ( wantVal, ramVal );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyVector_OK</dd>
///<dt>Expected result</dt><dd>return success, set RAM with correct value</dd>
TEST_F( UTPropertyBagRAM, SetPropertyVector_OK )
{
   PropertyBagRAM       propBag;
   std::vector<uint8_t> ramVal { 1U, 3U, 4U };
   std::vector<uint8_t> wantVal { mRawData100 };

   makePropertyBagInfo( ramVal );

   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantVal ) );

   //check content
   ASSERT_EQ( wantVal, ramVal );
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>SetPropertyString_OK</dd>
///<dt>Expected result</dt><dd>return success, set RAM with correct value</dd>
TEST_F( UTPropertyBagRAM, SetPropertyString_OK )
{
   PropertyBagRAM propBag;
   std::string    ramVal  = "Hello World";
   std::string    wantVal = "Bye";

   makePropertyBagInfo( ramVal );

   ASSERT_EQ( DIA_SUCCESS, propBag.setProperty( mPropertyBagInfo, wantVal ) );

   //check content
   ASSERT_EQ( wantVal, ramVal );
}

} // namespace props

} // namespace dia
