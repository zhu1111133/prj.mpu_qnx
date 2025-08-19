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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_Property.h>
#include <dia_utilities.h>

#include <gtest/gtest.h>

#include <limits.h>

#include "utests/mocks/dia_MockPropertyBag.h"
namespace dia {

namespace utils = ukernel::utils;

namespace props {

class TestPropertyBagBase
   : public PropertyBag
{
public:
   TestPropertyBagBase()
      : PropertyBag( "TestPropertyBagBase" )
   {
   }

   tDiaResult open()
   {
      return DIA_FAILED;
   }

   tDiaResult close()
   {
      return DIA_FAILED;
   }

   tDiaResult getProperty( PropertyBagInfo& /*propertyBagInfo*/, uint64_t& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult getProperty( PropertyBagInfo& /*propertyBagInfo*/, std::vector<uint8_t>& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult getProperty( PropertyBagInfo& /*propertyBagInfo*/, std::string& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult setProperty( PropertyBagInfo& /*propertyBagInfo*/, uint64_t const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult setProperty( PropertyBagInfo& /*propertyBagInfo*/, std::vector<uint8_t> const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult setProperty( PropertyBagInfo& /*propertyBagInfo*/, std::string const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   virtual void check()
   {
   }
};

template<class T>
class TestPropertyBag
   : public TestPropertyBagBase
{
public:
   void expectGet( T retGetVal, tDiaResult retResult = DIA_SUCCESS )
   {
      mGetExpected = true;
      mRetGetVal   = retGetVal;
      mRetResult   = retResult;
      DIA_TR_INF( "TestPropertyBag::expectGet(): return retGetVal=%s retCode=%u",
                  utils::toString( retGetVal ).c_str(), retResult );
   }

   void expectSet( T expectedSetVal, tDiaResult retResult = DIA_SUCCESS )
   {
      mSetExpected    = true;
      mExpectedSetVal = expectedSetVal;
      mRetResult      = retResult;
   }

   virtual void check()
   {
      EXPECT_EQ( mGetExpected, mGetCalled );
      EXPECT_EQ( mSetExpected, mSetCalled );

      if( mSetExpected )
      {
         EXPECT_EQ( mExpectedSetVal, mActualSetVal );
      }
   }

   tDiaResult getProperty( PropertyBagInfo& /*propertyBagInfo*/, T& propValue ) override
   {
      mGetCalled = true;
      propValue  = mRetGetVal;
      DIA_TR_INF( "TestPropertyBag::getProperty(): return propValue=%s retCode=%u",
                  utils::toString( propValue ).c_str(), mRetResult );

      return mRetResult;
   }

   tDiaResult setProperty( PropertyBagInfo& /*propertyBagInfo*/, T const& propValue ) override
   {
      mSetCalled    = true;
      mActualSetVal = propValue;
      DIA_TR_INF( "TestPropertyBag::setProperty(): return %u", mRetResult );

      return mRetResult;
   }

   tDiaResult mRetResult      = DIA_SUCCESS;
   bool       mGetExpected    = false;
   bool       mSetExpected    = false;
   bool       mGetCalled      = false;
   bool       mSetCalled      = false;
   T          mRetGetVal      = T();
   T          mExpectedSetVal = T();
   T          mActualSetVal   = T();
};

class UTProperty
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
      mPropertyInfo = PropertyInfo {};
      mProperty     = nullptr;
   }

   virtual void TearDown()
   {
      delete mProperty;
      mProperty = nullptr;
      delete mPropertyBag;
      mPropertyBag = nullptr;
   }

   template<class PROP>
   PROP* createProperty( dia_enPropType propType = DIA_PROP_TYPE_UNKNOWN, uint16_t statusMask = 0U, size_t propSize = 0U )
   {
      mPropertyInfo.mPropKey    = mPropId;
      mPropertyInfo.mPropType   = propType;
      mPropertyInfo.mStatusMask = statusMask;
      mPropertyInfo.mPropSize   = propSize;
      mPropertyInfo.mPropLoc    = mPropLoc;
      mPropertyBag              = new TestPropertyBag<typename PROP::valType>();
      PROP* res = new PROP( mPropId, mPropertyInfo, *mPropertyBag );

      mProperty = res;

      return res;
   }

   template<class T>
   TestPropertyBag<T>* getPropertyBag()
   {
      return ( TestPropertyBag<T>* ) mPropertyBag;
   }

   UID                  mPropId  = 12;
   UID                  mPropLoc = 13;
   PropertyInfo         mPropertyInfo;
   Property*            mProperty    = nullptr;
   TestPropertyBagBase* mPropertyBag = nullptr;
};


//-----------------------------------------------------------------------------

// test empty PropertyString constructor. Just for coverage.
TEST_F( UTProperty, PropertyString_ConstructorDefault )
{
   PropertyString propertyString;
   std::string    str { "TEST" };

   EXPECT_EQ( DIA_FAILED, propertyString.get( str ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>verifyPropertyInfo</dd>
///<dt>Expected result</dt><dd>propertyInfo is ok</dd>
TEST_F( UTProperty, verifyPropertyInfo_Ok )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_U8, SM_NO_STATUS_MASK, 0u, 0x816u, {} };

   EXPECT_TRUE( Property::verifyPropertyInfo( propertyInfo ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>verifyPropertyInfo_Err_PropType</dd>
///<dt>Expected result</dt><dd>propertyInfo is not ok</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_PropType )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_UNKNOWN, SM_NO_STATUS_MASK, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>verifyPropertyInfo_Err_UIntSize: mismatch mPropType and mPropSize</dd>
///<dt>Expected result</dt><dd>error detected: mismatch mPropType(U8) and mPropSize(2)</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_UIntSize )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_U8, SM_NO_STATUS_MASK, 2u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_UIntSize</dd>
///<dt>Expected result</dt><dd>error detected: UInt cannot be SM_ZERO_PADDED</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_UIntZeroPadded )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_U16, SM_ZERO_PADDED, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_UIntVarLen</dd>
///<dt>Expected result</dt><dd>error detected: UInt cannot have variable len</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_UIntVarLen )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_U32, SM_VAR_LEN, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_UIntLeadingZero</dd>
///<dt>Expected result</dt><dd>error detected: UInt cannot have leading zeros</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_UIntLeadingZero )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_U64, SM_LEADING_ZERO, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_VectorInfiniteLenZeroPadded</dd>
///<dt>Expected result</dt><dd>error detected: SM_ZERO_PADDED not defined for Vector</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_VectorInfiniteLenZeroPadded )
{
   PropertyInfo propertyInfo { 0x815, DIA_PROP_TYPE_VECTOR, SM_ZERO_PADDED, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_VectorSM_NO_ZERO_TERM</dd>
///<dt>Expected result</dt><dd>error detected: SM_NO_ZERO_TERM not defined for Vector</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_VectorSM_NO_ZERO_TERM )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_VECTOR, SM_NO_ZERO_TERM, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}

///<dt>Description</dt><dd>verifyPropertyInfo_Err_VectorSM_LEADING_ZERO</dd>
///<dt>Expected result</dt><dd>error detected: SM_LEADING_ZERO not defined for Vector</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_VectorSM_LEADING_ZERO )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_VECTOR, SM_LEADING_ZERO, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}


///<dt>Description</dt><dd>verifyPropertyInfo_Err_StringInfiniteLenLeadingZero</dd>
///<dt>Expected result</dt><dd>error detected: string of undefined len cannot be zero-filled</dd>
TEST_F( UTProperty, verifyPropertyInfo_Err_StringInfiniteLenLeadingZero )
{
   PropertyInfo propertyInfo { 0x815u, DIA_PROP_TYPE_VECTOR, SM_LEADING_ZERO, 0u, 0x816u, {} };

   EXPECT_FALSE( Property::verifyPropertyInfo( propertyInfo ) );
}


//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>UInt_ConstructorDefault</dd>
///<dt>Expected result</dt><dd>PropertyUInt is constructed according to default-parameters</dd>
TEST_F( UTProperty, UInt_ConstructorDefault )
{
   PropertyUInt obj;

   EXPECT_EQ( (uint32_t) DIA_PROP_INVALID_IDENTIFIER, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_UNKNOWN, obj.getType() );
   EXPECT_EQ( 0u, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_UNKNOWN, obj.getLocation() );
}

//-----------------------------------------------------------------------------


///<dt>Description</dt><dd>UInt_ConstructorWithPropertyData</dd>
///<dt>Expected result</dt><dd>PropertyUInt is constructed according to parameters</dd>
TEST_F( UTProperty, UInt_ConstructorWithPropertyData )
{
   MockPropertyBag propertyBag {};
   uint64_t        val;
   PropertyInfo    info { 0x2505u, DIA_PROP_TYPE_U16, 0u, 0u, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &val } };
   PropertyUInt    obj( 0x2505u, info, propertyBag );

   EXPECT_EQ( 0x2505U, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_U16, obj.getType() );
   EXPECT_EQ( 2u, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_RAM, obj.getLocation() );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>UInt_CopyConstructor</dd>
///<dt>Expected result</dt><dd>PropertyUInt is copy-constructed propery-parameter</dd>
TEST_F( UTProperty, UInt_CopyConstructor )
{
   MockPropertyBag propertyBag {};
   uint64_t        val;
   PropertyInfo    info { 0x2505u, DIA_PROP_TYPE_U32, 0u, 4u, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &val } };
   PropertyUInt    obj1( 0x2505u, info, propertyBag );

   // create new object using the copy constructor
   PropertyUInt obj2( obj1 );

   EXPECT_EQ( 0x2505U, obj2.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_U32, obj2.getType() );
   EXPECT_EQ( 4u, obj2.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_RAM, obj2.getLocation() );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>UInt_AssignmentOperator</dd>
///<dt>Expected result</dt><dd>PropertyUInt is assigned according rhs</dd>
TEST_F( UTProperty, UInt_AssignmentOperator )
{
   MockPropertyBag propertyBag {};
   uint64_t        val;
   PropertyInfo    info { 0x2505u, DIA_PROP_TYPE_U64, 0u, 0u, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &val } };
   PropertyUInt    obj1( 0x2505u, info, propertyBag );

   // create new object using the assignment operator
   PropertyUInt obj2 { obj1 };

   EXPECT_EQ( 0x2505U, obj2.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_U64, obj2.getType() );
   EXPECT_EQ( 8, obj2.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_RAM, obj2.getLocation() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_ConstructorDefault</dd>
///<dt>Expected result</dt><dd>PropertyVector is constructed according to default-parameters</dd>
TEST_F( UTProperty, Vector_ConstructorDefault )
{
   PropertyVector obj;

   EXPECT_EQ( (uint32_t) DIA_PROP_INVALID_IDENTIFIER, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_UNKNOWN, obj.getType() );
   EXPECT_EQ( 0u, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_UNKNOWN, obj.getLocation() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_ConstructorWithPropertyData</dd>
///<dt>Expected result</dt><dd>PropertyVector is constructed according to parameters</dd>
TEST_F( UTProperty, Vector_ConstructorWithPropertyData )
{
   MockPropertyBag      propertyBag {};
   std::vector<uint8_t> val { 1u, 2u, 3u };
   PropertyInfo         info { 0x2505u, DIA_PROP_TYPE_VECTOR, 0u, 3u, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &val } };
   PropertyVector       obj( 0x2505u, info, propertyBag );

   EXPECT_EQ( 0x2505U, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_VECTOR, obj.getType() );
   EXPECT_EQ( 3u, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_RAM, obj.getLocation() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_ConstructorDefault</dd>
///<dt>Expected result</dt><dd>PropertyString is constructed according to default-parameters</dd>
TEST_F( UTProperty, String_ConstructorDefault )
{
   PropertyVector obj;

   EXPECT_EQ( (uint32_t) DIA_PROP_INVALID_IDENTIFIER, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_UNKNOWN, obj.getType() );
   EXPECT_EQ( 0u, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_UNKNOWN, obj.getLocation() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_ConstructorWithPropertyData</dd>
///<dt>Expected result</dt><dd>PropertyString is constructed according to parameters</dd>
TEST_F( UTProperty, String_ConstructorWithPropertyData )
{
   MockPropertyBag      propertyBag {};
   std::vector<uint8_t> val;
   PropertyInfo         info { 0x2505u, DIA_PROP_TYPE_STRING, 0u, 1966u, DIA_C_UID_PROPBAG_RAM, { (uint64_t) &val } };
   PropertyVector       obj( 0x2505u, info, propertyBag );

   EXPECT_EQ( 0x2505U, obj.getID() );
   EXPECT_EQ( DIA_PROP_TYPE_STRING, obj.getType() );
   EXPECT_EQ( 1966U, obj.getSize() );
   EXPECT_EQ( DIA_C_UID_PROPBAG_RAM, obj.getLocation() );
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU8</dd>
///<dt>Expected result</dt><dd>get() returns success and expected value</dd>
TEST_F( UTProperty, UInt_GetU8 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 42u };
   ValType gotVal { 0u };

   propertyBag->expectGet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU16</dd>
///<dt>Expected result</dt><dd>get() returns success and expected value</dd>
TEST_F( UTProperty, UInt_GetU16 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U16 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xFFFFu };
   ValType gotVal { 0u };

   propertyBag->expectGet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU32</dd>
///<dt>Expected result</dt><dd>get() returns success and expected value</dd>
TEST_F( UTProperty, UInt_GetU32 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xF000FFFFu };
   ValType gotVal { 0u };

   propertyBag->expectGet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU64</dd>
///<dt>Expected result</dt><dd>get() returns success and expected value</dd>
TEST_F( UTProperty, UInt_GetU64 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U64 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xF2345678F000FFFFllu };
   ValType gotVal { 0u };

   propertyBag->expectGet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU8_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>get() returns failure and expected value 0</dd>
TEST_F( UTProperty, UInt_GetU8_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0u };
   ValType bagVal { 0x100u };
   ValType gotVal { 42u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU16_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>get() returns failure and expected value 0</dd>
TEST_F( UTProperty, UInt_GetU16_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U16 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0u };
   ValType bagVal { 0x10000u };
   ValType gotVal { 42u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetU32_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>get() returns failure and expected value 0</dd>
TEST_F( UTProperty, UInt_GetU32_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0u };
   ValType bagVal { 0x100000000u };
   ValType gotVal { 42u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetUInt_Err_Bag</dd>
///<dt>Expected result</dt><dd>get() returns failure and expected value 0</dd>
TEST_F( UTProperty, UInt_GetUInt_Err_Bag )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0u };
   ValType bagVal { 0xFFu };
   ValType gotVal { 42u };

   propertyBag->expectGet( bagVal, DIA_E_NOT_AVAILABLE );
   EXPECT_EQ( DIA_FAILED, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetUInt_AsVector</dd>
///<dt>Expected result</dt><dd>get() returns success and writes expected vector</dd>
TEST_F( UTProperty, UInt_GetUInt_AsVector )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { 0x12u, 0x34u, 0x56u, 0x78u };
   ValType              bagVal { 0x12345678u };
   std::vector<uint8_t> gotVal;

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetUInt_AsVector_Err</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes empty vector</dd>
TEST_F( UTProperty, UInt_GetUInt_AsVector_Err )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { 0x12345678u };
   std::vector<uint8_t> gotVal { 0x12u, 0x34u, 0x56u, 0x78u };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetUInt_AsString</dd>
///<dt>Expected result</dt><dd>get() returns success and writes number as string</dd>
TEST_F( UTProperty, UInt_GetUInt_AsString )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string wantVal { "12345678" };
   ValType     bagVal { 12345678u };
   std::string gotVal;

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_GetUInt_AsString_Err</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes string</dd>
TEST_F( UTProperty, UInt_GetUInt_AsString_Err )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string wantVal;
   ValType     bagVal { 12345678u };
   std::string gotVal { "12345678" };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU8</dd>
///<dt>Expected result</dt><dd>set() returns success and call property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetU8 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 42u };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU16</dd>
///<dt>Expected result</dt><dd>set() returns success and call property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetU16 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U16 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xF00Fu };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU32</dd>
///<dt>Expected result</dt><dd>set() returns success and call property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetU32 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xFFFFFFFFu };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU64</dd>
///<dt>Expected result</dt><dd>set() returns success and call property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetU64 )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U64 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xFFFFFFFF1234567Full };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU8_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetU8_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0x100u };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU16_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetU16_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U16 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0x10000u };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU32_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetU32_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0x100000000u };

   EXPECT_EQ( DIA_E_INVALID_LENGTH, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetU8_Err_Bag</dd>
///<dt>Expected result</dt><dd>set() returns failure</dd>
TEST_F( UTProperty, UInt_SetU8_Err_Bag )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto    property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto    propertyBag { getPropertyBag<ValType>() };
   ValType wantVal { 0xFFu };

   propertyBag->expectSet( wantVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( wantVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromVector</dd>
///<dt>Expected result</dt><dd>set() returns success and call property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetUInt_FromVector )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   ValType              wantVal { 0x123456u };
   std::vector<uint8_t> inVal { 0x12u, 0x34u, 0x56u };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromVector_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetUInt_FromVector_Err_TooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x12u, 0x34u, 0x44u, 0x67u, 0x01u };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromStringDec</dd>
///<dt>Expected result</dt><dd>set() returns success and calls property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetUInt_FromStringDec )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   ValType     wantVal { 0xFFu };
   std::string inVal { "255" };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromStringHex</dd>
///<dt>Expected result</dt><dd>set() returns success and calls property-bag accordingly</dd>
TEST_F( UTProperty, UInt_SetUInt_FromStringHex )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   ValType     wantVal { 0xAABBCCDDu };
   std::string inVal { "0xAABBCCDD" };

   propertyBag->expectSet( wantVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromString_ErrBag</dd>
///<dt>Expected result</dt><dd>set() returns failure</dd>
TEST_F( UTProperty, UInt_SetUInt_FromString_ErrBag )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   ValType     wantVal { 0xFFu };
   std::string inVal { "255" };

   propertyBag->expectSet( wantVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromString_ErrTooLarge</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetUInt_FromString_ErrTooLarge )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U8 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "0x100" };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>UInt_SetUInt_FromString_ErrNotANumber</dd>
///<dt>Expected result</dt><dd>set() returns failure and does not call property-bag</dd>
TEST_F( UTProperty, UInt_SetUInt_FromString_ErrNotANumber )
{
   typedef PropertyUInt     PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_U32 ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "x10" };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsU8</dd>
///<dt>Expected result</dt><dd>get() returns success and writes value accordingly</dd>
TEST_F( UTProperty, Vector_Get_AsU8 )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 1u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0x12 };
   ValType  bagVal { 0x12 };
   uint64_t gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsVector</dd>
///<dt>Expected result</dt><dd>get() returns success and writes value accordingly</dd>
TEST_F( UTProperty, Vector_Get_AsVector )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { 0x12u, 0x34u, 0x33u };
   ValType              bagVal { wantVal };
   std::vector<uint8_t> gotVal {};

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsVectorZeroPadded</dd>
///<dt>Expected result</dt><dd>get() returns success and writes value accordingly</dd>
TEST_F( UTProperty, Vector_Get_AsVectorZeroPadded )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_ZERO_PADDED, 6u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { 0x12u, 0x34u, 0x33u, 0x00u, 0x00u, 0x00u };
   ValType              bagVal { 0x12u, 0x34u, 0x33u };
   std::vector<uint8_t> gotVal { wantVal };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsString</dd>
///<dt>Expected result</dt><dd>get() returns success and writes value accordingly</dd>
TEST_F( UTProperty, Vector_Get_AsString )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string wantVal { "123456" };
   ValType     bagVal { 0x12u, 0x34u, 0x56u };
   std::string gotVal {};

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsUInt_ErrNotUIntLen (use len 3, but only 1,2,4,8 are valid)</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes empty value 0</dd>
TEST_F( UTProperty, Vector_Get_AsUInt_ErrNotUIntLen )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 3u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0u };
   ValType  bagVal { 0x12u, 0x34u, 0x56u };
   uint64_t gotVal { 1u };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsUInt_ErrBagSize</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes value 0</dd>
TEST_F( UTProperty, Vector_Get_AsUInt_ErrBagSize )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 4u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0u };
   ValType  bagVal { 0x12u, 0x34u };
   uint64_t gotVal { 1u };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsUInt_ErrBagRetCode</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes value 0</dd>
TEST_F( UTProperty, Vector_Get_AsUInt_ErrBagRetCode )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 2u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0u };
   ValType  bagVal { 0x12u, 0x34u };
   uint64_t gotVal { 1u };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsVector_ErrBag</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes empty vector</dd>
TEST_F( UTProperty, Vector_Get_AsVector_ErrBag )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 0u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { 0x12u, 0x34u };
   std::vector<uint8_t> gotVal { 1u };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsVector_ErrFixedLen</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes empty vector</dd>
TEST_F( UTProperty, Vector_Get_AsVector_ErrFixedLen )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 3u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { 0x12u, 0x34u };
   std::vector<uint8_t> gotVal { 1 };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Get_AsVector_ErrBag</dd>
///<dt>Expected result</dt><dd>get() returns failure and writes empty vector</dd>
TEST_F( UTProperty, Vector_Get_AsString_ErrBag )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 0u ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string wantVal { "" };
   ValType     bagVal { 0x12u, 0x34u };
   std::string gotVal { "dont show" };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU8</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromU8 )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 1u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t inVal { 42u };
   ValType  bagVal { 42u };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromVector</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromVector )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x34u, 0x55u };
   ValType              bagVal { inVal };

   propertyBag->expectSet( inVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( bagVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromVectorAddZerorPadding</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromVectorAddZerorPadding )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_ZERO_PADDED, 4u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x34u, 0x55u };
   ValType              bagVal { 0x34u, 0x55u, 0x00u, 0x00u };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString (string interpreted as hex)</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromString )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "1234" };
   ValType     bagVal { 0x12u, 0x34u };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString0x (string starting with 0x interpreted as hex)</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromString0x )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "0x1234" };
   ValType     bagVal { 0x12u, 0x34u };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString0X (string starting with 0X interpreted as hex)</dd>
///<dt>Expected result</dt><dd>get() returns success and writes vector accordingly</dd>
TEST_F( UTProperty, Vector_Set_FromString0X )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "0X1234" };
   ValType     bagVal { 0x12u, 0x34u };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU8_ErrBag</dd>
///<dt>Expected result</dt><dd>get() returns failure</dd>
TEST_F( UTProperty, Vector_Set_FromU8_ErrBag )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 1u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t inVal { 42u };
   ValType  bagVal { 42u };

   propertyBag->expectSet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU8_ErrNotUIntLen (len=3, valid are 1,2,4,8)</dd>
///<dt>Expected result</dt><dd>get() returns failure and does not call bag</dd>
TEST_F( UTProperty, Vector_Set_FromU8_ErrNotUIntLen )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 3u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t inVal { 0x1234u };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU64_Err_TooLarge</dd>
///<dt>Expected result</dt><dd>get() returns failure and does not call bag</dd>
TEST_F( UTProperty, Vector_Set_FromU64_Err_TooLarge )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 4u ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t inVal { 0x100000000llu };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU64_ErrBag</dd>
///<dt>Expected result</dt><dd>get() returns failure</dd>
TEST_F( UTProperty, Vector_Set_FromVector_ErrBag )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x12u, 0x23u };
   ValType              bagVal { inVal };

   propertyBag->expectSet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU64_Err_WrongLen</dd>
///<dt>Expected result</dt><dd>get() returns failure and does not call bag</dd>
TEST_F( UTProperty, Vector_Set_FromVector_Err_WrongLen )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 4u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x12u, 0x23u, 0x33u, 0x44u, 0xffu };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromU64_Err_ReadOnly</dd>
///<dt>Expected result</dt><dd>get() returns failure and does not call bag</dd>
TEST_F( UTProperty, Vector_Set_FromVector_Err_ReadOnly )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_READ_ONLY ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { 0x12u, 0x23u, 0x33u, 0x44u, 0xffu };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString_ErrBag</dd>
///<dt>Expected result</dt><dd>get() returns failure</dd>
TEST_F( UTProperty, Vector_Set_FromString_ErrBag )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "0x010203ff" };
   ValType     bagVal { 0x01u, 0x02u, 0x03u, 0xffu };

   propertyBag->expectSet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString_NotAHexString</dd>
///<dt>Expected result</dt><dd>get() returns failure, bag not called</dd>
TEST_F( UTProperty, Vector_Set_FromString_Err_NotAHexString )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "010203fg" };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>Vector_Set_FromString_Err_TooLong</dd>
///<dt>Expected result</dt><dd>get() returns failure, bag not called</dd>
TEST_F( UTProperty, Vector_Set_FromString_Err_TooLong )
{
   typedef PropertyVector   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 3u ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string inVal { "010203ff" };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsU64</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsU64 )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 1234u };
   ValType  bagVal { "1234" };
   uint64_t gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsVector</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsVector )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { '1', '2', '3', '4', 0u };
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_FixedNoTermination</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsVector_FixedNoTermination )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING, SM_NO_ZERO_TERM, 4u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { '1', '2', '3', '4' };
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_FixedLeadingZero</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsVector_FixedLeadingZero )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING, SM_LEADING_ZERO, 7u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { '0', '0', '1', '2', '3', '4', 0u };
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_FixedLeadingZeroNoTermination</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsVector_FixedLeadingZeroNoTermination )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING, SM_LEADING_ZERO | SM_NO_ZERO_TERM, 7 ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal { '0', '0', '0', '1', '2', '3', '4' };
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { 0u };

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsString</dd>
///<dt>Expected result</dt><dd>get() returns success, val is written accordingly</dd>
TEST_F( UTProperty, String_Get_AsString )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto        property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto        propertyBag { getPropertyBag<ValType>() };
   std::string wantVal { "Hello World" };
   ValType     bagVal { wantVal };
   std::string gotVal;

   propertyBag->expectGet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsU64_Err_Bag</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is set to 0</dd>
TEST_F( UTProperty, String_Get_AsU64_Err_Bag )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0u };
   ValType  bagVal { "1234" };
   uint64_t gotVal { 1234u };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsU64_Err_NotANumber</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is set to 0</dd>
TEST_F( UTProperty, String_Get_AsU64_Err_NotANumber )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t wantVal { 0u };
   ValType  bagVal { "123x" };
   uint64_t gotVal { 1234u };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsVector_Err_Bag</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is set cleared</dd>
TEST_F( UTProperty, String_Get_AsVector_Err_Bag )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { '1', '2', '3', '4' };

   propertyBag->expectGet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsVector_Err_FixedLen</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is set cleared</dd>
TEST_F( UTProperty, String_Get_AsVector_Err_FixedLen )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING, 0u, 6u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { '1', '2', '3', '4' };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Get_AsVector_Err_VarLenExceeded</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is set cleared</dd>
TEST_F( UTProperty, String_Get_AsVector_Err_VarLenExceeded )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_STRING, SM_VAR_LEN, 3u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> wantVal {};
   ValType              bagVal { "1234" };
   std::vector<uint8_t> gotVal { '1', '2', '3', '4' };

   propertyBag->expectGet( bagVal );
   EXPECT_NE( DIA_SUCCESS, property->get( gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromU8</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromU8 )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto     property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto     propertyBag { getPropertyBag<ValType>() };
   uint64_t inVal { 42u };
   ValType  bagVal { "42" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}


//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromVector )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k', 0u };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_VarLen</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromVector_VarLen )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_VAR_LEN, 30u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k', 0u };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_NoZeroTermFixedLen</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromVector_NoZeroTermFixedLen )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_NO_ZERO_TERM, 5u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_NoZeroTerm</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromVector_NoZeroTerm )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_NO_ZERO_TERM ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_ZeroPadded</dd>
///<dt>Expected result</dt><dd>get() returns success, val is set accordingly</dd>
TEST_F( UTProperty, String_Set_FromVector_ZeroPadded )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_ZERO_PADDED, 10u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal );
   EXPECT_EQ( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_Err_Bag</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is cleared</dd>
TEST_F( UTProperty, String_Set_FromVector_Err_Bag )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k', 0u };
   ValType              bagVal { "1234k" };

   propertyBag->expectSet( bagVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_Err_FixedLen</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is cleared</dd>
TEST_F( UTProperty, String_Set_FromVector_Err_FixedLen )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, 0u, 3u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_Err_VarLenExceed</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is cleared</dd>
TEST_F( UTProperty, String_Set_FromVector_Err_VarLenExceed )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR, SM_VAR_LEN, 4u ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>String_Set_FromVector_Err_MissingZeroTerm</dd>
///<dt>Expected result</dt><dd>get() returns failure, val is cleared</dd>
TEST_F( UTProperty, String_Set_FromVector_Err_MissingZeroTerm )
{
   typedef PropertyString   PType;
   typedef PType::valType   ValType;
   auto                 property { createProperty<PType>( DIA_PROP_TYPE_VECTOR ) };
   auto                 propertyBag { getPropertyBag<ValType>() };
   std::vector<uint8_t> inVal { '1', '2', '3', '4', 'k' };

   EXPECT_NE( DIA_SUCCESS, property->set( inVal ) );
   propertyBag->check();
}

//-----------------------------------------------------------------------------

// This test is for coverage of PropertyBagInfoHolder::PropertyBagInfoHolder( PropertyBagInfo const& PropertyBagInfo )
// It is not possible to create a PropertyBagInfo with an invalid property type but the constructor is called
// by the PropertyBagInfoHolder constructor. This test just checks that it does not throw an exception.
TEST_F( UTProperty, PropertyBagInfoHolder_Constructor )
{
   PropertyBagInfo       info { DIA_PROP_TYPE_VECTOR, 0U, 0U };
   PropertyBagInfoHolder holder { info };
}

//-----------------------------------------------------------------------------

// test that the functions of DefaultPropertyBag return DIA_FAILED. Just for coverage.
TEST_F( UTProperty, DefaultPropertyBag_DefaultFunctions_return_DIA_FAILED )
{
   DefaultPropertyBag defaultPropertyBag;

   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.open() );
   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.close() );

   PropertyBagInfo propertyBagInfo;
   uint64_t        propValue { 0U };

   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.getProperty( propertyBagInfo, propValue ) );

   std::vector<uint8_t> propVec {};

   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.getProperty( propertyBagInfo, propVec ) );

   std::string propString { "" };

   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.getProperty( propertyBagInfo, propString ) );

   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.setProperty( propertyBagInfo, propValue ) );
   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.setProperty( propertyBagInfo, propVec ) );
   EXPECT_EQ( DIA_FAILED, defaultPropertyBag.setProperty( propertyBagInfo, propString ) );
}

//-----------------------------------------------------------------------------

// test operator= of Property class
TEST_F( UTProperty, Property_operator_assign )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;
   PropertyUInt       property1( propId, propertyInfo, propertyBag );
   PropertyUInt       property2;

   EXPECT_NE( property1.getID(), property2.getID() );
   property2 = property1;

   EXPECT_EQ( property1.getID(), property2.getID() );
   property1 = property1;
   EXPECT_EQ( property1.getID(), property2.getID() );
}

//-----------------------------------------------------------------------------

// test getUIntSize() of Property class
TEST_F( UTProperty, Property_getUintSize )
{
   class MockProperty
      : public Property
   {
public:
      MockProperty( uint32_t f_id, PropertyInfo& f_info, PropertyBag& f_bag )
         : Property( f_id, f_info, f_bag )
      {
      }

      static size_t getUIntSize( PropertyInfo const& info )
      {
         return Property::getUIntSize( info );
      }
   };

   PropertyInfo propertyInfo;

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_UNKNOWN;
   EXPECT_EQ( 0U, MockProperty::getUIntSize( propertyInfo ) );

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_U8;
   EXPECT_EQ( 1U, MockProperty::getUIntSize( propertyInfo ) );

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_U16;
   EXPECT_EQ( 2U, MockProperty::getUIntSize( propertyInfo ) );

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_U32;
   EXPECT_EQ( 4U, MockProperty::getUIntSize( propertyInfo ) );

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_U64;
   EXPECT_EQ( 8U, MockProperty::getUIntSize( propertyInfo ) );

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_VECTOR;
   EXPECT_EQ( 0U, MockProperty::getUIntSize( propertyInfo ) );
}

//-----------------------------------------------------------------------------

// test getFixedSize() of Property class
TEST_F( UTProperty, Property_getFixedSize_InvalidParameter )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;

   propertyInfo.mPropType = dia_enPropType::DIA_PROP_TYPE_COUNT;
   PropertyUInt property( propId, propertyInfo, propertyBag );

   EXPECT_EQ( 0U, property.getFixedSize() );
}

//-----------------------------------------------------------------------------

// test getSize() of PropertyString class
TEST_F( UTProperty, Property_getSize_StringType_StatusMask_0xFFFF )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;

   propertyInfo.mPropType   = dia_enPropType::DIA_PROP_TYPE_STRING;
   propertyInfo.mStatusMask = 0xFFFFU;
   PropertyString property( propId, propertyInfo, propertyBag );

   EXPECT_EQ( 0U, property.getSize() );
}

//-----------------------------------------------------------------------------

// test getFixedSize() of PropertyString class
TEST_F( UTProperty, Property_getFixedSize_StringType_StatusMask_0 )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;
   size_t             propSize { 4U };

   propertyInfo.mPropType   = dia_enPropType::DIA_PROP_TYPE_STRING;
   propertyInfo.mStatusMask = 0U;
   propertyInfo.mPropSize   = propSize;
   PropertyString property( propId, propertyInfo, propertyBag );

   EXPECT_EQ( propSize, property.getSize() );
}

//-----------------------------------------------------------------------------

// test verifyPropertyInfo() of PropertyVector class
TEST_F( UTProperty, Property_verifyPropertyInfo_Vector )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;

   propertyInfo.mPropType   = dia_enPropType::DIA_PROP_TYPE_VECTOR;
   propertyInfo.mStatusMask = 0U;
   PropertyVector propertyVec( propId, propertyInfo, propertyBag );

   EXPECT_TRUE( propertyVec.verifyPropertyInfo( propertyInfo ) );
}

//-----------------------------------------------------------------------------

// test verifyPropertyInfo() of PropertyString class
TEST_F( UTProperty, Property_verifyPropertyInfo_String )
{
   uint32_t           propId { 3U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;

   propertyInfo.mPropType   = dia_enPropType::DIA_PROP_TYPE_STRING;
   propertyInfo.mStatusMask = 0U;
   PropertyString propertyString( propId, propertyInfo, propertyBag );

   EXPECT_TRUE( propertyString.verifyPropertyInfo( propertyInfo ) );

   propertyInfo.mStatusMask = 0xFFFFU;
   propertyInfo.mPropSize   = 0U;
   PropertyString propertyStringInvalid( propId, propertyInfo, propertyBag );

   EXPECT_FALSE( propertyStringInvalid.verifyPropertyInfo( propertyInfo ) );
}

} // namespace props

} // namespace dia
