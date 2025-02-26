//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dia/vrte/rbdiag/diagnosticservices/MetaInfoUtil.h>
#include <dia_Message.h>

using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::Test;

class MetaInfoUtil_UT
   : public Test
{
protected:
   dia::ukernel::MessageMock m_messageMock;
};

/// Normal case where all the info are successfully retrieved.
/// Verify meta info is return as expected.
TEST_F( MetaInfoUtil_UT, normal_pass_case )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( DoAll( SetArgReferee<1>( static_cast<std::uint64_t>( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kFaultMemory ) ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13400 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "RemoteIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.21" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RemotePortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13401 ), Return( dia::DIA_SUCCESS ) ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "07A7" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "2527" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kFunctional );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "1" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "192.168.115.20" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "13400" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "192.168.115.21" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "13401" ) );
}

/// Message is a nullptr
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, message_nullptr )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( nullptr );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Set context type to kDoIP.
/// Verify that context type is set to kDoIP and the other default values of meta information is return.
TEST_F( MetaInfoUtil_UT, ContextType_kDoIP )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( DoAll( SetArgReferee<1>( static_cast<std::uint64_t>( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDoIP ) ), Return( dia::DIA_SUCCESS ) ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDoIP );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve context type.
/// Verify that context type is set to default value and the other values of meta information are set accordingly.
TEST_F( MetaInfoUtil_UT, ContextType_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13400 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "RemoteIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.21" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RemotePortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13401 ), Return( dia::DIA_SUCCESS ) ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "07A7" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "2527" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kFunctional );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "1" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "192.168.115.20" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "13400" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "192.168.115.21" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "13401" ) );
}

/// Fail to retrieve tester address.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, tester_address_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
}

/// Fail to retrieve target address.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, target_address_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve functional address.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, functional_address_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Functional address return false.
/// Verify that TA type is set to kPhysical and the other values of meta information are set accordingly.
TEST_F( MetaInfoUtil_UT, functional_address_return_false )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( DoAll( SetArgReferee<1>( static_cast<std::uint64_t>( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kFaultMemory ) ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( false ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13400 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "RemoteIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.21" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RemotePortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13401 ), Return( dia::DIA_SUCCESS ) ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "07A7" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "2527" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kPhysical );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "1" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "192.168.115.20" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "13400" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "192.168.115.21" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "13401" ) );
}

/// Fail to retrieve request handle.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, request_handle_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve local IP.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, localIP_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve local port.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, local_port_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve remote IP.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, remoteIP_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13400 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "RemoteIPAddress", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}

/// Fail to retrieve remote port.
/// Verify that default values of meta information is return.
TEST_F( MetaInfoUtil_UT, remote_port_retrieval_failure )
{
   std::shared_ptr<dia::ukernel::Message> pMessage { std::make_shared<dia::ukernel::Message>() };

   EXPECT_CALL( m_messageMock, getPropertyUInt64( "MetaInfo_ContextType", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x07A7 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "TargetAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 0x2527 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyBool( "FunctionalAddressed", _ ) ).WillOnce( DoAll( SetArgReferee<1>( true ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RequestHandle", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 1 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "LocalIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.20" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "LocalPortNumber", _ ) ).WillOnce( DoAll( SetArgReferee<1>( 13400 ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyString( "RemoteIPAddress", _ ) ).WillOnce( DoAll( SetArgReferee<1>( "192.168.115.21" ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( m_messageMock, getPropertyUInt64( "RemotePortNumber", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );

   auto metaInfo = dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( pMessage );

   EXPECT_EQ( metaInfo.m_Context, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication );
   EXPECT_EQ( std::string( metaInfo.m_SA.begin(), metaInfo.m_SA.end() ), "0000" );
   EXPECT_EQ( std::string( metaInfo.m_TA.begin(), metaInfo.m_TA.end() ), "0000" );
   EXPECT_EQ( metaInfo.m_TAType, bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RequestHandle.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_LocalPort.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemoteIP.data() ) ), std::string( "" ) );
   EXPECT_EQ( std::string( reinterpret_cast<const char*>( metaInfo.m_RemotePort.data() ) ), std::string( "" ) );
}
