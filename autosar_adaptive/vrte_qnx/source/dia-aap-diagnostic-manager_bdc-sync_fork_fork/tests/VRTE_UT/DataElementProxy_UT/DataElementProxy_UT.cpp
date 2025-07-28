//! @copyright 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <array>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ara/core/promise.h>
#include <dia_Message.h>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::ByMove;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#define private   public
#include <dia/vrte/rbdiag/diagnosticservices/DataElementProxy.h>
#undef private

class DataElementProxy_UT
   : public Test
{
public:
   DataElementProxy_UT()
      : ::testing::Test()
   {
   }

   virtual ~DataElementProxy_UT()
   {
   }

   std::uint32_t fillProcessProxyList( int f_numberOfgDataElementsToFill )
   {
      std::uint32_t totalDataLength = 0;

      m_mockUdsServiceHandlerWrapper_sp = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      m_processProxyHandlerList.resize( 0 );

      for(int i = 0; i < f_numberOfgDataElementsToFill; i++)
      {
         m_processProxyHandlerObj.processProxy = m_mockUdsServiceHandlerWrapper_sp;
         ara::core::String instance { "isp" + std::to_string( i + 1 ) };
         m_processProxyHandlerObj.araDiagInstanceSpecifier = instance;
         m_processProxyHandlerObj.minDataElementLength     = i + 1;
         m_processProxyHandlerObj.byteOffset               = totalDataLength;
         m_processProxyHandlerList.push_back( m_processProxyHandlerObj );
         totalDataLength += m_processProxyHandlerObj.minDataElementLength;
      }
      fillResponseVector();

      return totalDataLength;
   }

   void fillResponseVector()
   {
      m_responseVectors.clear();
      m_finalRespVec.clear();

      for(std::uint16_t idx = 0; idx < m_processProxyHandlerList.size(); idx++)
      {
         std::vector<std::uint8_t> tempVector;

         for(std::uint8_t i = 0; i < m_processProxyHandlerList[idx].minDataElementLength; i++)
         {
            tempVector.push_back( i );
            m_finalRespVec.push_back( i );
         }
         m_responseVectors.push_back( tempVector );
      }
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> m_mockUdsServiceHandlerWrapper_sp;
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>            m_dataElementProxy_sp;
   std::vector<dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler>             m_processProxyHandlerList;
   dia::vrte::rbdiag::diagnosticservices::ProcessProxyHandler                          m_processProxyHandlerObj;
   std::vector<std::uint8_t>                                                           m_finalRespVec;
   std::vector<std::vector<std::uint8_t>>                                              m_responseVectors;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock                         m_serviceRequestMock;
};

/// Test the functionality of read call with four data elements in vector.
/// Validate that, final response is generated once all the data element promises are set and response byte vector is combination of responses from all the data elements.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadSucess )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 4 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse4( std::move( m_responseVectors[3] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp4" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[3].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[3].set_value( serviceResponse4 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call empty data element list.
/// Validate that, with the consideration of internal data elements, empty vector is returned.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithEmptyList )
{
   std::vector<std::uint8_t> finalRespVec( 12 );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), 12 );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, 12 );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), finalRespVec.size() );
   EXPECT_THAT( finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call with three data elements in vector when responses transmitted from application are not within order.
/// Validate that, final response is generated once all the data element promises are set and response byte vector is combination of responses from all the data elements in proper order.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadSucess_WithResponseSetInDifferentOrder )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 3 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   //Promises are set out of order.
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call with five data elements in vector when one of the data element gives negative response.
/// Validate that, API forwards the same NRC and discards all other responses.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadDataelementFailure_WithResponseSetInDifferentOrder )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 5 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse4( std::move( m_responseVectors[3] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse5( std::move( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp4" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[3].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp5" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[4].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   //Promises are set out of order.
   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[3].set_value( serviceResponse4 );
   responsePromise[4].set_value( serviceResponse5 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, respVal.getResponseCode() );
   EXPECT_EQ( 0, respVal.getResponseData().size() );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call with data elements having a gap in between.
/// Validate that, final response is generated with 0x00 appended where ever there is gap in between data elements.
TEST_F( DataElementProxy_UT, DataElementProxy_Read_WithGapsInDataElements_Success )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 3 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //add gap in between data elements:
   m_processProxyHandlerList[1].byteOffset += 2;
   m_processProxyHandlerList[2].byteOffset += 2 + 4;
   totalLength                             += 6;
   m_finalRespVec.insert( m_finalRespVec.begin() + m_processProxyHandlerList[0].minDataElementLength, 2, 0x00 );
   m_finalRespVec.insert( m_finalRespVec.begin() + m_processProxyHandlerList[0].minDataElementLength + 2 + m_processProxyHandlerList[1].minDataElementLength, 4, 0x00 );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );


   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );

   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call with static data element and response for that data element is not equal to configured size.
/// Validate that, in service response NRC 0x10 shall be returned.
TEST_F( DataElementProxy_UT, DataElementProxy_Read_StaticDataElement_InvalidResponseSize )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   //append extra data byte to change the length of the response for first data element.
   m_responseVectors[1].push_back( 0x11 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, respVal.getResponseCode() );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call with only one data element of static size and response for that data element is not equal to configured size.
/// Validate that, in service response NRC 0x10 shall be returned.
TEST_F( DataElementProxy_UT, DataElementProxy_Read_LastDataElementIsStatic_InvalidResponseSize )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 1 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   //append extra data byte to change the length of the response for first data element.
   m_responseVectors[0].push_back( 0x11 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, respVal.getResponseCode() );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call where last data element is of variable size and response for that data element is greater than configured size.
/// Validate that, in service response NRC 0x14 shall be returned.
TEST_F( DataElementProxy_UT, DataElementProxy_Read_LastDataElementIsVariableSize_InvalidResponseSize )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 3 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Change to make last data elememt as Variable Length.
   totalLength                                      += 2;
   m_processProxyHandlerList[2].minDataElementLength = 0;

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   //append extra data byte to change the length of the response for last data element which is with variable data size.
   m_responseVectors[2].push_back( 0x11 );
   m_responseVectors[2].push_back( 0x22 );
   m_responseVectors[2].push_back( 0x33 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong, respVal.getResponseCode() );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call where last data element is of variable size and response for that data element is less than that of configured size.
/// Validate that, in service positive response is received and data matches with received respose.
TEST_F( DataElementProxy_UT, DataElementProxy_Read_LastDataElementIsVariableSize_Success )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 3 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Change to make last data elememt as Variable Length.
   totalLength                                      += 2;
   m_processProxyHandlerList[2].minDataElementLength = 0;

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   //append extra data byte to change the length of the response for last data element which is with variable data size.
   m_responseVectors[2].push_back( 0x11 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   //add extra byte which is added as a part of the variable size test case in the final response buffer for checking.
   m_finalRespVec.push_back( 0x11 );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of read call if response future is invalid.
/// Validate that, final response is generated with kGeneralReject as NRC.
TEST_F( DataElementProxy_UT, DataElementProxy_onServiceResponse_InvalidFuture )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].SetError( ara::core::future_errc::broken_promise );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject, respVal.getResponseCode() );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with four data elements in vector.
/// Validate that, final response is generated once all the data element promises are set and response byte vector is combination of responses from all the data elements.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPaddingSucess )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 4 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse4( std::move( m_responseVectors[3] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp4" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[3].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, 0xFFU );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[3].set_value( serviceResponse4 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call if one of the response future is invalid.
/// Validate that, final response is generated with padding value for the data element having invalid future.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_InvalidFuture )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, 0xFFU );

   responsePromise[0].SetError( ara::core::future_errc::broken_promise );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   std::fill( m_finalRespVec.begin(), m_finalRespVec.begin() + 1, 0xFF );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with five data elements and read for one of the data element returns an error.
/// Validate that, final response consist of padding value for respective data elements which are failed.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_WithStaticDataElement_NegativeResponse )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 5 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;
   std::uint8_t                                                                                                 paddingVal { 0xFFU };

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Simulate final response buffer to check with padding values for all data elements which are returning error.
   for(auto iterator = m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset; iterator != m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset + m_processProxyHandlerList[1].minDataElementLength; ++iterator)
   {
      *iterator = paddingVal;
   }

   for(auto iterator = m_finalRespVec.begin() + m_processProxyHandlerList[3].byteOffset; iterator != m_finalRespVec.begin() + m_processProxyHandlerList[3].byteOffset + m_processProxyHandlerList[3].minDataElementLength; ++iterator)
   {
      *iterator = paddingVal;
   }
   //Add some extra data in response of data element 4 to mimatch the static data element response size.
   m_responseVectors[3].push_back( 0x11 );
   m_responseVectors[3].push_back( 0x22 );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse4( std::move( m_responseVectors[3] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse5( std::move( m_responseVectors[4] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp4" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[3].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp5" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[4].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, paddingVal );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[3].set_value( serviceResponse4 );
   responsePromise[4].set_value( serviceResponse5 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with two data elements and last data element gives a negative response.
/// Validate that, final response consist of padding value for last data element data elements which is failed.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_LastDataElementNegativeResponse )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;
   std::uint8_t                                                                                                 paddingVal { 0xBBU };

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Simulate final response buffer to check with padding values for all data elements which are returning error.
   for(auto iterator = m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset; iterator != m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset + m_processProxyHandlerList[1].minDataElementLength; ++iterator)
   {
      *iterator = paddingVal;
   }

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, paddingVal );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with two data elements and last data element is fixed size and gives a positive response with invalid length.
/// Validate that, final response consist of padding value for last data element which is failed.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_LastDataElementInvalidResponseLength )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;
   std::uint8_t                                                                                                 paddingVal { 0xEEU };

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Simulate final response buffer to check with padding values for data element 2 which is going to return error due to invalid response length.
   for(auto iterator = m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset; iterator != m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset + m_processProxyHandlerList[1].minDataElementLength; ++iterator)
   {
      *iterator = paddingVal;
   }
   //Add some extra data in response of data element 2 to mimatch the static data element response size.
   m_responseVectors[1].push_back( 0x11 );
   m_responseVectors[1].push_back( 0x22 );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, paddingVal );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with two data elements and last data element is variable size and gives a positive response with invalid length.
/// Validate that, final response consist of padding value for last data element which is failed with size equal to maximum size of variable sized data element.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_VariableSizedDataElement_InvalidResponseLength )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;
   std::uint8_t                                                                                                 paddingVal { 0xEEU };

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_processProxyHandlerList[1].minDataElementLength = 0;

   //Simulate final response buffer to check with padding values for data element 2 which is going to return error due to invalid response length.
   for(auto iterator = m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset; iterator != m_finalRespVec.begin() + m_processProxyHandlerList[1].byteOffset + 2; ++iterator)
   {
      *iterator = paddingVal;
   }
   //Add some extra data in response of data element 2 to mimatch the variable sized data element response.
   m_responseVectors[1].push_back( 0x11 );
   m_responseVectors[1].push_back( 0x22 );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, paddingVal );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of readWithPadding call with four data elements and last data element is variable sized data element and application sends response with less number of bytes.
/// Validate that, final response consist of application response along with the padding till configured data elength bytes.
TEST_F( DataElementProxy_UT, DataElementProxy_ReadWithPadding_VariableDataLength_ResponseWithLessBytes )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 4 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;
   std::uint8_t                                                                                                 paddingVal { 0xFFU };

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   //Changes to make last data element as variable sized dat element
   m_processProxyHandlerList[3].minDataElementLength = 0;
   totalLength                                      += 5;

   //Simulate final response buffer to check with padding values for data element 4 where less number of bytes than configured will be trasmitted in response.
   for(auto iterator = 0; iterator < 5; iterator++)
   {
      m_finalRespVec.push_back( paddingVal );
   }

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse3( std::move( m_responseVectors[2] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse4( std::move( m_responseVectors[3] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp3" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[2].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp4" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[3].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->readWithPadding( f_message, paddingVal );

   responsePromise[0].set_value( serviceResponse1 );
   responsePromise[1].set_value( serviceResponse2 );
   responsePromise[2].set_value( serviceResponse3 );
   responsePromise[3].set_value( serviceResponse4 );

   auto respVal = finalResponseFuture.get();

   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse, respVal.getResponseCode() );
   EXPECT_EQ( respVal.getResponseData().size(), m_finalRespVec.size() );
   EXPECT_THAT( m_finalRespVec, ::testing::ContainerEq( respVal.getResponseData() ) );
   m_dataElementProxy_sp.reset();
}

/// Test the functionality of cancel call for cancellation invoked internally with two data elements.
/// Validate that, cancel call is forwarded to proxy.
TEST_F( DataElementProxy_UT, DataElementProxy_cancelSuccess )
{
   const std::uint8_t                                                                                           DATA_ELEMENT_TO_TEST { 2 };
   std::array<ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, DATA_ELEMENT_TO_TEST> responsePromise;

   auto totalLength = fillProcessProxyList( DATA_ELEMENT_TO_TEST );

   m_dataElementProxy_sp = std::make_shared<dia::vrte::rbdiag::diagnosticservices::DataElementProxy>( std::move( m_processProxyHandlerList ), totalLength );

   EXPECT_EQ( m_dataElementProxy_sp->m_maxResponseLength, totalLength );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse1( std::move( m_responseVectors[0] ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse2( std::move( m_responseVectors[1] ) );

   EXPECT_CALL( m_serviceRequestMock, UdsServiceRequest( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp1" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[0].get_future() ) ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, process( static_cast<ara::core::String>( "isp2" ), _ ) ).Times( 1 ).WillOnce( Return( ByMove( responsePromise[1].get_future() ) ) );

   std::shared_ptr<dia::ukernel::Message> f_message           = std::make_shared<dia::ukernel::Message>();
   auto                                   finalResponseFuture = m_dataElementProxy_sp->read( f_message );

   responsePromise[0].set_value( serviceResponse1 );

   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper_sp, cancel( _ ) ).Times( 2 );
   m_dataElementProxy_sp->cancel();

   m_dataElementProxy_sp.reset();
}
