/**
 * \file       DataElement_Typed_Interface_uint32_UT.cpp
 *
 * \brief      Contains unit tests for class DataElement_Typed_Interface_uint32_UT
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <bosch/vrte/dia/generic_data_element.h>
#undef private
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/internal/PrivateApi.h>
#include "bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h"
#include <bosch/vrte/dia/dataelement_typed_interface_ut/dataelement_typed_interface_uint32_ut.h>

#include <cmath>
#include "ara/diag/internal/typed_interface/typed_interface_serializer_util.h"
#include "mocks/GenericDataElementImpl_mock.h"
using ::testing::_;
using ::testing::Return;
using ::testing::Test;
using ::testing::DoAll;

using namespace bosch::vrte::dia::dataelement_typed_interface_ut;

// Anonymous namespace to allow same class name in multiple cpp files
namespace /*anonymous*/ {

class GenericDataElementSWC
   : public bosch::vrte::dia::dataelement_typed_interface_ut::DataElement_Typed_Interface_uint32_UT
{
public:
   enum return_values_t
   {
      return_success,
      return_error
   };
   return_values_t read_will_return_error;
   return_values_t write_will_return_error;
   GenericDataElementSWC( ara::core::String context )
      : bosch::vrte::dia::dataelement_typed_interface_ut::DataElement_Typed_Interface_uint32_UT( ara::core::InstanceSpecifier( context ) )
   {
      read_will_return_error  = return_success;
      write_will_return_error = return_success;
   }

   virtual ara::core::Future<Output> Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
   {
      ara::core::Promise<Output, ara::core::ErrorCode> promise;
      Output                                           return_val {};

      if( read_will_return_error == return_error )
      {
         promise.SetError( ara::diag::DiagUdsNrcErrc::kResponseTooLong );

         return promise.get_future();
      }

      return_val.data5 = 0xAABBCCDD;

      promise.set_value( return_val );

      return promise.get_future();
   }
};

} /* anonymous namespace */

class DataElement_Typed_Interface_uint32_UT_UT
   : public Test
{
public:
   DataElement_Typed_Interface_uint32_UT_UT()
      : testing::Test()
   {
   };
   virtual ~DataElement_Typed_Interface_uint32_UT_UT()
   {
   }

   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DataElement_Typed_Interface_uint32_UT::DataElement_Typed_Interface_uint32_check_Read_Invalid_length
///     :id: TS_UT_DataElement_Typed_Interface_uint32_UT_DataElement_Typed_Interface_uint32_check_Read_Invalid_length
///     :status: accepted
///     :tests: SWS_DM_00603, SWS_DM_00580, SWS_DM_00587, SWS_DM_00588, SWS_DM_00597, SWS_DM_00617
///
///     Test return value of Read function in case of serialization error.
///
///     Test Steps
///     ----------
///
///     1. Check that kGeneralReject is returned by Read(...) because data5 param cannot be serialized
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DataElement_Typed_Interface_uint32_UT, DataElement_Typed_Interface_uint32_check_Read_Invalid_length )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataElementSWC                                                        genericDataElementMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };
   SerializerUtil_mock<uint32_t>                                                objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( objectmock_uint32_t, serialize( _, _, _ ) ).Times( 1 ).WillOnce( Return( false ) );
   auto pOutput = genericDataElementMock.m_impl->interfaceObj->ReadGenericDataElement( meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DataElement_Typed_Interface_uint32_UT::DataElement_Typed_Interface_uint32_check_Read_full_length
///     :id: TS_UT_DataElement_Typed_Interface_uint32_UT_DataElement_Typed_Interface_uint32_check_Read_full_length
///     :status: accepted
///     :tests: SWS_DM_00603, SWS_DM_00580, SWS_DM_00587, SWS_DM_00588, SWS_DM_00597, SWS_DM_00617, SWS_DM_00596
///
///     Test return value of Read function in case of serialization successful.
///
///     Test Steps
///     ----------
///
///     1. Check that Read() method correctly serializes
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DataElement_Typed_Interface_uint32_UT, DataElement_Typed_Interface_uint32_check_Read_full_length )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataElementSWC                                                        genericDataElementMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   SerializerUtil_mock<uint32_t> objectmock_uint32_t;

   EXPECT_CALL( objectmock_uint32_t, computeSerializedSize( _ ) ).Times( 3 ).WillRepeatedly( Return( sizeof( uint32_t ) ) );

   EXPECT_CALL( objectmock_uint32_t, serialize( _, 4, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( ::testing::Invoke( [this]( uint8_t* targetbuffer, size_t maxsize, const uint32_t* objectp )
   {
      memcpy( targetbuffer, reinterpret_cast<const uint8_t*>( objectp ), maxsize );
   } ),
                                Return( true ) ) );

   auto pOutput = genericDataElementMock.m_impl->interfaceObj->ReadGenericDataElement( meta_info, std::move( c ) );
   auto resp    = pOutput.GetResult();

   std::vector<uint8_t> expected_response_data = {
      0xDD, 0xCC, 0xBB, 0xAA       // uint32_t
   };

   EXPECT_TRUE( resp );
   EXPECT_EQ( resp.Value().responseData, expected_response_data );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: DataElement_Typed_Interface_uint32_UT::DataElement_Typed_Interface_uint32_check_Read_Error
///     :id: TS_UT_DataElement_Typed_Interface_uint32_UT_DataElement_Typed_Interface_uint32_check_Read_Error
///     :status: accepted
///     :tests: SWS_DM_00603, SWS_DM_00580, SWS_DM_00587, SWS_DM_00588, SWS_DM_00597, SWS_DM_00617
///
///     Test return value of Read function in case of read error.
///
///     Test Steps
///     ----------
///
///     1. Check that Read() ResponseTooLong error is returned to the caller
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( DataElement_Typed_Interface_uint32_UT, DataElement_Typed_Interface_uint32_check_Read_Error )
{
   ara::core::String                                                            instSpec( "RbdiagUdsservicesTestApp/PPort_Did" );
   GenericDataElementSWC                                                        genericDataElementMock( instSpec );
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          meta_info { metaInfo };
   ara::core::Promise<void>                                                     promise;
   ara::diag::CancellationHandler                                               c { promise.get_future(), ara::diag::internal::s_privateApi };

   genericDataElementMock.read_will_return_error = GenericDataElementSWC::return_error;

   auto pOutput = genericDataElementMock.m_impl->interfaceObj->ReadGenericDataElement( meta_info, std::move( c ) );
   auto resp    = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( pOutput.GetResult().Error().Value() );

   EXPECT_EQ( resp, bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong );
}
