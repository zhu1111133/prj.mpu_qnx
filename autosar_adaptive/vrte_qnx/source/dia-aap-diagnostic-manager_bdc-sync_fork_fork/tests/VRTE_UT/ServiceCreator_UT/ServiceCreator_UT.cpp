//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <dia/vrte/rbdiag/diagnosticservices/ServiceCreator.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

class AbstractServiceFactoryMock
   : public dia::vrte::rbdiag::diagnosticservices::AbstractServiceFactory
{
public:
   virtual ~AbstractServiceFactoryMock()
   {
   }

   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createAuthenticationService, ( const ARADIAGDFlatBuffer::Authentication& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createEcuResetService, ( const ARADIAGDFlatBuffer::EcuReset& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createGenericService, ( const ARADIAGDFlatBuffer::GenericService& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createReadDataByIdentifier, ( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createReadDataByIdentifierElement, ( const ARADIAGDFlatBuffer::ReadDataByElement& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createRoutineControl, ( const ARADIAGDFlatBuffer::Routine& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createSecurityAccess, ( const ARADIAGDFlatBuffer::SecurityLevel& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createServiceValidation, ( const ARADIAGDFlatBuffer::ServiceValidation& ) );
   MOCK_METHOD( std::shared_ptr<dia::ukernel::IActivatable>, createWriteDataByIdentifier, ( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) );
};

class ActivatableMock
   : public dia::ukernel::IActivatable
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
      : ::testing::Test()
   {
   }

   AbstractServiceFactoryMock                            mAbstractServiceFactoryMock;
   dia::vrte::rbdiag::diagnosticservices::ServiceCreator m_serviceCreator;

   ARADIAGDFlatBuffer::Authentication                                                 m_authenticationObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Authentication*>        m_authentications;
   ARADIAGDFlatBuffer::EcuReset                                                       m_ecuResetObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::EcuReset*>              m_ecuResets;
   ARADIAGDFlatBuffer::GenericService                                                 m_genericServiceObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::GenericService*>        m_genericServices;
   ARADIAGDFlatBuffer::ReadDataByElement                                              m_readDataByElementObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByElement*>     m_readDataByElements;
   ARADIAGDFlatBuffer::ReadDataByIdentifier                                           m_readDataByIdentifierObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ReadDataByIdentifier*>  m_readDataByIdentifier;
   ARADIAGDFlatBuffer::Routine                                                        m_routineObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::Routine*>               m_routines;
   ARADIAGDFlatBuffer::SecurityLevel                                                  m_securityLevelObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SecurityLevel*>         m_securityLevels;
   ARADIAGDFlatBuffer::ServiceValidation                                              m_serviceValidationObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::ServiceValidation*>     m_serviceValidation;
   ARADIAGDFlatBuffer::WriteDataByIdentifier                                          m_writeDataByIdentifierObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::WriteDataByIdentifier*> m_writeDataByIdentifier;
};

/// Test service creator with valid configuration
/// Verify that all types of services are created
TEST_F( ServiceCreator_UT, createServices_createAllServices )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   // create authentication
   m_authentications.push_back( &m_authenticationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createAuthenticationService( _ ) ).WillOnce( Return( nullptr ) );

   // create ecureset
   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( nullptr ) );

   // create generic service
   m_genericServices.push_back( &m_genericServiceObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createGenericService( _ ) ).WillOnce( Return( nullptr ) );

   // create read data by element
   m_readDataByElements.push_back( &m_readDataByElementObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).WillOnce( Return( nullptr ) );

   // create read data by identifier
   m_readDataByIdentifier.push_back( &m_readDataByIdentifierObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifier( _ ) ).WillOnce( Return( nullptr ) );

   // create Routine
   m_routines.push_back( &m_routineObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createRoutineControl( _ ) ).WillOnce( Return( nullptr ) );

   // create Security Level
   m_securityLevels.push_back( &m_securityLevelObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createSecurityAccess( _ ) ).WillOnce( Return( nullptr ) );

   // create Service Validation
   m_serviceValidation.push_back( &m_serviceValidationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createServiceValidation( _ ) ).WillOnce( Return( nullptr ) );

   // create write data by identifier
   m_writeDataByIdentifier.push_back( &m_writeDataByIdentifierObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createWriteDataByIdentifier( _ ) ).WillOnce( Return( nullptr ) );

   auto result = m_serviceCreator.createServices( diaVrtepluginRbdiagUdsservice, mAbstractServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
   ASSERT_EQ( m_serviceCreator.activateServices(), dia::DIA_SUCCESS );
}

/// Test createService with invalid configuration
/// Verify that services are not created
TEST_F( ServiceCreator_UT, createServices_invalidConfig )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   // create authentication
   m_authentications.push_back( &m_authenticationObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createEcuResetService( _ ) ).Times( 0 );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( nullptr );
   EXPECT_CALL( mAbstractServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   auto result = m_serviceCreator.createServices( diaVrtepluginRbdiagUdsservice, mAbstractServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test service creator to activate services
/// Verify that services are activated
TEST_F( ServiceCreator_UT, createServices_activateServices )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, activate ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   auto result = m_serviceCreator.createServices( diaVrtepluginRbdiagUdsservice, mAbstractServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_SUCCESS, m_serviceCreator.activateServices() );
}

/// Test service creator to activate services
/// Verify that activation of services fauled
TEST_F( ServiceCreator_UT, createServices_activateServicesFailed )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, activate ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   auto result = m_serviceCreator.createServices( diaVrtepluginRbdiagUdsservice, mAbstractServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_FAILED, m_serviceCreator.activateServices() );
}

/// Test service creator to deactivate services
/// Verify that services are deactivated
TEST_F( ServiceCreator_UT, createServices_deactivateServices )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   // create authentication
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authentications ).WillOnce( Return( &m_authentications ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createAuthenticationService( _ ) ).Times( 0 );

   // create ecureset
   auto ecuReset = std::make_shared<ActivatableMock>();

   m_ecuResets.push_back( &m_ecuResetObj );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, ecuResets ).WillOnce( Return( &m_ecuResets ) );
   EXPECT_CALL( *ecuReset, deactivate ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createEcuResetService( _ ) ).WillOnce( Return( ecuReset ) );

   // create generic service
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, genericServices ).WillOnce( Return( &m_genericServices ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createGenericService( _ ) ).Times( 0 );

   // create read data by element
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByElements ).WillOnce( Return( &m_readDataByElements ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifierElement( _ ) ).Times( 0 );

   // create read data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, readDataByIdentifiers ).WillOnce( Return( &m_readDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createReadDataByIdentifier( _ ) ).Times( 0 );

   // create Routine
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, routines ).WillOnce( Return( &m_routines ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createRoutineControl( _ ) ).Times( 0 );

   // create Security Level
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, securityLevels ).WillOnce( Return( &m_securityLevels ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createSecurityAccess( _ ) ).Times( 0 );

   // create Service Validation
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, serviceValidations ).WillOnce( Return( &m_serviceValidation ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createServiceValidation( _ ) ).Times( 0 );

   // create write data by identifier
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, writeDataByIdentifiers ).WillOnce( Return( &m_writeDataByIdentifier ) );
   EXPECT_CALL( mAbstractServiceFactoryMock, createWriteDataByIdentifier( _ ) ).Times( 0 );

   auto result = m_serviceCreator.createServices( diaVrtepluginRbdiagUdsservice, mAbstractServiceFactoryMock );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   ASSERT_EQ( dia::DIA_SUCCESS, m_serviceCreator.deactivateServices() );
}
