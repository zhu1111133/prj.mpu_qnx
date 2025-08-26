/**
 * \file       SerializerUtil_UT.cpp
 *
 * \brief      Contains unit tests for class SerializerUtil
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
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <ara/core/future.h>
#define private   public
#include <ara/diag/generic_routine.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/internal/PrivateApi.h>
#include "bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h"
#include <bosch/vrte/dia/routine_typed_interface_ut/routine_typed_interface_ut.h>

#include <cmath>
#include "ara/diag/internal/typed_interface/typed_interface_serializer_util.h"
#include "mocks/GenericRoutineImpl_mock.h"


using ::testing::_;
using ::testing::Return;
using ::testing::Test;
using ::testing::DoAll;

using namespace bosch::vrte::dia::routine_typed_interface_ut;

class GenericRoutineSWC
   : public bosch::vrte::dia::routine_typed_interface_ut::Routine_Typed_Interface_UT
{
public:
   enum start_return_values_t
   {
      return_success,
      return_error
   };
   start_return_values_t start_will_return_error;
   start_return_values_t stop_will_return_error;
   enum subfunc_called_t
   {
      no_subfunc_called,
      start_subfunc_called,
      stop_subfunc_called,
   };
   subfunc_called_t subfunc_called;
   enum subfunc_validated_deserialized_params_t
   {
      not_subfunc_validated,
      start,
   };
   subfunc_validated_deserialized_params_t subfunc_validated_deserialized_params;
   static bool start_check_parameters_are_correct( const std::uint8_t in1, const std::int8_t in2, const std::uint16_t in3, const std::int16_t in4,
                                                   const std::uint32_t in5, const bosch::vrte::dia::routine_typed_interface_types::Int32 in6, const float in7, const bool in8,
                                                   const bosch::vrte::dia::routine_typed_interface_types::ArrayOfInt16Type in9, const bosch::vrte::dia::routine_typed_interface_types::VectorOfUInt16Type in10 )
   {
      struct ret_vals
      {
         uint8_t                                                             in1 {};
         int8_t                                                              in2 {};
         uint16_t                                                            in3 {};
         int16_t                                                             in4 {};
         uint32_t                                                            in5 {};
         bosch::vrte::dia::routine_typed_interface_types::Int32              in6 {};
         float                                                               in7 {};
         bool                                                                in8 {};
         bosch::vrte::dia::routine_typed_interface_types::ArrayOfInt16Type   a {};
         bosch::vrte::dia::routine_typed_interface_types::VectorOfUInt16Type v {};
      };
      const ret_vals expected_ret_vals = { 1, 2, 3, 4, 5, 6, (float) 1.1, true, { 0xAA, 0xBB }, { 0xCC, 0xDD } };

      if( expected_ret_vals.in1 != in1 )
      {
         return false;
      }

      if( expected_ret_vals.in2 != in2 )
      {
         return false;
      }

      if( expected_ret_vals.in3 != in3 )
      {
         return false;
      }

      if( expected_ret_vals.in4 != in4 )
      {
         return false;
      }

      if( expected_ret_vals.in5 != in5 )
      {
         return false;
      }

      if( expected_ret_vals.in6 != in6 )
      {
         return false;
      }

      if( !( std::fabs( expected_ret_vals.in7 - in7 ) < std::numeric_limits<float>::epsilon() ) )
      {
         return false;
      }

      if( expected_ret_vals.in8 != in8 )
      {
         return false;
      }

      if( expected_ret_vals.a != in9 )
      {
         return false;
      }

      if( expected_ret_vals.v != in10 )
      {
         return false;
      }

      return true;
   }

   GenericRoutineSWC( ara::core::String context )
      : bosch::vrte::dia::routine_typed_interface_ut::Routine_Typed_Interface_UT( ara::core::InstanceSpecifier( context ) )
   {
      start_will_return_error               = return_success;
      stop_will_return_error                = return_success;
      subfunc_called                        = no_subfunc_called;
      subfunc_validated_deserialized_params = not_subfunc_validated;
   }

   // Inherited via Routine_Typed_Interface_UT
   virtual ara::core::Future<StartOutput> Start( std::uint8_t in1, std::int8_t in2, std::uint16_t in3, std::int16_t in4,
                                                 std::uint32_t in5, bosch::vrte::dia::routine_typed_interface_types::Int32 in6, float in7, bool in8,
                                                 bosch::vrte::dia::routine_typed_interface_types::ArrayOfInt16Type in9, bosch::vrte::dia::routine_typed_interface_types::VectorOfUInt16Type in10, const ara::diag::MetaInfo&,
                                                 ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<StartOutput, ara::core::ErrorCode> promise;
      StartOutput                                           return_val {};

      /*in case we need to check that the generated code passes the error reported by the app back (no serialization shall occur)*/
      if( start_will_return_error == return_error )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );

         return promise.get_future();
      }
      ;

      /*app needs to be called with the correct deserialized params*/
      if( start_check_parameters_are_correct( in1, in2, in3, in4, in5, in6, in7, in8, in9, in10 ) )
      {
         this->subfunc_validated_deserialized_params = start;
      }
      /*this doesnt matter as we will inject in the serialized buffer what we want*/
      return_val.out1  = 0x01;
      return_val.out2  = 0x02;
      return_val.out3  = 0x0304;
      return_val.out4  = 0x0506;
      return_val.out5  = 0xAABBCCDD;
      return_val.out6  = 0xDDCCBBAA;
      return_val.out7  = static_cast<float>( 1.1 ); //0x3F, 0x8C, 0xCC, 0xCD,
      return_val.out8  = true;
      return_val.out9  = { 0x0A0B, 0x0C0D };
      return_val.out10 = { 0xAABB, 0xCCDD };

      promise.set_value( return_val );

      return promise.get_future();
   }

   virtual ara::core::Future<StopOutput> Stop( const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override
   {
      ara::core::Promise<StopOutput, ara::core::ErrorCode> promise {};
      StopOutput                                           return_val {};

      subfunc_called = stop_subfunc_called;

      /*in case we need to check that the generated code passes the error reported by the app back (no serialization shall occur)*/
      if( stop_will_return_error == return_error )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );

         return promise.get_future();
      }
      promise.set_value( return_val );

      return promise.get_future();
   }
};

class Routine_Typed_Interface_UT_UT
   : public Test
{
public:
   Routine_Typed_Interface_UT_UT()
      : testing::Test()
   {
   };
   virtual ~Routine_Typed_Interface_UT_UT()
   {
   }

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

///<dt>Description</dt><dd>Start_deserialize_fail_in1</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in1 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in1 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 1 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( false ) ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in2</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in2 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in2 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

   SerializerUtil_mock<uint8_t> objectmock_uint8_t;

   EXPECT_CALL( objectmock_uint8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, uint8_t>( 1 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( true ) ) );

   SerializerUtil_mock<int8_t> objectmock_int8_t;

   EXPECT_CALL( objectmock_int8_t, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::SetArgPointee<1, int8_t>( 2 ), ::testing::SetArgPointee<2, size_t>( 1 ), Return( false ) ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in3</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in3 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in3 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}


///<dt>Description</dt><dd>Start_deserialize_fail_in4</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in4 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in4 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in5</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in5 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in5 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in6</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in6 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in6 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in7</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in7 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in7 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in8</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in8 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in8 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in9</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in9 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in9 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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

   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   /* lambda func to set the array argument to {1,2} and a size of 4*/
   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_deserialize_fail_in10</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because in9 param cannot be deserialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_incorrect_length_in10 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_called_full_input_length</dd>
///<dt>Expected result</dt><dd>Check that Start() method correctly deserializes all input parameters and calls the application with the correct deserialized params</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_check_start_full_length )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );
   // we set the in1 -in10 values to {1,2,3,4,5,6,1.1,true,{0xaa, 0xbb},{0xcc,0xdd}} this has no purpose but to check that the app receive the values in its params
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

   // lambda func to set the array argument to {0xAA,0xBB} and a size of 4
   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, auto objectp, size_t* )
   {
      ( *objectp )[0] = 0xAA;
      ( *objectp )[1] = 0xBB;
   } ),
                                ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );

   SerializerUtil_mock_vector<uint16_t> objectmock_vector; // 2 elements are used in the generated code

   // lambda func to set the vector argument to {0xcc,0xdd} and a size of 4 bytes
   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll(
                 ::testing::Invoke( [this]( ara::core::Span<const uint8_t>, ara::core::Vector<uint16_t>* objectp, size_t* )
   {
      ( *objectp ).resize( 2 );
      ( *objectp )[0] = 0xCC;
      ( *objectp )[1] = 0xDD;
   } ),
                 ::testing::SetArgPointee<2, size_t>( 4 ), Return( true ) ) );


   const auto          nr_elem_array  = 2;
   const auto          nr_elem_vector = 2;
   std::vector<size_t> types_sizes    = { sizeof( uint8_t ),
                                          sizeof( int8_t ),
                                          sizeof( uint16_t ),
                                          sizeof( int16_t ),
                                          sizeof( uint32_t ),
                                          sizeof( int32_t ),
                                          sizeof( float ),
                                          sizeof( bool ),
                                          sizeof( int16_t ) * nr_elem_array,
                                          sizeof( uint16_t ) * nr_elem_vector };

   // serialize called 10 times and computeserialize() will be called 30 times(for the size of data to be serialized . and for the offset in the
   // buffer) for a total of 1*10+2*10 =30 times. The return values sum will determine the size of the final buffer
   EXPECT_CALL( objectmock_uint8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[0] ) );
   EXPECT_CALL( objectmock_int8_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[1] ) );
   EXPECT_CALL( objectmock_uint16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[2] ) );
   EXPECT_CALL( objectmock_int16_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[3] ) );
   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[4] ) );
   EXPECT_CALL( objectmock_int32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[5] ) );
   EXPECT_CALL( objectmock_float, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[6] ) );
   EXPECT_CALL( objectmock_bool, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[7] ) );
   EXPECT_CALL( objectmock_array, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[8] ) );
   EXPECT_CALL( objectmock_vector, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( types_sizes[9] ) );

   // we mock that the serialize when called will take in_x param and put it to output buffer.
   // we do this to catch for example if the instruction uint8_t* target_buffer = &operation_output.response_data[ 0 ]; from the gen code is missing/wrong
   auto total_serialized_size = 27;

   EXPECT_CALL( objectmock_uint8_t, serialize( _, total_serialized_size, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint8_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x1 = total_serialized_size - sizeof( uint8_t );//expect generated code to pass correct size equal to this value

   EXPECT_CALL( objectmock_int8_t, serialize( _, x1, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int8_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x2 = x1 - sizeof( int8_t );

   EXPECT_CALL( objectmock_uint16_t, serialize( _, x2, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint16_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x3 = x2 - sizeof( uint16_t );

   EXPECT_CALL( objectmock_int16_t, serialize( _, x3, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int16_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x4 = x3 - sizeof( int16_t );

   EXPECT_CALL( objectmock_uint32_t, serialize( _, x4, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint32_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x5 = x4 - sizeof( uint32_t );

   EXPECT_CALL( objectmock_int32_t, serialize( _, x5, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const int32_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );

   auto x6 = x5 - sizeof( int32_t );

   EXPECT_CALL( objectmock_float, serialize( _, x6, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const float* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );

   auto x7 = x6 - sizeof( float );

   EXPECT_CALL( objectmock_bool, serialize( _, x7, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const bool* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );
   auto x8 = x7 - sizeof( bool );

   EXPECT_CALL( objectmock_array, serialize( _, x8, _ ) )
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
   auto x9 = x8 - sizeof( int16_t ) * nr_elem_array;

   EXPECT_CALL( objectmock_vector, serialize( _, x9, _ ) )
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
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };

   auto                 processOutput          = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                 resp                   = processOutput.GetResult();
   std::vector<uint8_t> expected_response_data = {
      0x01,                   // uint8_t
      0x02,                   // int8_t
      0x04, 0x03,             // uint16_t
      0x06, 0x05,             // int16_t
      0xDD, 0xCC, 0xBB, 0xAA, // uint32_t
      0xAA, 0xBB, 0xCC, 0xDD, // int32_t
      0xCD, 0xCC, 0x8C, 0x3F, // float as 1.1
      0x01,                   // bool
      0x0B, 0x0A, 0x0D, 0x0C, // ArrayOfInt16Type
      0xBB, 0xAA, 0xDD, 0xCC, // VectorOfUInt16Type
   };

   EXPECT_EQ( genericRoutineMock.subfunc_validated_deserialized_params, GenericRoutineSWC::subfunc_validated_deserialized_params_t::start );
   EXPECT_TRUE( resp );
   EXPECT_EQ( resp.Value().responseData, expected_response_data );
}


///<dt>Description</dt><dd>Start_serialize_fail_out1</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out1 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out1 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out2</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out2 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out2 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out3</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out3 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out3 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out4</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out4 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out4 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out5</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out5 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out5 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out6</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out6 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out6 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out7</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out7 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out7 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out8</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out8 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out8 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out9</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out9 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out9 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_serialize_fail_out10</dd>
///<dt>Expected result</dt><dd>Check that kIncorrectMessageLengthOrInvalidFormat is returned by Start(...) because out10 param cannot be serialized</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_serialize_out10 )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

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

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data  = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };
   auto                                                                         processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat );
}

///<dt>Description</dt><dd>Start_return_error</dd>
///<dt>Expected result</dt><dd>Check that Start() subfunction error is returned to the caller</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_Start_Error )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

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
   SerializerUtil_mock_array<int16_t, 2> objectmock_array; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_array, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );
   SerializerUtil_mock_vector<uint16_t> objectmock_vector; /* 2 elements are used in the generated code*/

   EXPECT_CALL( objectmock_vector, deserialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( true ) );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data = { 0x01, 0x02, 0x00, 0x03, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x07, 0x08, 0x00, 0x09, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12 };

   genericRoutineMock.start_will_return_error = GenericRoutineSWC::return_error;  /*make the Start app func returned a predefined error*/
   auto processOutput = genericRoutineMock.m_impl->interfaceObj->Start( 0xF009, request_data, meta_info, std::move( c ) );
   auto resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSubfunctionNotSupported );
}

///<dt>Description</dt><dd>Stop_called</dd>
///<dt>Expected result</dt><dd>Check that Stop() subfunction is called</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_Stop_Called )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data           = {};
   std::vector<uint8_t>                                                         expected_response_data = {};
   auto                                                                         processOutput          = genericRoutineMock.m_impl->interfaceObj->Stop( 0xF009, request_data, meta_info, std::move( c ) );
   auto                                                                         resp                   = processOutput.GetResult();

   EXPECT_TRUE( resp );
   EXPECT_EQ( genericRoutineMock.subfunc_called, GenericRoutineSWC::stop_subfunc_called );
   EXPECT_EQ( resp.Value().responseData, expected_response_data );
}

///<dt>Description</dt><dd>Stop_return_error</dd>
///<dt>Expected result</dt><dd>Check that Stop() subfunction is called and returns error</dd>
TEST( Routine_Typed_Interface_UT, Routine_Typed_Interface_Stop_Returns_Error )
{
   ara::core::String instSpec( "RbdiagUdsservicesTestApp/PPort_Rid" );
   GenericRoutineSWC genericRoutineMock( instSpec );

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   std::vector<uint8_t>                                                         request_data           = {};
   std::vector<uint8_t>                                                         expected_response_data = {};

   genericRoutineMock.stop_will_return_error = GenericRoutineSWC::return_error;
   auto processOutput = genericRoutineMock.m_impl->interfaceObj->Stop( 0xF009, request_data, meta_info, std::move( c ) );
   auto resp          = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( processOutput.GetResult().Error().Value() );

   EXPECT_EQ( genericRoutineMock.subfunc_called, GenericRoutineSWC::stop_subfunc_called );
   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSubfunctionNotSupported );
}
