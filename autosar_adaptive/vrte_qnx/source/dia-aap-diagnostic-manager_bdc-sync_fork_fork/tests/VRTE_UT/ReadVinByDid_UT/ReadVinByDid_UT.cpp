//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <dia/vrteplugin/rbdiag/udsservices/ReadVinByDid.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataIdentifierProxy.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>
#include <dia_ConfigurationManager.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Test;
using ::testing::NiceMock;

class ReadVinByDid_UT
   : public ::testing::Test
{
public:

   void SetUp() override
   {
      m_configurationManager_p = dia::ukernel::ConfigurationManager::getInstance();
      ON_CALL( m_araComUdsServiceHandlerWrapperManagerMock, getInstanceMock() ).WillByDefault( ReturnRef( m_araComUdsServiceHandlerWrapperManagerMock ) );
   }

   void TearDown() override
   {
      delete dia::ukernel::ConfigurationManager::mConfigmng;
      dia::ukernel::ConfigurationManager::mConfigmng = nullptr;
      m_configurationManager_p                       = nullptr;
   }

   NiceMock<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager>      m_araComUdsServiceHandlerWrapperManagerMock;
   ARADIAGDFlatBuffer::ReadDataByIdentifier                                                    m_readVinByDid;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByIdentifier*>           m_readVinByDids;
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          m_diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> m_diaVrtepluginRbdiagUdsservices;
   std::shared_ptr<dia::ukernel::ConfigurationItem>                                            m_daemonConfigItemMock_p;
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>                                   m_flatBufferPtr_p;

   dia::ukernel::ConfigurationManager*                       m_configurationManager_p { nullptr };
   dia::vrte::rbdiag::diagnosticservices::DataIdentifierMock dataIdentifierProxy;
   dia::ukernel::MessageMock                                 m_message;
   const std::string                                         M_VIN_INVALIDITY_PATTERN { std::string( 17, '0' ) };
   ARADIAGDFlatBuffer::flatbuffer::String                    m_processIdentifier { ARADIAGDFlatBuffer::flatbuffer::String( "PROCESS2" ) };
   ARADIAGDFlatBuffer::flatbuffer::String                    m_instanceSpecifier { ARADIAGDFlatBuffer::flatbuffer::String( "INSTANCE2" ) };
};

/// Test to validate behavior in case configuration manager is null pointer.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_Nullptr )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;
   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
}

/// Test to validate behavior in case daemon configuration not present in configuration tree.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_DaemonConfig_Nullptr )
{
   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case flatconfig pointer is null pointer.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_Flatbuffer_Nullptr )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case dia_vrteplugin_rbdiag_udsservices is null pointer in configuration.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_UdsServicesContainer_Nullptr )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();
   m_flatBufferPtr_p        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [this] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = m_flatBufferPtr_p;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *m_flatBufferPtr_p, dia_vrteplugin_rbdiag_udsservices ).WillOnce( Return( nullptr ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case dia_vrteplugin_rbdiag_udsservices does not have a valid container.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_NoUdsConfigured )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();
   m_flatBufferPtr_p        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   m_diaVrtepluginRbdiagUdsservices.push_back( nullptr );

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillOnce( [this] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = m_flatBufferPtr_p;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *m_flatBufferPtr_p, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservices ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case container didForVin points to nullpointer.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_DidForVinNotConfigured )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();
   m_flatBufferPtr_p        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   m_diaVrtepluginRbdiagUdsservices.push_back( &m_diaVrtepluginRbdiagUdsservice );

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillOnce( [this] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = m_flatBufferPtr_p;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *m_flatBufferPtr_p, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, didForVin ).Times( 1 ).WillOnce( Return( nullptr ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case didForVin does not have a valid container.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_DidForVinPointsToNull )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();
   m_flatBufferPtr_p        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   m_diaVrtepluginRbdiagUdsservices.push_back( &m_diaVrtepluginRbdiagUdsservice );
   m_readVinByDids.push_back( nullptr );

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillOnce( [this] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = m_flatBufferPtr_p;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *m_flatBufferPtr_p, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, didForVin ).Times( 2 ).WillRepeatedly( Return( &m_readVinByDids ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case process identifier is not configured for didForVin container.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_rbdiagProcessIdentifier_nullptr )
{
   m_daemonConfigItemMock_p = std::make_shared<dia::ukernel::ConfigurationItem>();
   m_flatBufferPtr_p        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   m_diaVrtepluginRbdiagUdsservices.push_back( &m_diaVrtepluginRbdiagUdsservice );
   m_readVinByDids.push_back( &m_readVinByDid );

   EXPECT_CALL( *m_configurationManager_p, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_daemonConfigItemMock_p ) );
   EXPECT_CALL( *m_daemonConfigItemMock_p, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillOnce( [this] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = m_flatBufferPtr_p;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *m_flatBufferPtr_p, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &m_diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, didForVin ).Times( 2 ).WillRepeatedly( Return( &m_readVinByDids ) );

   EXPECT_CALL( m_readVinByDid, rbdiagProcessIdentifier ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_readVinByDid, dataIdentifier ).Times( 1 ).WillOnce( Return( 0xF190 ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case instance specifier is not configured for didForVin container.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, didForVinConfigPtr_rbdiagInstanceSpecifier_nullptr )
{
   EXPECT_CALL( m_readVinByDid, rbdiagProcessIdentifier ).Times( 1 ).WillOnce( Return( &m_processIdentifier ) );
   EXPECT_CALL( m_readVinByDid, rbdiagInstanceSpecifier ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( m_readVinByDid, dataIdentifier ).Times( 1 ).WillOnce( Return( 0xF190 ) );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case configuration for didForVin container is valid but application timesout while sending VIN.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, readDynamicVIN_DidForVin_FutureTimeout )
{
   EXPECT_CALL( m_readVinByDid, rbdiagProcessIdentifier ).Times( 2 ).WillRepeatedly( Return( &m_processIdentifier ) );
   EXPECT_CALL( m_readVinByDid, rbdiagInstanceSpecifier ).Times( 2 ).WillRepeatedly( Return( &m_instanceSpecifier ) );

   EXPECT_CALL( m_message, setPropertyUInt64( "MetaInfo_ContextType", 3 ) ).Times( 1 );

   EXPECT_CALL( m_readVinByDid, dataIdentifier ).Times( 1 ).WillOnce( Return( 0xF190 ) );
   EXPECT_CALL( m_readVinByDid, minResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( m_readVinByDid, maxResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( dataIdentifierProxy, constructor( _, _, _ ) ).Times( 1 ).WillOnce( testing::Invoke( []( const dia::vrte::rbdiag::diagnosticservices::DidConfig& f_didData,
                                                                                                        std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&&,                 //f_process_proxy
                                                                                                        ara::core::String&& f_ara_diag_instance_specifier )
   {
      EXPECT_EQ( 0xF190, f_didData.did );
      EXPECT_EQ( 17, f_didData.minRespLength );
      EXPECT_EQ( 17, f_didData.maxRespLength );
      EXPECT_EQ( "INSTANCE2", f_ara_diag_instance_specifier );
   } ) );

   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> promise;

   EXPECT_CALL( dataIdentifierProxy, read( _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      return std::move( promise.get_future() );
   } );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case configuration for didForVin container is valid but application sends negative response.
/// Validate that error log is printed and readDynamicVIN() return invalidity pattern.
TEST_F( ReadVinByDid_UT, readDynamicVIN_DidForVin_NegativeResponsereceived )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> promise;

   EXPECT_CALL( m_readVinByDid, rbdiagProcessIdentifier ).Times( 2 ).WillRepeatedly( Return( &m_processIdentifier ) );
   EXPECT_CALL( m_readVinByDid, rbdiagInstanceSpecifier ).Times( 2 ).WillRepeatedly( Return( &m_instanceSpecifier ) );

   EXPECT_CALL( m_message, setPropertyUInt64( "MetaInfo_ContextType", 3 ) ).Times( 1 );

   EXPECT_CALL( m_readVinByDid, dataIdentifier ).Times( 1 ).WillOnce( Return( 0xF190 ) );
   EXPECT_CALL( m_readVinByDid, minResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( m_readVinByDid, maxResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( dataIdentifierProxy, constructor( _, _, _ ) ).Times( 1 ).WillOnce( testing::Invoke( []( const dia::vrte::rbdiag::diagnosticservices::DidConfig& f_didData,
                                                                                                        std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&&,                 //f_process_proxy
                                                                                                        ara::core::String&& f_ara_diag_instance_specifier )
   {
      EXPECT_EQ( 0xF190, f_didData.did );
      EXPECT_EQ( 17, f_didData.minRespLength );
      EXPECT_EQ( 17, f_didData.maxRespLength );
      EXPECT_EQ( "INSTANCE2", f_ara_diag_instance_specifier );
   } ) );
   EXPECT_CALL( dataIdentifierProxy, read( _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
      promise.set_value( serviceResponse );

      return std::move( promise.get_future() );
   } );

   EXPECT_EQ( M_VIN_INVALIDITY_PATTERN, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}

/// Test to validate behavior in case application sends valid vehicle identification numner.
/// Validate that vin returned by readDynamicVIN() matches against the one sent from application.
TEST_F( ReadVinByDid_UT, readDynamicVIN_DidForVin_PositiveResponse )
{
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> promise;

   EXPECT_CALL( m_readVinByDid, rbdiagProcessIdentifier ).Times( 2 ).WillRepeatedly( Return( &m_processIdentifier ) );
   EXPECT_CALL( m_readVinByDid, rbdiagInstanceSpecifier ).Times( 2 ).WillRepeatedly( Return( &m_instanceSpecifier ) );

   EXPECT_CALL( m_message, setPropertyUInt64( "MetaInfo_ContextType", 3 ) ).Times( 1 );

   EXPECT_CALL( m_readVinByDid, dataIdentifier ).Times( 1 ).WillOnce( Return( 0xF190 ) );
   EXPECT_CALL( m_readVinByDid, minResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( m_readVinByDid, maxResponseLength ).Times( 1 ).WillOnce( Return( 17 ) );
   EXPECT_CALL( dataIdentifierProxy, constructor( _, _, _ ) ).Times( 1 ).WillOnce( testing::Invoke( []( const dia::vrte::rbdiag::diagnosticservices::DidConfig& f_didData,
                                                                                                        std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&&,                 //f_process_proxy
                                                                                                        ara::core::String&& f_ara_diag_instance_specifier )
   {
      EXPECT_EQ( 0xF190, f_didData.did );
      EXPECT_EQ( 17, f_didData.minRespLength );
      EXPECT_EQ( 17, f_didData.maxRespLength );
      EXPECT_EQ( "INSTANCE2", f_ara_diag_instance_specifier );
   } ) );
   EXPECT_CALL( dataIdentifierProxy, read( _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::vector<std::uint8_t>{ '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '1', '2', '3', '4', '5', '6', '7' } );
      promise.set_value( serviceResponse );

      return std::move( promise.get_future() );
   } );

   EXPECT_EQ( "12345678901234567", dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN() );
}
