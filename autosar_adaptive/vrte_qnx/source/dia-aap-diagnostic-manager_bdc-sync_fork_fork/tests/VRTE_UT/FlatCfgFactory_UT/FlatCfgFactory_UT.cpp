//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "libaradiag_flatcfg_generated.h"  // This file is included before we define private as public.
                                           // So that it is not included with the public access specifier again by FlatCfgFactory.h.
                                           // Otherwise it creates compilation error with some std cpp structures being redefined with public and private access specifiers.
#define private   public
#include <FlatCfgFactory.h>
#undef private
#include "ara/core/future.h"
#include <ara/core/string.h>
#include <array>
#include <climits>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: FlatCfgFactory_UT
///    :id: FlatCfgFactory_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * FlatCfgFactory::FlatCfgFactory()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the constructor is the default one and
///              it does not have any parameters
///
///      * FlatCfgFactory::~FlatCfgFactory()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> FlatCfgFactory::getFlatCfg()
///         * Input: s_ConfigPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * nullptr: getFlatCfg_Abort
///            * validPtr: getFlatCfg_configPtr_alreadyCreated
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> FlatCfgFactory::createFlatCfg()
///         * Input: flatCfg.getSwClusterList()[ara::core::Result<ara::core::Vector<ara::core::String>>]
///            * error: createFlatCfg_getSwClusterList_VectorNull
///            * value: createFlatCfg_rbdiagEcucfg_ptr
///         * Input: flatCfg.getSwClusterList().Value().empty()[bool]
///            * false: createFlatCfg_rbdiagEcucfg_ptr
///            * true : createFlatCfg_getSwClusterList_VectorNull
///         * Input: flatCfg.load( swClusterToLoad )[ara::core::Result<std::shared_ptr<void>>]
///            * error: createFlatCfg_load_configuration_failed
///            * value: createFlatCfg_rbdiagEcucfg_ptr
///         * Input: configResult.Value()[std::shared_ptr<void>]
///            * nullptr: createFlatCfg
///            * validPtr:  createFlatCfg_rbdiagEcucfg_ptr
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///@endverbatim

class FlatCfgFactory_UT
   : public Test
{
public:
   virtual ~FlatCfgFactory_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// Test that the getFlatCfg call invokes ara::core::Abort(), if createFlatCfg returns a nullptr.
/// Verify that the ara::core::Abort() invoked.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, getFlatCfg_Abort )
{
   flatcfg::FlatCfgMock FlatCfgMockObj;
   auto                 swcls = ara::core::Vector<ara::core::String>( { "SoftwareCluster" } );

   EXPECT_DEATH(
   {
      EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
      EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( swcls ) ) );
      EXPECT_CALL( FlatCfgMockObj, load( ara::core::String( "SoftwareCluster" ) ) ).WillOnce( Return( ara::core::Result<std::shared_ptr<void>>::FromValue( nullptr ) ) );
      bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg();
   }, "Failed to initialize the flatbuffer configuration."
      );
}

/// Test that getFlatCfg call returns the same instance, if invoked again after first successful invoke.
/// Verify the both the instances point to same memory space.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, getFlatCfg_configPtr_alreadyCreated )
{
   flatcfg::FlatCfgMock                   FlatCfgMockObj;
   LIBARADIAGFlatBuffer::RBDIAGEcuCfgMock rbdiagMock;
   LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg rbdiagObj;

   ara::core::Vector<ara::core::String>       vec {};
   std::shared_ptr<std::array<uint8_t, 10UL>> flatBuf { std::make_shared<std::array<uint8_t, 10UL>>() };
   ara::core::Result<std::shared_ptr<void>>   result_ptr { ara::core::Result<std::shared_ptr<void>>::FromValue( flatBuf ) };

   // first create a valid flatcfg pointer
   vec.push_back( "Vector" );
   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( vec ) ) );
   EXPECT_CALL( FlatCfgMockObj, load( _ ) ).WillOnce( Return( result_ptr ) );
   EXPECT_CALL( rbdiagMock, GetLIBARADIAGEcuCfg( _ ) ).Times( 1 ).WillOnce( Return( &rbdiagObj ) );

   auto s_ConfigPtr = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg();

   ASSERT_NE( s_ConfigPtr, nullptr );
   EXPECT_EQ( s_ConfigPtr.get(), &rbdiagObj );

   // get the flatcfg pointer and check if it's the same instance
   auto secondCfgPtr { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

   EXPECT_EQ( s_ConfigPtr.get(), secondCfgPtr.get() );
}

/// Test the createFlatCfg call with load returning a nullptr.
/// Verify that createFlatCfg, getSwClusterList and load are invoked once and createFlatCfg returns nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, createFlatCfg )
{
   flatcfg::FlatCfgMock FlatCfgMockObj;
   auto                 vec = ara::core::Vector<ara::core::String>();

   vec.push_back( "Vector" );
   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( vec ) ) );
   EXPECT_CALL( FlatCfgMockObj, load( _ ) ).WillOnce( Return( ara::core::Result<std::shared_ptr<void>>::FromValue( nullptr ) ) );
   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> res = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::createFlatCfg();

   EXPECT_EQ( res, nullptr );
}

/// Test createFlatCfg with getSwClusterList returning an empty vector.
/// Verify that createFlatCfg and getSwClusterList are invoked once and createFlatCfg returns nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, createFlatCfg_getSwClusterList_VectorNull )
{
   flatcfg::FlatCfgMock FlatCfgMockObj;
   auto                 vec = ara::core::Vector<ara::core::String>();

   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( vec ) ) );
   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> res = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::createFlatCfg();

   EXPECT_EQ( res, nullptr );
}

/// Test createFlatCfg with load returning an error.
/// Verify that createFlatCfg, getSwClusterList and load are invoked once and createFlatCfg returns nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, createFlatCfg_load_configuration_failed )
{
   flatcfg::FlatCfgMock                     FlatCfgMockObj;
   auto                                     vec = ara::core::Vector<ara::core::String>();
   constexpr flatcfg::FlatCfgErrorDomain    g_FlatCfgErrorDomain;
   ara::core::Result<std::shared_ptr<void>> result_ptr = ara::core::Result<std::shared_ptr<void>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_FlatCfgErrorDomain ) );

   vec.push_back( "Vector" );
   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( vec ) ) );
   EXPECT_CALL( FlatCfgMockObj, load( _ ) ).WillOnce( Return( result_ptr ) );
   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> res = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::createFlatCfg();

   EXPECT_EQ( res, nullptr );
}


/// Test createFlatCfg with getSwClusterList returning an error.
/// Verify that createFlatCfg and getSwClusterList are invoked once and createFlatCfg returns nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, createFlatCfg_getSwClusterList_error )
{
   flatcfg::FlatCfgMock                  FlatCfgMockObj;
   constexpr flatcfg::FlatCfgErrorDomain g_FlatCfgErrorDomain;

   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromError( ara::core::ErrorCode( static_cast<ara::core::ErrorDomain::CodeType>( 1 ), g_FlatCfgErrorDomain ) ) ) );
   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> res = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::createFlatCfg();

   EXPECT_EQ( res, nullptr );
}


/// Test createFlatCfg successfully called.
/// Verify that createFlatCfg, getSwClusterList and load are invoked once and createFlatCfg returned a valid shared pointer.
///
/// Test Methods:
/// test_equi_class
TEST_F( FlatCfgFactory_UT, createFlatCfg_rbdiagEcucfg_ptr )
{
   flatcfg::FlatCfgMock                   FlatCfgMockObj;
   LIBARADIAGFlatBuffer::RBDIAGEcuCfgMock rbdiagMock;
   LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg rbdiagObj;

   auto                                     vec        = ara::core::Vector<ara::core::String>();
   auto                                     flatBuf    = std::make_shared<std::array<uint8_t, 10>>();
   ara::core::Result<std::shared_ptr<void>> result_ptr = ara::core::Result<std::shared_ptr<void>>::FromValue( flatBuf );

   vec.push_back( "Vector" );
   EXPECT_CALL( FlatCfgMockObj, FlatCfg_LIBARADIAG( _ ) );
   EXPECT_CALL( FlatCfgMockObj, getSwClusterList() ).Times( 1 ).WillOnce( Return( ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue( vec ) ) );
   EXPECT_CALL( FlatCfgMockObj, load( _ ) ).WillOnce( Return( result_ptr ) );
   EXPECT_CALL( rbdiagMock, GetLIBARADIAGEcuCfg( _ ) ).Times( 1 ).WillOnce( Return( &rbdiagObj ) );

   std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> res = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::createFlatCfg();

   EXPECT_EQ( res.get(), &rbdiagObj );
}
