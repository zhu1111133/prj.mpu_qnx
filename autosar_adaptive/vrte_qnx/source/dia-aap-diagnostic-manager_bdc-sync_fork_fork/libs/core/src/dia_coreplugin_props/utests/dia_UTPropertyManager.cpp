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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Property.h>
#include <dia_utilities.h>
#include "dia_PropertyManager.h"
#include "dia_PropertyNotifier.h"
#include "utests/mocks/dia_MockPropertyBag.h"

// 3rd library headers
#include <gmock/gmock.h>
#include <gtest/gtest.h>

// C++ standard library headers
#include <limits.h>


using namespace ::testing;

namespace dia {

namespace props {

namespace {

static std::string mDefaultPropertyName { "DefaultProperty" };
static UID         mDefaultPropId { ukernel::getHashCodeFromString( mDefaultPropertyName ) };
static bool        mTestPropertyExists { false };
static bool        mTestPropertyBagExists { false };

static dia::ukernel::LogContextID gLogCtxtID { dia::ukernel::Logger::getTraceContext( "props" ) };
class TestPropertyNotifier
   : public PropertyNotifier
{
public:
   TestPropertyNotifier( char const* name = "TestPropertyNotifier", UID propId = mDefaultPropId )
      : PropertyNotifier( name, propId )
   {
   }

   tDiaResult onPropertyUpdate( UID propID ) override
   {
      mUpdatedPropIds.insert( propID );
      mUpdateCalled = true;

      return DIA_SUCCESS;
   }

   std::set<UID> mUpdatedPropIds;
   bool          mUpdateCalled { false };
};

class TestPropertyBag
   : public MockPropertyBag
{
public:
   TestPropertyBag()
      : MockPropertyBag()
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
      EXPECT_FALSE( mTestPropertyBagExists );
      mTestPropertyBagExists = true;
   }

   virtual ~TestPropertyBag()
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
      EXPECT_TRUE( mTestPropertyBagExists );
      mTestPropertyBagExists = false;
   }

   void setFlushResult( tDiaResult flushResult )
   {
      mFlushResult = flushResult;
   }

   tDiaResult open() override
   {
      mWasOpenCalled = true;

      return mOpenResult;
   }

   tDiaResult close() override
   {
      mWasCloseCalled = true;

      return mCloseResult;
   }

   tDiaResult flush() override
   {
      mWasFlushCalled = true;

      return mFlushResult;
   }

   bool bIsOpen() override
   {
      mWasIsOpenCalled = true;

      return mIsOpenResult;
   }

public:
   bool       mWasOpenCalled { false };
   tDiaResult mOpenResult { DIA_SUCCESS };

   bool       mWasCloseCalled { false };
   tDiaResult mCloseResult { DIA_SUCCESS };

   bool       mWasFlushCalled { false };
   tDiaResult mFlushResult { DIA_SUCCESS };

   bool mWasIsOpenCalled { false };
   bool mIsOpenResult { true };
};


class TestPropertyBase
   : public Property
{
public:
   TestPropertyBase( UID propID, PropertyInfo& propertyInfo, PropertyBag& propertyBag )
      : Property( propID, propertyInfo, propertyBag )
   {
   }

   virtual ~TestPropertyBase()
   {
   }

   tDiaResult get( uint64_t& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult get( std::vector<uint8_t>& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult get( std::string& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult set( uint64_t const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult set( std::vector<uint8_t> const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   tDiaResult set( std::string const& /*propValue*/ ) override
   {
      return DIA_FAILED;
   }

   size_t getSize() const override
   {
      return mFakeSize;
   }

   virtual void check()
   {
   }

   size_t mFakeSize { 2U };
};

template<class T>
class TestProperty
   : public TestPropertyBase
{
public:
   TestProperty( UID propID, PropertyInfo& propertyInfo, PropertyBag& propertyBag )
      : TestPropertyBase( propID, propertyInfo, propertyBag )
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
   }

   ~TestProperty()
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
   }

   void expectGet( T retGetVal, tDiaResult retResult = DIA_SUCCESS )
   {
      mGetExpected = true;
      mRetGetVal   = retGetVal;
      mRetResult   = retResult;
   }

   void expectSet( T expectedSetVal, tDiaResult retResult = DIA_SUCCESS )
   {
      mSetExpected    = true;
      mExpectedSetVal = expectedSetVal;
      mRetResult      = retResult;
   }

   virtual void check() override
   {
      EXPECT_EQ( mGetExpected, mGetCalled );
      EXPECT_EQ( mSetExpected, mSetCalled );

      if( mSetExpected )
      {
         EXPECT_EQ( mExpectedSetVal, mActualSetVal );
      }
   }

   tDiaResult get( T& propValue ) override
   {
      mGetCalled = true;
      propValue  = mRetGetVal;
      DIA_TR_CTXT_INF( gLogCtxtID, "TestProperty::getPro(): return propValue=%s retCode=%u",
                       ukernel::utils::toString( propValue ).c_str(), mRetResult );

      return mRetResult;
   }

   tDiaResult set( T const& propValue ) override
   {
      mSetCalled    = true;
      mActualSetVal = propValue;
      DIA_TR_CTXT_INF( gLogCtxtID, "TestProperty::set(): return %u", mRetResult );

      return mRetResult;
   }

   tDiaResult mRetResult { DIA_SUCCESS };
   bool       mGetExpected { false };
   bool       mSetExpected { false };
   bool       mGetCalled { false };
   bool       mSetCalled { false };
   T          mRetGetVal { T() };
   T          mExpectedSetVal { T() };
   T          mActualSetVal { T() };
};

class ToPropertyManager;

static ToPropertyManager* mToPropertyManagerInstance { nullptr };

struct MgrInstanceHide
{
   MgrInstanceHide()
      : mOrigPropertyManagerInstance( mToPropertyManagerInstance )
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
      mToPropertyManagerInstance = nullptr;
   }

   ~MgrInstanceHide()
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
      mToPropertyManagerInstance = mOrigPropertyManagerInstance;
   }

   ToPropertyManager* mOrigPropertyManagerInstance;
};

class ToPropertyManager
   : public PropertyManager
{
public:
   ToPropertyManager()
      : mGetInstanceOrig( g_getInstanceOfPropertyManagerFP ),
        mReleaseInstanceOrig( g_releaseInstanceOfPropertyManagerFP )
   {
      mToPropertyManagerInstance           = this;
      g_getInstanceOfPropertyManagerFP     = getToInstance;
      g_releaseInstanceOfPropertyManagerFP = releaseToInstance;
   }

   virtual ~ToPropertyManager()
   {
      g_getInstanceOfPropertyManagerFP     = mGetInstanceOrig;
      g_releaseInstanceOfPropertyManagerFP = mReleaseInstanceOrig;
   }

   t_PropertyManagerFP mGetInstanceOrig     = nullptr;
   t_voidFP            mReleaseInstanceOrig = nullptr;

   static PropertyManager* getToInstance()
   {
      DIA_TR_CTXT_INF( gLogCtxtID, "getToInstance:mToPropertyManagerInstance=%p", mToPropertyManagerInstance );

      return mToPropertyManagerInstance;
   }

   static void releaseToInstance()
   {
      DIA_TR_SCOPE_CTXT( gLogCtxtID );
   }

   Property* allocateProperty( UID /*propId*/, PropertyInfo& propertyInfo, PropertyBag& propertyBag ) override
   {
      mReveivedPropertyInfo = propertyInfo;
      mReveivedPropertyBag  = &propertyBag;
      mTestPropertyExists   = true;

      return mTestProperty;
   }

   Property* mock_allocateProperty( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
   {
      return PropertyManager::allocateProperty( f_propId, f_propertyInfo, f_propertyBag );
   }

   void releaseProperty( Property* property ) override
   {
      EXPECT_EQ( (Property*) mTestProperty, property );
      mTestPropertyExists = false;
   }

   tDiaResult setup()
   {
      return PropertyManager::setup();
   }

   tDiaResult tearDown()
   {
      return PropertyManager::tearDown();
   }

   void setTestProperty( TestPropertyBase* testProperty )
   {
      mTestProperty = testProperty;
   }

   bool              mPropertyAllocated { false };
   PropertyInfo      mReveivedPropertyInfo;
   PropertyBag*      mReveivedPropertyBag;
   TestPropertyBase* mTestProperty;
};

} // anonymous namespace

class UTPropertyManager
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
      mTestPropertyExists    = false;
      mTestPropertyBagExists = false;
      mPropertyBag           = new TestPropertyBag();
      mPropLoc               = { mPropertyBag->getUID() };
      mPropertyManager       = new ToPropertyManager();
      mPropertyInfo          = PropertyInfo {};
      mProperty              = nullptr;

      mPropertyInfo = PropertyInfo {};
   }

   virtual void TearDown( void )
   {
      delete mProperty;
      mProperty = nullptr;

      if( mTestPropertyBagExists )
      {
         delete mPropertyBag;
      }
      mPropertyBag = nullptr;
   }

   // utility to easy the setup of test-cases:
   // create the property that shall be used for testing.
   // the type of the property-value (uint64_t, vector, string) has to be provided as template-parameter
   // property is added to property-manager
   template<class T>
   TestProperty<T>*createProperty( dia_enPropType propType = DIA_PROP_TYPE_U64, uint16_t statusMask = 0, size_t propSize = 0 )
   {
      mPropertyInfo.mPropKey    = mPropId; // use our default property-id
      mPropertyInfo.mPropType   = propType;
      mPropertyInfo.mStatusMask = statusMask;
      mPropertyInfo.mPropSize   = propSize;
      DIA_TR_CTXT_INF( gLogCtxtID, "createProperty:mPropLoc=0x%08x", mPropLoc );
      mPropertyInfo.mPropLoc = mPropLoc; // use our default property-location
      auto property = new TestProperty<T>( mPropId, mPropertyInfo, *mPropertyBag );

      mProperty = property;
      mPropertyManager->setTestProperty( property );
      EXPECT_EQ( DIA_SUCCESS, mPropertyManager->addPropertyBag( mPropertyBag ) );

      std::vector<PropertyInfo> propInfos { mPropertyInfo };

      EXPECT_EQ( DIA_SUCCESS, mPropertyManager->loadProperties( propInfos ) );

      return property;
   }

   ToPropertyManager* mPropertyManager { nullptr };
   TestPropertyBag*   mPropertyBag { nullptr };

   UID          mPropId { mDefaultPropId };
   UID          mPropLoc { 0 };
   PropertyInfo mPropertyInfo;
   Property*    mProperty { nullptr };
};


//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>queryPropertyBag</dd>
///<dt>Expected result</dt><dd>return success and provide the correct property-bag</dd>
TEST_F( UTPropertyManager, QueryPropertyBag_found )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   PropertyBag* propertyBag_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->queryPropertyBag( mPropertyBag->getUID(), &propertyBag_p ) );
   EXPECT_EQ( (PropertyBag*) mPropertyBag, propertyBag_p );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>queryPropertyBag_notFound</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, QueryPropertyBag_notFound )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   PropertyBag* propertyBag_p { nullptr };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->queryPropertyBag( mPropertyBag->getUID() + 1U, &propertyBag_p ) );
   EXPECT_EQ( nullptr, propertyBag_p );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>queryPropertyBag_nullptr</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, QueryPropertyBag_nullptr )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->queryPropertyBag( mPropertyBag->getUID(), (PropertyBag**) nullptr ) );
}


//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>AddPropertyBag_Err_nullptr</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, AddPropertyBag_Err_nullptr )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   PropertyBag* propertyBag_p { nullptr };

   EXPECT_EQ( DIA_FAILED, mPropertyManager->addPropertyBag( propertyBag_p ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setup</dd>
///<dt>Expected result</dt><dd>return success</dd>
TEST_F( UTPropertyManager, setup )
{
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setup() );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>tearDown</dd>
///<dt>Expected result</dt><dd>return success</dd>
TEST_F( UTPropertyManager, tearDown )
{
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setup() );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->tearDown() );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>forceFlush</dd>
///<dt>Expected result</dt><dd>return success, flush on property-bag was called</dd>
TEST_F( UTPropertyManager, forceFlush )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   EXPECT_CALL( *mPropertyBag, isDirty() ).WillOnce( Return( true ) );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->forceFlush() );
   EXPECT_TRUE( mPropertyBag->mWasFlushCalled );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>forceFlush bag returns DIA_E_NOT_IMPLEMENTED</dd>
///<dt>Expected result</dt><dd>return success, flush on property-bag was called</dd>
TEST_F( UTPropertyManager, forceFlush_NotImplemented )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   EXPECT_CALL( *mPropertyBag, isDirty() ).WillOnce( Return( true ) );
   mPropertyBag->mFlushResult = DIA_E_NOT_IMPLEMENTED;
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->forceFlush() );
   EXPECT_TRUE( mPropertyBag->mWasFlushCalled );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>forceFlush bag returns error</dd>
///<dt>Expected result</dt><dd>return failure, flush on property-bag was called</dd>
TEST_F( UTPropertyManager, forceFlush_Err_failed )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   EXPECT_CALL( *mPropertyBag, isDirty() ).WillOnce( Return( true ) );
   mPropertyBag->mFlushResult = DIA_FAILED;
   EXPECT_EQ( DIA_FAILED, mPropertyManager->forceFlush() );
   EXPECT_TRUE( mPropertyBag->mWasFlushCalled );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>loadProperties_Err_invalidPropertyInfo</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, loadProperties_Err_invalidPropertyInfo )
{
   PropertyInfo              propertyInfo { 0x815, DIA_PROP_TYPE_UNKNOWN, SM_NO_STATUS_MASK, 0, 0x816, {} };
   std::vector<PropertyInfo> propInfos { propertyInfo };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->loadProperties( propInfos ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>addPropertyNotifier</dd>
///<dt>Expected result</dt><dd>notifiers can be added and removed and are notified accordingly on property-updates</dd>
TEST_F( UTPropertyManager, addPropertyNotifier )
{
   UID                  propId1 { 1U };
   UID                  propId2 { 2U };
   UID                  propId3 { 3U };
   TestPropertyNotifier mTestPropertyNotifier1 { "TestPropertyNotifier1", propId1 };

   mTestPropertyNotifier1.addProperty( propId2 );
   TestPropertyNotifier mTestPropertyNotifier2 { "TestPropertyNotifier2", propId1 };

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->addPropertyNotifier( &mTestPropertyNotifier1 ) );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->addPropertyNotifier( &mTestPropertyNotifier2 ) );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->notifyPropertUpdate( propId1 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.count( propId1 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.size() );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier2.mUpdatedPropIds.count( propId1 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier2.mUpdatedPropIds.size() );
   mTestPropertyNotifier1.mUpdatedPropIds.clear();
   mTestPropertyNotifier2.mUpdatedPropIds.clear();

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->notifyPropertUpdate( propId2 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.count( propId2 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.size() );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier2.mUpdatedPropIds.size() );
   mTestPropertyNotifier1.mUpdatedPropIds.clear();
   mTestPropertyNotifier2.mUpdatedPropIds.clear();

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->notifyPropertUpdate( propId3 ) );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier1.mUpdatedPropIds.size() );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier2.mUpdatedPropIds.size() );
   mTestPropertyNotifier1.mUpdatedPropIds.clear();
   mTestPropertyNotifier2.mUpdatedPropIds.clear();

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->removePropertyNotifier( &mTestPropertyNotifier2 ) );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->notifyPropertUpdate( propId1 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.count( propId1 ) );
   EXPECT_EQ( (size_t) 1U, mTestPropertyNotifier1.mUpdatedPropIds.size() );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier2.mUpdatedPropIds.size() );
   mTestPropertyNotifier1.mUpdatedPropIds.clear();
   mTestPropertyNotifier2.mUpdatedPropIds.clear();

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->clearPropertyNotifiers() );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->notifyPropertUpdate( propId1 ) );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier1.mUpdatedPropIds.size() );
   EXPECT_EQ( (size_t) 0U, mTestPropertyNotifier2.mUpdatedPropIds.size() );
   mTestPropertyNotifier1.mUpdatedPropIds.clear();
   mTestPropertyNotifier2.mUpdatedPropIds.clear();
}

//-----------------------------------------------------------------------------
///<dt>Description</dt><dd>addPropertyNotifier_errNullPtr</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, addPropertyNotifier_errNullPtr )
{
   TestPropertyNotifier* testPropertyNotifier_p { nullptr };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->addPropertyNotifier( testPropertyNotifier_p ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>removePropertyNotifier_errNullPtr</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, removePropertyNotifier_errNullPtr )
{
   TestPropertyNotifier* testPropertyNotifier_p { nullptr };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->removePropertyNotifier( testPropertyNotifier_p ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getPropertySize</dd>
///<dt>Expected result</dt><dd>returns correct size of property</dd>
TEST_F( UTPropertyManager, globalFunction_getPropertySize )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   EXPECT_EQ( (size_t) 2U, getPropertySize( mPropId ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getPropertySize_Err_NoInstance</dd>
///<dt>Expected result</dt><dd>returns success</dd>
TEST_F( UTPropertyManager, globalFunction_getPropertySize_Err_NoInstance )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   size_t size { 0U };
   {
      MgrInstanceHide hide;
      EXPECT_NE( DIA_SUCCESS, getPropertySize( mPropId, size ) );
      EXPECT_EQ( (size_t) 0, size );
   }
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getPropertyInfo</dd>
///<dt>Expected result</dt><dd>returns successfully the correct propertyInfo</dd>
TEST_F( UTPropertyManager, getPropertyInfo )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   PropertyInfo* propertyInfo_p { mPropertyManager->getPropertyInfo( mPropId ) };

   EXPECT_NE( nullptr, propertyInfo_p );
   EXPECT_EQ( 0U, std::memcmp( &mPropertyInfo, propertyInfo_p, sizeof( PropertyInfo ) ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_U64</dd>
///<dt>Expected result</dt><dd>returns sucess and writes the correct value</dd>
TEST_F( UTPropertyManager, getProperty_U64 )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U };
   valType gotVal { 1U };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_Vector</dd>
///<dt>Expected result</dt><dd>returns sucess and writes the correct value</dd>
TEST_F( UTPropertyManager, getProperty_Vector )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U, 2U, 3U };
   valType gotVal { 1U };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_String</dd>
///<dt>Expected result</dt><dd>returns sucess and writes the correct value</dd>
TEST_F( UTPropertyManager, getProperty_String )
{
   typedef std::string valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { "hello Ok" };
   valType gotVal { "hello bug" };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_bool_true</dd>
///<dt>Expected result</dt><dd>returns sucess and writes the correct value</dd>
TEST_F( UTPropertyManager, getProperty_bool_true )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   bool wantVal { true };
   bool gotVal { false };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_bool_false</dd>
///<dt>Expected result</dt><dd>returns sucess and writes the correct value</dd>
TEST_F( UTPropertyManager, getProperty_bool_false )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   bool wantVal { false };
   bool gotVal { true };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_Err_unknownPropId</dd>
///<dt>Expected result</dt><dd>returns failure, writes default-value 0</dd>
TEST_F( UTPropertyManager, getProperty_Err_unknownPropId )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U };
   valType gotVal { 1U };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->getProperty( mPropId + 1U, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_Err_unknownPropertyBag</dd>
///<dt>Expected result</dt><dd>returns failure, writes default-value 0</dd>
TEST_F( UTPropertyManager, getProperty_Err_unknownPropertyBag )
{
   typedef uint64_t valType;
   ++mPropLoc;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U };
   valType gotVal { 1U };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_Err_propertyReturn</dd>
///<dt>Expected result</dt><dd>returns failure, writes default-value 0</dd>
TEST_F( UTPropertyManager, getProperty_Err_propertyReturn )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U };
   valType propVal { 101U };
   valType gotVal { 1U };

   property_p->expectGet( propVal, DIA_FAILED );

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_U64</dd>
///<dt>Expected result</dt><dd>returns success, property is updated with the correct value</dd>
TEST_F( UTPropertyManager, setProperty_U64 )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 100U };

   property_p->expectSet( inVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Vector</dd>
///<dt>Expected result</dt><dd>returns success, property is updated with the correct value</dd>
TEST_F( UTPropertyManager, setProperty_Vector )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 100U, 12U, 3U };

   property_p->expectSet( inVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_String</dd>
///<dt>Expected result</dt><dd>returns success, property is updated with the correct value</dd>
TEST_F( UTPropertyManager, setProperty_String )
{
   typedef std::string valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { "hello tester" };

   property_p->expectSet( inVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Bool_true</dd>
///<dt>Expected result</dt><dd>returns success, property is updated with the correct value</dd>
TEST_F( UTPropertyManager, setProperty_Bool_true )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   bool    inVal { true };
   valType propVal { 1U };

   property_p->expectSet( propVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Bool_false</dd>
///<dt>Expected result</dt><dd>returns success, property is updated with the correct value</dd>
TEST_F( UTPropertyManager, setProperty_Bool_false )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   bool    inVal { false };
   valType propVal { 0U };

   property_p->expectSet( propVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Err_unknownPropId</dd>
///<dt>Expected result</dt><dd>returns failure</dd>
TEST_F( UTPropertyManager, setProperty_Err_unknownPropId )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 0U };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->setProperty( mPropId + 1U, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Err_unknownPropertyBag</dd>
///<dt>Expected result</dt><dd>returns failure</dd>
TEST_F( UTPropertyManager, setProperty_Err_unknownPropertyBag )
{
   typedef uint64_t valType;
   ++mPropLoc;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 0U };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_Err_propertyReturn</dd>
///<dt>Expected result</dt><dd>returns failure, property update is called with correct value</dd>
TEST_F( UTPropertyManager, setProperty_Err_propertyReturn )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 101U };

   property_p->expectSet( inVal, DIA_FAILED );

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_FixedRawPtr</dd>
///<dt>Expected result</dt><dd>returns success, write value correctly</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_FixedRawPtr )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U, 2U, 3U };
   valType gotVal { 0U, 0U, 0U };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], gotVal.size() ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_FixedRawPtr_Err_NoInstance</dd>
///<dt>Expected result</dt><dd>returns faiure</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_FixedRawPtr_Err_NoInstance )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U, 0U, 0U };
   valType gotVal { 1U, 2U, 3U };
   {
      MgrInstanceHide hide;
      EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], gotVal.size() ) );
   }

   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_FixedRawPtr_Err_NullptrData</dd>
///<dt>Expected result</dt><dd>returns faiure, property not called</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_FixedRawPtr_Err_NullptrData )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 1U, 2U, 3U };
   valType gotVal { 1U, 2U, 3U };

   EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, (uint8_t*) nullptr, gotVal.size() ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_FixedRawPtr_Err_Size</dd>
///<dt>Expected result</dt><dd>returns faiure, property not called</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_FixedRawPtr_Err_Size )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U, 0U, 0U };
   valType propVal { 1U, 2U, 3U, 4u };
   valType gotVal { 3U, 5u, 6u };

   property_p->expectGet( wantVal );

   EXPECT_EQ( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], gotVal.size() ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_VarRawPtr</dd>
///<dt>Expected result</dt><dd>returns success, write correct value</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_VarRawPtr )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U, 2U, 0U };
   valType propVal { 100U, 2U };
   valType gotVal { 0U, 0U, 0U };

   property_p->expectGet( propVal );

   size_t size { gotVal.size() };

   EXPECT_EQ( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], &size ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
   EXPECT_EQ( propVal.size(), size );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_VarRawPtr_Err_nullptrSize</dd>
///<dt>Expected result</dt><dd>returns failure, passed parameter value unchanged</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_VarRawPtr_Err_nullptrSize )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U, 2U, 0U };
   valType gotVal { 100U, 2U, 0U };

   EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], nullptr ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_VarRawPtr_Err_nullptrData</dd>
///<dt>Expected result</dt><dd>returns failure</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_VarRawPtr_Err_nullptrData )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U, 2U, 0U };
   valType gotVal { 100U, 2U, 0U };
   size_t  size { wantVal.size() };

   EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, (uint8_t*) nullptr, &size ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
   EXPECT_EQ( 0, size );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_VarRawPtr_Err_tooLong</dd>
///<dt>Expected result</dt><dd>returns failure. fixed len value updated with zeros</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_VarRawPtr_Err_tooLong )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U, 0U, 0U };
   valType gotVal { 100U, 2U, 0U };
   valType propVal { 100U, 2U, 0U, 7u };
   size_t  size { gotVal.size() };

   property_p->expectGet( propVal, DIA_SUCCESS );
   EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], &size ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
   EXPECT_EQ( (size_t) 0, size );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_VarRawPtr_Err_propReturn</dd>
///<dt>Expected result</dt><dd>returns failure. property gets called. fixed len value updated with zeros</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_VarRawPtr_Err_propReturn )
{
   typedef std::vector<uint8_t> valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U, 0U, 0U };
   valType gotVal { 100U, 2U, 1U };
   valType propVal { 100U, 2U, 0U };

   property_p->expectGet( propVal, DIA_FAILED );
   EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, &gotVal[0], gotVal.size() ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_TemplateU32</dd>
///<dt>Expected result</dt><dd>return success, write correct value</dd>
TEST_F( UTPropertyManager, getProperty_TArg )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   uint32_t wantVal { 100U };
   valType  propVal { 100U };
   uint32_t gotVal { 1U };

   property_p->expectGet( propVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_TemplateU8_ErrTooSmall</dd>
///<dt>Expected result</dt><dd>return failure, write value 0</dd>
TEST_F( UTPropertyManager, getProperty_TemplateU8_ErrTooSmall )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   uint64_t wantVal { 0U };
   valType  propVal { 0x100U };
   uint8_t  gotVal { 1U };

   property_p->expectGet( propVal );

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>getProperty_TemplateU32_ErrProperty</dd>
///<dt>Expected result</dt><dd>return failure, write value 0</dd>
TEST_F( UTPropertyManager, getProperty_TemplateU32_ErrProperty )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   uint64_t wantVal { 0U };
   valType  propVal { 0x100U };
   uint32_t gotVal { 1U };

   property_p->expectGet( propVal, DIA_FAILED );

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_TemplateU32</dd>
///<dt>Expected result</dt><dd>return success, write correct value</dd>
TEST_F( UTPropertyManager, setProperty_TemplateU32 )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   uint32_t inVal { 100U };
   valType  propVal { 100U };

   property_p->expectSet( propVal );

   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>setProperty_TemplateU32_ErrPropertyNotFound</dd>
///<dt>Expected result</dt><dd>return failure, property not updated</dd>
TEST_F( UTPropertyManager, setProperty_TemplateU32_ErrPropertyNotFound )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   uint32_t inVal { 100U };

   EXPECT_NE( DIA_SUCCESS, mPropertyManager->setProperty( mPropId + 1U, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getPropertyU64</dd>
///<dt>Expected result</dt><dd>return success, write correct value</dd>
TEST_F( UTPropertyManager, globalFunction_getPropertyU64 )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U };
   valType gotVal { 1U };
   valType propVal { 100U };

   property_p->expectGet( propVal );

   EXPECT_EQ( DIA_SUCCESS, getProperty( mPropId, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_Err_NoInstance</dd>
///<dt>Expected result</dt><dd>return failure, set value to 0</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_Err_NoInstance )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 0U };
   valType gotVal { 100U };
   {
      MgrInstanceHide hide;
      EXPECT_NE( DIA_SUCCESS, getProperty( mPropId, gotVal ) );
   }

   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_getProperty_ByPropertyName</dd>
///<dt>Expected result</dt><dd>return success, write correct value</dd>
TEST_F( UTPropertyManager, globalFunction_getProperty_ByPropertyName )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType wantVal { 100U };
   valType gotVal { 1U };
   valType propVal { 100U };

   property_p->expectGet( propVal );

   EXPECT_EQ( DIA_SUCCESS, getProperty( mDefaultPropertyName, gotVal ) );
   property_p->check();
   EXPECT_EQ( wantVal, gotVal );
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_setProperty</dd>
///<dt>Expected result</dt><dd>return success, property updated with correct value</dd>
TEST_F( UTPropertyManager, globalFunction_setProperty )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 100U };
   valType propVal { 100U };

   property_p->expectSet( propVal );

   EXPECT_EQ( DIA_SUCCESS, setProperty( mPropId, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_setProperty_Err_NoInstance</dd>
///<dt>Expected result</dt><dd>return failure</dd>
TEST_F( UTPropertyManager, globalFunction_setProperty_Err_NoInstance )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 100U };
   {
      MgrInstanceHide hide;
      EXPECT_NE( DIA_SUCCESS, setProperty( mPropId, inVal ) );
   }

   property_p->check();
}

//-----------------------------------------------------------------------------

///<dt>Description</dt><dd>globalFunction_setProperty_ByPropertyName</dd>
///<dt>Expected result</dt><dd>return success, property get updated with correct value</dd>
TEST_F( UTPropertyManager, globalFunction_setProperty_ByPropertyName )
{
   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );

   valType inVal { 100U };
   valType propVal { 100U };

   property_p->expectSet( propVal );

   EXPECT_EQ( DIA_SUCCESS, setProperty( mDefaultPropertyName, inVal ) );
   property_p->check();
}

//-----------------------------------------------------------------------------

TEST_F( UTPropertyManager, globalFunction_setProperty_Nullptr )
{
   UID      propId { 0U };
   uint8_t* propValue_p { nullptr };
   size_t   size { 4U };

   EXPECT_EQ( DIA_FAILED, setProperty( propId, propValue_p, size ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTPropertyManager, test_getPropertyFixedSize_InvalidPropId )
{
   UID    propId { 0U };
   size_t size { 4U };

   EXPECT_EQ( DIA_E_CONFMGR_INV_PROPID, mPropertyManager->getPropertyFixedSize( propId, size ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTPropertyManager, test_getPropertyFixedSize_ValidPropId )
{
   size_t size { 4U };

   typedef uint64_t valType;
   auto property_p { createProperty<valType>() };

   ASSERT_NE( nullptr, property_p );
   EXPECT_EQ( DIA_SUCCESS, mPropertyManager->getPropertyFixedSize( mPropId, size ) );
   EXPECT_EQ( 2U, mPropertyManager->getSize( mPropId ) );
   mPropertyManager->releaseProperty( property_p );
}

//-----------------------------------------------------------------------------

TEST_F( UTPropertyManager, test_allocateProperty_VariousVersions )
{
   UID                propId { 4U };
   PropertyInfo       propertyInfo;
   DefaultPropertyBag propertyBag;

   propertyInfo.mPropType = DIA_PROP_TYPE_U8;
   PropertyUInt* property_p { static_cast<PropertyUInt*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) ) };

   ASSERT_NE( nullptr, property_p );
   delete property_p;

   propertyInfo.mPropType = DIA_PROP_TYPE_U16;
   property_p             = static_cast<PropertyUInt*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) );

   ASSERT_NE( nullptr, property_p );
   delete property_p;

   propertyInfo.mPropType = DIA_PROP_TYPE_U32;
   property_p             = static_cast<PropertyUInt*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) );

   ASSERT_NE( nullptr, property_p );
   delete property_p;

   propertyInfo.mPropType = DIA_PROP_TYPE_U64;
   property_p             = static_cast<PropertyUInt*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) );

   ASSERT_NE( nullptr, property_p );
   delete property_p;

   propertyInfo.mPropType = DIA_PROP_TYPE_VECTOR;
   PropertyVector* propertyVec_p { static_cast<PropertyVector*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) ) };

   ASSERT_NE( nullptr, propertyVec_p );
   delete propertyVec_p;

   propertyInfo.mPropType = DIA_PROP_TYPE_STRING;
   PropertyString* propertyString_p { static_cast<PropertyString*>( mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) ) };

   ASSERT_NE( nullptr, propertyString_p );
   delete propertyString_p;

   // here comes a nullptr which must not be deleted
   propertyInfo.mPropType = DIA_PROP_TYPE_COUNT;
   EXPECT_EQ( nullptr, mPropertyManager->mock_allocateProperty( propId, propertyInfo, propertyBag ) );
}

} // namespace props

} // namespace dia
