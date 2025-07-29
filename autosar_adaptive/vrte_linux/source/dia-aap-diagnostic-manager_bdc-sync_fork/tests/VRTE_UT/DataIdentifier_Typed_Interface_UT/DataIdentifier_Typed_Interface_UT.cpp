/**
 * \file       DataIdentifier_Typed_Interface_UT.cpp
 *
 * \brief      Contains unit tests for class DataIdentifier_Typed_Interface
 *
 * \details
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2020-2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <ara/diag/generic_data_identifier.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/internal/PrivateApi.h>
#include "bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h"
#include <bosch/vrte/dia/dataidentifier_typed_interface_ut/dataidentifier_typed_interface_ut.h>

#include <cmath>
#include "ara/diag/internal/typed_interface/typed_interface_serializer_util.h"
#include "mocks/GenericDataIdentifierImpl_mock.h"

using ::testing::_;
using ::testing::Return;
using ::testing::Test;
using ::testing::DoAll;

using namespace bosch::vrte::dia::dataidentifier_typed_interface_ut;

class GenericDataIdentifierSWC
   : public bosch::vrte::dia::dataidentifier_typed_interface_ut::DataIdentifier_Typed_Interface_UT
{
public:
   enum return_values_t
   {
      return_success,
      return_error
   };

   return_values_t read_will_return_error;
   return_values_t write_will_return_error;
   GenericDataIdentifierSWC( ara::core::String context )
      : bosch::vrte::dia::dataidentifier_typed_interface_ut::DataIdentifier_Typed_Interface_UT( ara::core::InstanceSpecifier( context ) )
   {
      read_will_return_error  = return_success;
      write_will_return_error = return_success;
   }

   virtual ara::core::Future<Output> Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      ara::core::Promise<Output> promise;
      Output                     return_val {};

      if( read_will_return_error == return_error )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kResponseTooLong );

         return promise.get_future();
      }

      return_val.data1 = 0x01;
      return_val.data2 = 0x02;
      return_val.data3 = 0x0304;
      return_val.data4 = 0x0506;
      return_val.data5 = 0xAABBCCDD;
      return_val.data6 = 0xDDCCBBAA;
      return_val.data7 = static_cast<float>( 1.1 );
      return_val.data8 = true;
      return_val.data9 = { 0x1000, 0x1001 };
      return_val.data10.push_back( 0xAAAA );
      return_val.data10.push_back( 0xBBBB );

      promise.set_value( return_val );

      return promise.get_future();
   }

   virtual ara::core::Future<void> Write( std::uint8_t, std::int8_t, std::uint16_t, std::int16_t, std::uint32_t, bosch::vrte::dia::dataidentifier_typed_interface_types::Int32, float, bool, bosch::vrte::dia::dataidentifier_typed_interface_types::Int16TypeArray, bosch::vrte::dia::dataidentifier_typed_interface_types::UInt16TypeVector, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      ara::core::Promise<void> promise;

      if( write_will_return_error == return_error )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kResponseTooLong );
      }
      else
      {
         promise.set_value();
      }

      return promise.get_future();
   }
};

class DataIdentifier_Typed_Interface_UT_UT
   : public Test
{
public:
   DataIdentifier_Typed_Interface_UT_UT()
      : testing::Test()
   {
   };
   virtual ~DataIdentifier_Typed_Interface_UT_UT()
   {
   }

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};


///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length1</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data1 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length1 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length2</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data2 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length2 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length3</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data3 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length3 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length4</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data4 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length4 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length5</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data5 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length5 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length6</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data6 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length6 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length7</dd>
///<dt>Expected result</dt><dd>Check that Read() method correctly serializes Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data7 param cannot be serialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length7 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_float, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length8</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data8 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length8 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_float, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_bool, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length9</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data9 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length9 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_float, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_bool, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_array, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Invalid_length10</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Read(...) because data10 param cannot be serialized </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Invalid_length10 )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( 0x01 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 1 ).WillRepeatedly( Return( 0x01 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_float, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_bool, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_array, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( objectmock_vector, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_full_length</dd>
///<dt>Expected result</dt><dd>Check that Read() method correctly serializes </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_full_length )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint8_t>          objectmock_uint8_t;
   SerializerUtil_mock<int8_t>           objectmock_int8_t;
   SerializerUtil_mock<uint16_t>         objectmock_uint16_t;
   SerializerUtil_mock<int16_t>          objectmock_int16_t;
   SerializerUtil_mock<uint32_t>         objectmock_uint32_t;
   SerializerUtil_mock<int32_t>          objectmock_int32_t;
   SerializerUtil_mock<float>            objectmock_float;
   SerializerUtil_mock<bool>             objectmock_bool;
   SerializerUtil_mock_array<int16_t, 2> objectmock_array;
   SerializerUtil_mock_vector<uint16_t>  objectmock_vector;

   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( uint8_t ) ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( int8_t ) ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( uint16_t ) ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( int16_t ) ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( uint32_t ) ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( int32_t ) ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( float ) ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( bool ) ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( int16_t ) * 2 ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( uint16_t ) * 2 ) );

   EXPECT_CALL( objectmock_uint8_t, serialize( _, 27, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint8_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_int8_t, serialize( _, 26, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int8_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_uint16_t, serialize( _, 25, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint16_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_int16_t, serialize( _, 23, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int16_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, 21, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint32_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_int32_t, serialize( _, 17, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int32_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_float, serialize( _, 13, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const float* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   EXPECT_CALL( objectmock_bool, serialize( _, 9, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const bool* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );

   EXPECT_CALL( objectmock_array, serialize( _, 8, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t, const auto* objectp )
   {
      for( auto&& value : *objectp )
      {
         const uint8_t* ptr = reinterpret_cast<const uint8_t*>( &value );
         memcpy( targetbuffer, ptr, sizeof( int16_t ) );
         targetbuffer = targetbuffer + 2;
      }
   } ),
                                Return( true ) ) );

   EXPECT_CALL( objectmock_vector, serialize( _, 4, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t, const ara::core::Vector<uint16_t>* objectp )
   {
      for( auto&& value : *objectp )
      {
         const uint8_t* ptr = reinterpret_cast<const uint8_t*>( &value );
         memcpy( targetbuffer, ptr, sizeof( uint16_t ) );
         targetbuffer = targetbuffer + 2;
      }
   } ),
                                Return( true ) ) );

   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = pOutput.GetResult();

   std::vector<uint8_t> expected_response_data = {
      0x01,                   // uint8_t
      0x02,                   // int8_t
      0x04, 0x03,             // uint16_t
      0x06, 0x05,             // int16_t
      0xDD, 0xCC, 0xBB, 0xAA, // uint32_t
      0xAA, 0xBB, 0xCC, 0xDD, // int32_t
      0xCD, 0xCC, 0x8C, 0x3F, // float as 1.1
      0x01,                   // bool
      0x00, 0x10, 0x01, 0x10, // array
      0xAA, 0xAA, 0xBB, 0xBB  // vector
   };

   EXPECT_TRUE( resp );
   EXPECT_EQ( resp.Value().responseData, expected_response_data );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Read_Error</dd>
///<dt>Expected result</dt><dd>Check that Read() ResponseTooLong error is returned to the caller </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Read_Error )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   genericDataIdentifierMock.read_will_return_error = GenericDataIdentifierSWC::return_error;

   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Read( 0xF18A, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_Error</dd>
///<dt>Expected result</dt><ddCheck that Write() ResponseTooLong error is returned to the caller</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_Error )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   genericDataIdentifierMock.write_will_return_error = GenericDataIdentifierSWC::return_error;
   std::vector<uint8_t> request_data = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x01, 0x10, 0x00, 0x10, 0x01, 0xAA, 0xAA, 0xBB, 0xBB };

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 0x01 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int8_t>( 0x02 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint16_t>( 0x03 ), ::testing::SetArgPointee<2, size_t>( 2 ), Return( true ) ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int16_t>( 0x04 ), ::testing::SetArgPointee<2, size_t>( 2 ), Return( true ) ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint32_t>( 0x05 ), ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int32_t>( 0x06 ), ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, float>( (float) 1.1 ), ::testing::SetArgPointee<1, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<bool> objectmock_bool;

   EXPECT_CALL( objectmock_bool, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, bool>( true ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock_array<int16_t, 2> objectmock_array; // 2 elements are used in the generated code

   // lambda func to set the array argument to {0x1000,0x1001} and a size of 4
   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, auto objectp, size_t* )
   {
      ( *objectp )[0] = 0x1000;
      ( *objectp )[1] = 0x1001;
   } ),
                                ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock_vector<uint16_t> objectmock_vector; // 2 elements are used in the generated code

   // lambda func to set the vector argument to {0xAAAA,0xBBBB} and a size of 4 bytes
   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll(
                 ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, ara::core::Vector<uint16_t>* objectp, size_t* )
   {
      ( *objectp ).resize( 2 );
      ( *objectp )[0] = 0xAAAA;
      ( *objectp )[1] = 0xBBBB;
   } ),
                 ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length_in1</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data1 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length_in1 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 1 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( false ) ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length2</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data2 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length2 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 1 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );
   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 1 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( false ) ) );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length3</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data3 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length3 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length4</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data4 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length4 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length5</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data5 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length5 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length6</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data6 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length6 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length7</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data7 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length7 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );


   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length8</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data8 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length8 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<bool> objectmock_bool;

   EXPECT_CALL( objectmock_bool, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length9</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data9 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length9 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<bool> objectmock_bool;

   EXPECT_CALL( objectmock_bool, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock_array<int16_t, 2> objectmock_array; // 2 elements are used in the generated code

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_incorrect_length10</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Write(...) because data10 param cannot be deserialized</dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_incorrect_length10 )
{
   ara::core::String        instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericDataIdentifierSWC genericDataIdentifierMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock<bool> objectmock_bool;

   EXPECT_CALL( objectmock_bool, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock_array<int16_t, 2> objectmock_array; // 2 elements are used in the generated code

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock_vector<uint16_t> objectmock_vector;

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>DataIdentifier_Typed_Interface_check_Write_full_length</dd>
///<dt>Expected result</dt><dd>Check that Write() method correctly deserializes </dd>
TEST( DataIdentifier_Typed_Interface_UT, DataIdentifier_Typed_Interface_check_Write_full_length )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataIdentifierSWC                                                     genericDataIdentifierMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 0x01 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int8_t>( 0x02 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock<uint16_t> objectmock_uint16_t;

   EXPECT_CALL( objectmock_uint16_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint16_t>( 0x03 ), ::testing::SetArgPointee<2, size_t>( 2 ), Return( true ) ) );

   SerializerUtil_mock<int16_t> objectmock_int16_t;

   EXPECT_CALL( objectmock_int16_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int16_t>( 0x04 ), ::testing::SetArgPointee<2, size_t>( 2 ), Return( true ) ) );

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint32_t>( 0x05 ), ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<int32_t> objectmock_int32_t;

   EXPECT_CALL( objectmock_int32_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int32_t>( 0x06 ), ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<float> objectmock_float;

   EXPECT_CALL( objectmock_float, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, float>( (float) 1.1 ), ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock<bool> objectmock_bool;

   EXPECT_CALL( objectmock_bool, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, bool>( true ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock_array<int16_t, 2> objectmock_array; // 2 elements are used in the generated code

   // lambda func to set the array argument to {0x1000,0x1001} and a size of 4
   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, auto objectp, size_t* )
   {
      ( *objectp )[0] = 0x1000;
      ( *objectp )[1] = 0x1001;
   } ),
                                ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock_vector<uint16_t> objectmock_vector; // 2 elements are used in the generated code

   // lambda func to set the vector argument to {0xAAAA,0xBBBB} and a size of 4 bytes
   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, ara::core::Vector<uint16_t>* objectp, size_t* )
   {
      ( *objectp ).resize( 2 );
      ( *objectp )[0] = 0xAAAA;
      ( *objectp )[1] = 0xBBBB;
   } ),
                                ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   auto pOutput = genericDataIdentifierMock.m_impl->interfaceObj->Write( 0xF18A, request_data, meta_info, std::move( c ) );
   auto resp    = pOutput.GetResult();

   EXPECT_TRUE( resp );
}
