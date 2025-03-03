//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include "ara/core/future.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/service_validation.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/core/vector.h>
#include <AbstractUdsServiceSkeletonFactoryMock.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <ara/diag/internal/ServiceValidationImpl.h>

using IUdsServiceHandler  = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler;
using IUdsServiceSkeleton = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton;

class IUdsServiceSkeletonMock
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton
{
public:
   IUdsServiceSkeletonMock()
   {
   }

   virtual ~IUdsServiceSkeletonMock()
   {
   }

   MOCK_METHOD2( registerHandler, void ( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, std::shared_ptr<IUdsServiceHandler> handler ) );
   MOCK_METHOD0( offer, void() );
   MOCK_METHOD0( stopOffer, void() );
};

// Mock for ServiceValidation
class ServiceValidationMock
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationMock( const ara::core::InstanceSpecifier& specifier )
      : ServiceValidation( specifier )
   {
   }

   virtual ~ServiceValidationMock()
   {
   }

   ara::core::Future<void> Validate( ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& ) override
   {
      (void) request_data;
      auto promiseValidate = ara::core::Promise<void>();

      promiseValidate.set_value();

      return( promiseValidate.get_future() );
   }

   ara::core::Future<void> Confirmation( ara::diag::ConfirmationStatusType, const ara::diag::MetaInfo& ) override
   {
      auto promiseConfirmation = ara::core::Promise<void>();

      promiseConfirmation.set_value();

      return( promiseConfirmation.get_future() );
   }
};

/* Mock for ServiceValidation that returns DiagUdsNrcErrc error */
class ServiceValidationMockForSWCErrorDiagUdsNrcErrc
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationMockForSWCErrorDiagUdsNrcErrc( const ara::core::InstanceSpecifier& specifier )
      : ServiceValidation( specifier )
   {
   }

   virtual ~ServiceValidationMockForSWCErrorDiagUdsNrcErrc()
   {
   }

   ara::core::Future<void> Validate( ara::core::Span<const std::uint8_t>, const ara::diag::MetaInfo& ) override
   {
      auto promiseValidate = ara::core::Promise<void>();

      promiseValidate.SetError( ara::diag::DiagUdsNrcErrc::kNoProcessingNoResponse );

      return( promiseValidate.get_future() );
   }

   ara::core::Future<void> Confirmation( ara::diag::ConfirmationStatusType, const ara::diag::MetaInfo& ) override
   {
      auto promiseConfirmation = ara::core::Promise<void>();

      promiseConfirmation.SetError( ara::diag::DiagUdsNrcErrc::kNoProcessingNoResponse );

      return( promiseConfirmation.get_future() );
   }
};

/* Mock for ServiceValidation that returns other than DiagUdsNrcErrc error */
class ServiceValidationMockForSWCErrorNotDiagUdsNrcErrc
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationMockForSWCErrorNotDiagUdsNrcErrc( const ara::core::InstanceSpecifier& specifier )
      : ServiceValidation( specifier )
   {
   }

   virtual ~ServiceValidationMockForSWCErrorNotDiagUdsNrcErrc()
   {
   }

   ara::core::Future<void> Validate( ara::core::Span<const std::uint8_t>, const ara::diag::MetaInfo& ) override
   {
      auto promiseValidate = ara::core::Promise<void>();

      promiseValidate.SetError( ara::core::future_errc::broken_promise );

      return( promiseValidate.get_future() );
   }

   ara::core::Future<void> Confirmation( ara::diag::ConfirmationStatusType, const ara::diag::MetaInfo& ) override
   {
      auto promiseConfirmation = ara::core::Promise<void>();

      promiseConfirmation.SetError( ara::core::future_errc::broken_promise );

      return( promiseConfirmation.get_future() );
   }
};

/* Mock for ServiceValidation that returns other than an DiagUdsNrcErrc error */
class ServiceValidationMockForSWCErrorMethodNotImplement
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationMockForSWCErrorMethodNotImplement( const ara::core::InstanceSpecifier& specifier )
      : ServiceValidation( specifier )
   {
   }

   virtual ~ServiceValidationMockForSWCErrorMethodNotImplement()
   {
   }
};

class ServiceValidation_UT
   : public Test
{
public:
   virtual ~ServiceValidation_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   ara::core::InstanceSpecifier             m_instanceSpecifier { ara::core::StringView( "dummy" ) };
   std::shared_ptr<IUdsServiceSkeletonMock> m_iUdsSkeletonMock_p { std::make_shared<IUdsServiceSkeletonMock>() };
   std::shared_ptr<IUdsServiceSkeletonMock> m_iUdsSkeletonNullMock_p;
   AbstractUdsServiceSkeletonFactoryMock&   m_skeletonFactoryMock = (AbstractUdsServiceSkeletonFactoryMock&) AbstractUdsServiceSkeletonFactoryMock::getConcreteFactory();;
};

// Constructor
TEST_F( ServiceValidation_UT, ServiceValidationImpl_And_ServiceValidation_constructor )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   // test execute
   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );
}

//  Offer and StopOffer
TEST_F( ServiceValidation_UT, ServiceValidation_Offer_Start_Stop )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   EXPECT_CALL( *m_iUdsSkeletonMock_p, stopOffer() ).Times( 2 );

   // test execute
   serviceValidationMock.Offer();
   serviceValidationMock.StopOffer();
}

//  Offer and StopOffer ValidateSkeleton is null
TEST_F( ServiceValidation_UT, ServiceValidation_Offer_Start_Stop_ValidateSkeleton_is_null )
{
   // prepare
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonNullMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonNullMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   // test execute
   serviceValidationMock.Offer();
   serviceValidationMock.StopOffer();
}

//  Offer and StopOffer ConfirmationSkeleton is null
TEST_F( ServiceValidation_UT, ServiceValidation_Offer_Start_Stop_ConfirmationSkeleton_is_null )
{
   // prepare
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonNullMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   // test execute
   serviceValidationMock.Offer();
   serviceValidationMock.StopOffer();
}

// ImplProcess
TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestValidate_ReturnPositive )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestConfirmation_ReturnPositive )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t>                                                   data        = { 0x01 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestValidate_ReturnNRC_DiagUdsNrcErrc )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorDiagUdsNrcErrc serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoProcessingNoResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestConfirmation_ReturnNRC_DiagUdsNrcErrc )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorDiagUdsNrcErrc serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t>                                                   data        = { 0x01 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kNoProcessingNoResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestValidate_ReturnNRC_NotDiagUdsNrcErrc )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorNotDiagUdsNrcErrc serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestConfirmation_ReturnNRC_NotDiagUdsNrcErrc )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorNotDiagUdsNrcErrc serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t>                                                   data        = { 0x01 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestInvalid )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_NotOffer )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_NotValidateImplment )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorMethodNotImplement serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data        = { 0x10, 0x02 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_NotConfirmationImplement )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMockForSWCErrorMethodNotImplement serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation;
   ara::core::Vector<uint8_t>                                                   data        = { 0x01 };
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
}

TEST_F( ServiceValidation_UT, ServiceValidationImpl_ImplProcess_Offer_RequestDataEmpty )
{
   // prepare
   EXPECT_CALL( *m_iUdsSkeletonMock_p, registerHandler( _, _ ) ).Times( 2 );

   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );
   EXPECT_CALL( m_skeletonFactoryMock, getSkeleton( _, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation ) )
   .Times( 1 )
   .WillOnce( Return( m_iUdsSkeletonMock_p ) );

   ServiceValidationMock serviceValidationMock( m_instanceSpecifier );

   EXPECT_CALL( *m_iUdsSkeletonMock_p, offer() ).Times( 2 );
   serviceValidationMock.Offer();

   // test execute
   uint32_t                                                                     requestId { 1U };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                 requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate;
   ara::core::Vector<uint8_t>                                                   data;
   ara::core::Span<const uint8_t>                                               requestData( data );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };

   ASSERT_EQ( serviceValidationMock.m_impl->process( requestId, requestType, requestData, meta_info ).get().getResponseCode(),
              bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}
