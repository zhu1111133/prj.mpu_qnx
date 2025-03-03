/*!
 * \file  ServiceCreator_UT.cpp
 *
 * \brief UnitTests for ServiceCreator Class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <dia/vrteplugin/rbdiag/udsservices/ServiceCreator.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

class AbstractUdsServiceFactoryMock
   : public dia::vrteplugin::rbdiag::udsservices::AbstractUdsServiceFactory
{
public:
   virtual ~AbstractUdsServiceFactoryMock()
   {
   }

   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createAuthenticationService, ( const ARADIAGDFlatBuffer::Authentication& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createEcuResetService, ( const ARADIAGDFlatBuffer::EcuReset& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createGenericService, ( const ARADIAGDFlatBuffer::GenericService& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createReadDataByIdentifier, ( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createReadDataByIdentifierElement, ( const ARADIAGDFlatBuffer::ReadDataByElement& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createReadExtDataRecordByDataElement, ( const ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createRoutineControl, ( const ARADIAGDFlatBuffer::Routine& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createSecurityAccess, ( const ARADIAGDFlatBuffer::SecurityLevel& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createServiceValidation, ( const ARADIAGDFlatBuffer::ServiceValidation& ) );
   MOCK_METHOD( std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::IActivatable>, createWriteDataByIdentifier, ( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) );
};

class ActivatableMock
   : public dia::vrteplugin::rbdiag::udsservices::IActivatable
{
public:
   virtual ~ActivatableMock()
   {
   }

   MOCK_METHOD0( activate, dia::tDiaResult() );
   MOCK_METHOD0( deactivate, dia::tDiaResult() );
};

class ServiceCreator_UT
   : public Test
{
public:
   ServiceCreator_UT()
      : ::testing::Test(),
        mpConfigurationManager( nullptr )
   {
   }

   virtual ~ServiceCreator_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      mpConfigurationManager = dia::ukernel::ConfigurationManager::getInstance();
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::ConfigurationManager::deleteInstance();
   }

   dia::ukernel::ConfigurationManager*                  mpConfigurationManager;
   AbstractUdsServiceFactoryMock                        mAbstractUdsServiceFactoryMock;
   dia::vrteplugin::rbdiag::udsservices::ServiceCreator m_serviceCreator;

   ARADIAGDFlatBuffer::Authentication                                                          m_authenticationObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Authentication*>                 m_authentications;
   ARADIAGDFlatBuffer::EcuReset                                                                m_ecuResetObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::EcuReset*>                       m_ecuResets;
   ARADIAGDFlatBuffer::GenericService                                                          m_genericServiceObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::GenericService*>                 m_genericServices;
   ARADIAGDFlatBuffer::ReadDataByElement                                                       m_readDataByElementObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*>              m_readDataByElements;
   ARADIAGDFlatBuffer::ReadDataByIdentifier                                                    m_readDataByIdentifierObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByIdentifier*>           m_readDataByIdentifier;
   ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement                                          m_readExtDataRecordByDataElementObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement*> m_readExtDataRecordByDataElement;
   ARADIAGDFlatBuffer::Routine                                                                 m_routineObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Routine*>                        m_routines;
   ARADIAGDFlatBuffer::SecurityLevel                                                           m_securityLevelObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SecurityLevel*>                  m_securityLevels;
   ARADIAGDFlatBuffer::ServiceValidation                                                       m_serviceValidationObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ServiceValidation*>              m_serviceValidation;
   ARADIAGDFlatBuffer::WriteDataByIdentifier                                                   m_writeDataByIdentifierObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::WriteDataByIdentifier*>          m_writeDataByIdentifier;
};

/// Test createServices with daemonConfigItem as nullptr.
/// Verify that createServices returns DIA_FAILED.
TEST_F( ServiceCreator_UT, createServices_daemonConfigItem_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( nullptr ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test createServices with flatbuffers as nullptr.
/// Verify that createServices returns DIA_FAILED.
TEST_F( ServiceCreator_UT, createServices_flatbuffers_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test createServices with dia_vrteplugin_rbdiag_udsservices as nullptr.
/// Verify that createServices returns DIA_FAILED.
TEST_F( ServiceCreator_UT, createServices_dia_vrteplugin_rbdiag_udsservices_nullptr )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test service creator with valid configuration
/// Verify that all types of services are created
TEST_F( ServiceCreator_UT, createServices_createAllServices )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   // create authentication
   m_authentications.push_back( &m_authenticationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createAuthenticationService( _ ) ).WillOnce( Return( nullptr ) );

   // create ecureset
   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( nullptr ) );

   // create generic service
   m_genericServices.push_back( &m_genericServiceObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createGenericService( _ ) ).WillOnce( Return( nullptr ) );

   // create read data by element
   m_readDataByElements.push_back( &m_readDataByElementObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).WillOnce( Return( nullptr ) );

   // create read data by identifier
   m_readDataByIdentifier.push_back( &m_readDataByIdentifierObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifier( _ ) ).WillOnce( Return( nullptr ) );

   // create read ext data record by DataElement
   m_readExtDataRecordByDataElement.push_back( &m_readExtDataRecordByDataElementObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readExtDataRecordByDataElements ).WillOnce( Return( &m_readExtDataRecordByDataElement ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadExtDataRecordByDataElement( _ ) ).WillOnce( Return( nullptr ) );

   // create Routine
   m_routines.push_back( &m_routineObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createRoutineControl( _ ) ).WillOnce( Return( nullptr ) );

   // create Security Level
   m_securityLevels.push_back( &m_securityLevelObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createSecurityAccess( _ ) ).WillOnce( Return( nullptr ) );

   // create Service Validation
   m_serviceValidation.push_back( &m_serviceValidationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createServiceValidation( _ ) ).WillOnce( Return( nullptr ) );

   // create write data by identifier
   m_writeDataByIdentifier.push_back( &m_writeDataByIdentifierObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createWriteDataByIdentifier( _ ) ).WillOnce( Return( nullptr ) );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
   ASSERT_EQ( m_serviceCreator.activateServices(), dia::DIA_SUCCESS );
}

/// Test createService with invalid configuration
/// Verify that services are not created
TEST_F( ServiceCreator_UT, createServices_invalidConfig )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   // create authentication
   m_authentications.push_back( &m_authenticationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createEcuResetService( _ ) ).Times( 0 );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create read ext data record by DataElement
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readExtDataRecordByDataElements ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadExtDataRecordByDataElement( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test service creator to activate services
/// Verify that services are activated
TEST_F( ServiceCreator_UT, createServices_activateServices )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, activate ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create read ext data record by data element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readExtDataRecordByDataElements ).WillOnce( Return( &m_readExtDataRecordByDataElement ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadExtDataRecordByDataElement( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_SUCCESS, m_serviceCreator.activateServices() );
}

/// Test service creator to activate services
/// Verify that activation of services fauled
TEST_F( ServiceCreator_UT, createServices_activateServicesFailed )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );

   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, activate ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create read ext data record by data element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readExtDataRecordByDataElements ).WillOnce( Return( &m_readExtDataRecordByDataElement ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadExtDataRecordByDataElement( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_FAILED, m_serviceCreator.activateServices() );
}

/// Test service creator to deactivate services
/// Verify that services are deactivated
TEST_F( ServiceCreator_UT, createServices_deactivateServices )
{
   auto daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );


   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, deactivate ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create read ext data record by data element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readExtDataRecordByDataElements ).WillOnce( Return( &m_readExtDataRecordByDataElement ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createReadExtDataRecordByDataElement( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractUdsServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
   {
      EXPECT_EQ( f_arg0, "FlatBufferPointer" );
      f_arg1 = flatBufferPtr;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( *mpConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   auto result = m_serviceCreator.createServices( *mpConfigurationManager, mAbstractUdsServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_SUCCESS, m_serviceCreator.deactivateServices() );
}
