//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "libaradiag_flatcfg_generated.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;

#define private   public
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeletonFactory.h>
#undef private
#include <map>
#include <memory>

class AraComUdsServiceSkeletonFactoryMock
   : public bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory
{
public:
   AraComUdsServiceSkeletonFactoryMock()
      : bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory()
   {
   }

   virtual ~AraComUdsServiceSkeletonFactoryMock()
   {
   }

   std::weak_ptr<bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeleton> getProcessSkeleton()
   {
      return processSkeleton;
   }

   void resetProcessSkeleton()
   {
      processSkeleton.reset();
   }
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: AraComUdsServiceSkeletonFactory_UT
///    :id: AraComUdsServiceSkeletonFactory_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * AraComUdsServiceSkeletonFactory::AraComUdsServiceSkeletonFactory()
///         *Test techniques rationale:*
///            * the constructor does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * std::shared_ptr<IUdsServiceSkeleton> AraComUdsServiceSkeletonFactory::getSkeleton( const ara::core::InstanceSpecifier&, UdsServiceRequestType )
///         * Input: skeleton[std::shared_ptr<AraComUdsServiceSkeleton>]
///            * Valid: getSkeleton
///            * Invalid: getSkeleton
///         * Input: processSkeleton.expired()[bool]
///            * true: getSkeleton
///            * false: cannot be covered, see the explanation in the code
///         * Input: process_identifier.empty()[bool]
///            * true: getSkeleton_With_Empty_FlatBufferPtr
///            * false: getSkeleton
///         * Input: process_identifier.empty()[bool]
///            * true: getSkeleton_With_Empty_ServiceHandler
///            * false: getSkeleton
///         * Input: process_identifier.empty()[bool]
///            * true: getSkeleton_With_Empty_InstanceSpecifier
///            * false: getSkeleton
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim
class AraComUdsServiceSkeletonFactory_UT
   : public Test
{
public:
   AraComUdsServiceSkeletonFactory_UT()
   {
   }

   virtual ~AraComUdsServiceSkeletonFactory_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock m_flatCfgFactoryMock;
};

/// Verify that the right skeleton is returned for the given identifier and request type.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton )
{
   AraComUdsServiceSkeletonFactoryMock                                             factory;
   LIBARADIAGFlatBuffer::ServiceHandler                                            serviceHandler;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::ServiceHandler*> ServiceHeaderVec;
   auto                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   const LIBARADIAGFlatBuffer::flatbuffer::String instanceSpecifier { "instance_specifier" };

   ServiceHeaderVec.push_back( &serviceHandler );

   ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, serviceHandler() ).Times( 2 ).WillRepeatedly( Return( &ServiceHeaderVec ) );
   EXPECT_CALL( serviceHandler, instanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto udsServiceSkeleton1 = factory.getSkeleton( ara::core::InstanceSpecifier( "instance_specifier" ), bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );

   ASSERT_NE( nullptr, udsServiceSkeleton1.get() );
   ASSERT_NE( nullptr, factory.getProcessSkeleton().lock().get() );
   auto udsServiceSkeleton2 = factory.getSkeleton( ara::core::InstanceSpecifier( "instance_specifier" ), bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );

   ASSERT_NE( nullptr, udsServiceSkeleton2.get() );
   ASSERT_EQ( udsServiceSkeleton1.get(), udsServiceSkeleton2.get() );
}

/// Verify that ara::core::Abort is invoked when retrieving an empty FlatBufferPointer.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton_With_Empty_FlatBufferPtr )
{
   AraComUdsServiceSkeletonFactoryMock factory;

   EXPECT_DEATH(
   {
      ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );
      auto udsServiceSkeleton1 = factory.getSkeleton( ara::core::InstanceSpecifier( "instance_specifier" ), bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );
   },
      "Could not get Service Handler/Instance Specifier configuration for AraComUdsServiceSkeleton" );
}

/// Verify that ara::core::Abort is invoked when attempting to retrieve a skeleton with an empty Service Handler.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton_With_Empty_ServiceHandler )
{
   AraComUdsServiceSkeletonFactoryMock  factory;
   auto                                 flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };
   LIBARADIAGFlatBuffer::ServiceHandler serviceHandler;

   EXPECT_DEATH(
   {
      ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
      EXPECT_CALL( *flatBufferPtr, serviceHandler() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
      auto udsServiceSkeleton1 = factory.getSkeleton( ara::core::InstanceSpecifier( "instance_specifier" ), bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );
   },
      "Could not get Service Handler/Instance Specifier configuration for AraComUdsServiceSkeleton" );
}

/// Verify that ara::core::Abort is invoked when an empty Instance Specifier is encountered.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton_With_Empty_InstanceSpecifier )
{
   AraComUdsServiceSkeletonFactoryMock                                             factory;
   auto                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::ServiceHandler*> ServiceHeaderVec;
   LIBARADIAGFlatBuffer::ServiceHandler                                            serviceHandler;

   ServiceHeaderVec.push_back( &serviceHandler );

   EXPECT_DEATH(
   {
      ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
      EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
      EXPECT_CALL( *flatBufferPtr, serviceHandler() ).Times( 2 ).WillRepeatedly( Return( &ServiceHeaderVec ) );
      EXPECT_CALL( serviceHandler, instanceSpecifier() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
      auto udsServiceSkeleton1 = factory.getSkeleton( ara::core::InstanceSpecifier( "instance_specifier" ), bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );
   },
      "Could not get Service Handler/Instance Specifier configuration for AraComUdsServiceSkeleton" );
}
