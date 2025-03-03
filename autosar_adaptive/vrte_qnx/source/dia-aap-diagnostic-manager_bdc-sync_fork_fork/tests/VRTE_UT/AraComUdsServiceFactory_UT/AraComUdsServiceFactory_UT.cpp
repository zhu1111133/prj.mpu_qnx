//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#define protected   public
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>
#undef protected

#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>

#include "aradiagd_flatcfg_generated.h"
#include <ara/core/vector.h>
#include <dia/dia_SecurityLevelConfiguration.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

using ::testing::_;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Test;
using ::testing::NiceMock;

class AraComUdsServiceFactory_UT
   : public Test
{
public:
   AraComUdsServiceFactory_UT()
   {
      ON_CALL( araComUdsServiceHandlerWrapperManagerMock, getInstanceMock() ).WillByDefault( ReturnRef( araComUdsServiceHandlerWrapperManagerMock ) );
   }

   NiceMock<dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager> araComUdsServiceHandlerWrapperManagerMock;
   dia::vrteplugin::rbdiag::udsservices::AraComUdsServiceFactory                          araComUdsServiceFactoryObj;
};


std::shared_ptr<dia::security::SecurityLevelConfigurationMock> dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr = nullptr;

/// Testing createEcuResetService when ecuResetName() returns nullptr.
/// Verify that EcuReset service is not created and createEcuResetService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createEcuResetService_ecuResetName_nullptr )
{
   ARADIAGDFlatBuffer::EcuReset ecuReset;

   EXPECT_CALL( ecuReset, type() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( ecuReset, ecuResetName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   auto result = araComUdsServiceFactoryObj.createEcuResetService( ecuReset );

   EXPECT_EQ( nullptr, result );
}

/// Testing createEcuResetService when rbdiagProcessIdentifier() returns nullptr.
/// Verify that EcuReset service is not created and createEcuResetService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createEcuResetService_rbdiagProcessIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::EcuReset           ecuReset;
   ARADIAGDFlatBuffer::flatbuffer::String resetName( "KEYOFFON" );

   EXPECT_CALL( ecuReset, type() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( ecuReset, ecuResetName() ).Times( 1 ).WillOnce( Return( &resetName ) );
   EXPECT_CALL( ecuReset, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createEcuResetService( ecuReset );

   EXPECT_EQ( nullptr, result );
}

/// Testing createEcuResetService when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that EcuReset service is not created and createEcuResetService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createEcuResetService_rbdiagInstanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::EcuReset           ecuReset;
   ARADIAGDFlatBuffer::flatbuffer::String resetName( "KEYOFFON" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );

   EXPECT_CALL( ecuReset, type() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( ecuReset, ecuResetName() ).Times( 1 ).WillOnce( Return( &resetName ) );
   EXPECT_CALL( ecuReset, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( ecuReset, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createEcuResetService( ecuReset );

   EXPECT_EQ( nullptr, result );
}

/// Testing createEcuResetService with all valid conditions.
/// Verify that EcuReset service is created and createEcuResetService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createEcuResetService_success )
{
   ARADIAGDFlatBuffer::EcuReset           ecuReset;
   ARADIAGDFlatBuffer::flatbuffer::String resetName( "KEYOFFON" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( ecuReset, type() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( ecuReset, ecuResetName() ).Times( 2 ).WillRepeatedly( Return( &resetName ) );
   EXPECT_CALL( ecuReset, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( ecuReset, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createEcuResetService( ecuReset );

   EXPECT_NE( nullptr, result );
}

/// Testing createReadDataByIdentifierService when rbdiagProcessIdentifier() returns nullptr.
/// Verify that ReadDataByIdentifier service is not created and createReadDataByIdentifierService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRdbiService_rbdiagProcessIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::ReadDataByIdentifier rdbi;

   EXPECT_CALL( rdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( rdbi, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifier( rdbi );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierService when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that ReadDataByIdentifier service is not created and createReadDataByIdentifierService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRdbiService_rbdiagInstanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::ReadDataByIdentifier rdbi;
   ARADIAGDFlatBuffer::flatbuffer::String   processIdentifier( "PROCESS1" );

   EXPECT_CALL( rdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( rdbi, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( rdbi, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifier( rdbi );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierService with all valid conditions.
/// Verify that ReadDataByIdentifier service is created and createReadDataByIdentifierService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createRdbiService_success )
{
   ARADIAGDFlatBuffer::ReadDataByIdentifier rdbi;
   ARADIAGDFlatBuffer::flatbuffer::String   processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String   instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( rdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( rdbi, minResponseLength() ).WillRepeatedly( Return( 0 ) );
   EXPECT_CALL( rdbi, maxResponseLength() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( rdbi, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( rdbi, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifier( rdbi );

   EXPECT_NE( nullptr, result );
}

/// Testing createReadDataByIdentifierElement when dataParameters() returns nullptr.
/// Verify that ReadDataByIdentifierElement service is not created and createReadDataByIdentifierElement returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_dataParameter_nullptr )
{
   auto readDataByElementPtr = std::make_shared<ARADIAGDFlatBuffer::ReadDataByElement>();

   ARADIAGDFlatBuffer::ReadDataByElement readDataByElement;

   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierElement when rbdiagProcessIdentifier() returns nullptr.
/// Verify that ReadDataByIdentifierElement service is not created and createReadDataByIdentifierElement returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_rbdiagProcessIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::ReadDataByElement                 readDataByElement;
   ARADIAGDFlatBuffer::DataParameter                     dataParameterObj;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVec;

   dataParameterVec.push_back( &dataParameterObj );

   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVec ) );
   EXPECT_CALL( dataParameterObj, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierElement when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that ReadDataByIdentifierElement service is not created and createReadDataByIdentifierElement returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_rbdiagInstanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::ReadDataByElement readDataByElement;

   ARADIAGDFlatBuffer::DataParameter                     dataParameterObj;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVec;

   dataParameterVec.push_back( &dataParameterObj );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );

   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVec ) );
   EXPECT_CALL( dataParameterObj, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( dataParameterObj, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierElement with no dataParamter i.e. 0 DataElements configured.
/// Verify that ReadDataByIdentifierElement service service is created and createReadDataByIdentifierElement returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_NoDataParameters )
{
   ARADIAGDFlatBuffer::ReadDataByElement                 readDataByElement;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVec;

   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVec ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierElement with vector consisting of nullpointer
/// Verify that ReadDataByIdentifierElement service service is not created and createReadDataByIdentifierElement returns nullptr.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_DataParametersNullptr )
{
   ARADIAGDFlatBuffer::ReadDataByElement                 readDataByElement;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVec;

   dataParameterVec.push_back( nullptr );
   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVec ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_EQ( nullptr, result );
}

/// Testing createReadDataByIdentifierElement with all valid conditions.
/// Verify that ReadDataByIdentifierElement service service is created and createReadDataByIdentifierElement returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createReadDataByIdentifierElement_Success )
{
   ARADIAGDFlatBuffer::ReadDataByElement                 readDataByElement;
   ARADIAGDFlatBuffer::DataParameter                     dataParameterObj1, dataParameterObj2;
   ara::core::Vector<ARADIAGDFlatBuffer::DataParameter*> dataParameterVec;

   dataParameterVec.push_back( &dataParameterObj1 );
   dataParameterVec.push_back( &dataParameterObj2 );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier1( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier2( "PROCESS2" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier1( "INSTANCE1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier2( "INSTANCE2" );

   EXPECT_CALL( readDataByElement, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF193 ) );
   EXPECT_CALL( readDataByElement, maxResponseLength() ).Times( 1 ).WillOnce( Return( 5 ) );
   EXPECT_CALL( readDataByElement, dataParameters() ).Times( 1 ).WillOnce( Return( &dataParameterVec ) );
   EXPECT_CALL( dataParameterObj1, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier1 ) );
   EXPECT_CALL( dataParameterObj1, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier1 ) );
   EXPECT_CALL( dataParameterObj1, minDataElementLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( dataParameterObj1, byteOffset() ).Times( 1 ).WillOnce( Return( 0 ) );
   EXPECT_CALL( dataParameterObj2, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier2 ) );
   EXPECT_CALL( dataParameterObj2, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier2 ) );
   EXPECT_CALL( dataParameterObj2, minDataElementLength() ).Times( 1 ).WillOnce( Return( 4 ) );
   EXPECT_CALL( dataParameterObj2, byteOffset() ).Times( 1 ).WillOnce( Return( 1 ) );

   auto result = araComUdsServiceFactoryObj.createReadDataByIdentifierElement( readDataByElement );

   EXPECT_NE( nullptr, result );
}

/// Testing createWriteDataByIdentifierService when rbdiagProcessIdentifier() returns nullptr.
/// Verify that WritesDataByIdentifier service is not created and createWriteDataByIdentifierService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createWdbiService_rbdiagProcessIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::WriteDataByIdentifier wdbi;

   EXPECT_CALL( wdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( wdbi, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createWriteDataByIdentifier( wdbi );

   EXPECT_EQ( nullptr, result );
}

/// Testing createWriteDataByIdentifierService when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that WriteDataByIdentifier service is not created and createWriteDataByIdentifierService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createWdbiService_rbdiagInstanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::WriteDataByIdentifier wdbi;
   ARADIAGDFlatBuffer::flatbuffer::String    processIdentifier( "PROCESS1" );

   EXPECT_CALL( wdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( wdbi, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( wdbi, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createWriteDataByIdentifier( wdbi );

   EXPECT_EQ( nullptr, result );
}

/// Testing createWriteDataByIdentifierService with all valid conditions.
/// Verify that WriteDataByIdentifier service is created and createWriteDataByIdentifierService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createWdbiService_success )
{
   ARADIAGDFlatBuffer::WriteDataByIdentifier wdbi;
   ARADIAGDFlatBuffer::flatbuffer::String    processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String    instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( wdbi, dataIdentifier() ).Times( 1 ).WillOnce( Return( 0xF1AC ) );
   EXPECT_CALL( wdbi, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( wdbi, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createWriteDataByIdentifier( wdbi );

   EXPECT_NE( nullptr, result );
}

/// Testing createGenericService when rbdiagProcessIdentifier() returns nullptr.
/// Verify that Generic service is not created and createGenericService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createGenericService_rbdiagProcessIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::GenericService genericService;

   EXPECT_CALL( genericService, serviceId() ).Times( 1 ).WillOnce( Return( 0x36 ) );
   EXPECT_CALL( genericService, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createGenericService( genericService );

   EXPECT_EQ( nullptr, result );
}

/// Testing createGenericService when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that Generic service is not created and createGenericService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createGenericService_rbdiagInstanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::GenericService     genericService;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );

   EXPECT_CALL( genericService, serviceId() ).Times( 1 ).WillOnce( Return( 0x36 ) );
   EXPECT_CALL( genericService, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( genericService, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createGenericService( genericService );

   EXPECT_EQ( nullptr, result );
}

/// Testing createGenericService with all valid conditions and hasSubfunction is true.
/// Verify that Generic service is created and createGenericService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createGenericService_CommControl_success )
{
   ARADIAGDFlatBuffer::GenericService     genericService;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( genericService, serviceId() ).Times( 1 ).WillOnce( Return( 0x28 ) );
   EXPECT_CALL( genericService, hasSubFuncId() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( genericService, subFuncId() ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( genericService, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( genericService, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createGenericService( genericService );

   EXPECT_NE( nullptr, result );
}

/// Testing createGenericService with all valid conditions.
/// Verify that Generic service is created and createGenericService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createGenericService_success )
{
   ARADIAGDFlatBuffer::GenericService     genericService;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( genericService, serviceId() ).Times( 1 ).WillOnce( Return( 0x36 ) );
   EXPECT_CALL( genericService, hasSubFuncId() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( genericService, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( genericService, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createGenericService( genericService );

   EXPECT_NE( nullptr, result );
}

/// Testing createcreateRoutineControlService when routineName() returns nullptr.
/// Verify that RoutineControl service is not created and createcreateRoutineControlService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_RoutineName_Nullptr )
{
   ARADIAGDFlatBuffer::Routine                          routineControl;
   ARADIAGDFlatBuffer::RoutineSubfunction               RoutineSubfunctionObj1;
   std::vector<ARADIAGDFlatBuffer::RoutineSubfunction*> RoutineSubfunctionVec;

   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj1 );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( &RoutineSubfunctionVec ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 1 ).WillOnce( Return( nullptr ) );
   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_EQ( nullptr, result );
}

/// Testing createcreateRoutineControlService when rbdiagProcessIdentifier() returns nullptr.
/// Verify that RoutineControl service is not created and createcreateRoutineControlService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_RbdiagProcessIdentifier_Nullptr )
{
   ARADIAGDFlatBuffer::Routine                          routineControl;
   ARADIAGDFlatBuffer::flatbuffer::String               routineName( "SUPPLIER_SPECIFIC" );
   ARADIAGDFlatBuffer::RoutineSubfunction               RoutineSubfunctionObj1;
   std::vector<ARADIAGDFlatBuffer::RoutineSubfunction*> RoutineSubfunctionVec;

   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj1 );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( &RoutineSubfunctionVec ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 1 ).WillOnce( Return( &routineName ) );
   EXPECT_CALL( routineControl, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_EQ( nullptr, result );
}

/// Testing createRoutineControlService when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that RoutineControl service is not created and createRoutineControlService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_RbdiagInstanceSpecifier_Nullptr )
{
   ARADIAGDFlatBuffer::Routine                          routineControl;
   ARADIAGDFlatBuffer::flatbuffer::String               routineName( "SUPPLIER_SPECIFIC" );
   ARADIAGDFlatBuffer::flatbuffer::String               processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::RoutineSubfunction               RoutineSubfunctionObj1;
   std::vector<ARADIAGDFlatBuffer::RoutineSubfunction*> RoutineSubfunctionVec;

   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj1 );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( &RoutineSubfunctionVec ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 1 ).WillOnce( Return( &routineName ) );
   EXPECT_CALL( routineControl, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( routineControl, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_EQ( nullptr, result );
}

/// Testing createRoutineControlService when subfunction() returns nullptr.
/// Verify that RoutineControl service is not created and createRoutineControlService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_subfunction_Nullptr )
{
   ARADIAGDFlatBuffer::Routine            routineControl;
   ARADIAGDFlatBuffer::flatbuffer::String routineName( "SUPPLIER_SPECIFIC" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 1 ).WillRepeatedly( Return( &routineName ) );
   EXPECT_CALL( routineControl, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( routineControl, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_EQ( nullptr, result );
}

/// Testing createRoutineControlService with all valid conditions - for shortTermRoutine.
/// Verify that RoutineControl service is created and createRoutineControlService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_success_shortTermRoutine )
{
   ARADIAGDFlatBuffer::Routine                          routineControl;
   ARADIAGDFlatBuffer::RoutineSubfunction               RoutineSubfunctionObj1;
   std::vector<ARADIAGDFlatBuffer::RoutineSubfunction*> RoutineSubfunctionVec;
   ARADIAGDFlatBuffer::flatbuffer::String               routineName( "SUPPLIER_SPECIFIC" );
   ARADIAGDFlatBuffer::flatbuffer::String               processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String               instanceSpecifier( "INSTANCE1" );

   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj1 );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 2 ).WillRepeatedly( Return( &routineName ) );
   EXPECT_CALL( routineControl, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( routineControl, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( &RoutineSubfunctionVec ) );
   EXPECT_CALL( RoutineSubfunctionObj1, type() ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( RoutineSubfunctionObj1, minResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( RoutineSubfunctionObj1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );

   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_NE( nullptr, result );
}

/// Testing createRoutineControlService with all valid conditions.
/// Verify that RoutineControl service is created and createRoutineControlService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createRoutineControlService_success_longTermRoutine )
{
   ARADIAGDFlatBuffer::Routine                          routineControl;
   ARADIAGDFlatBuffer::RoutineSubfunction               RoutineSubfunctionObj1, RoutineSubfunctionObj2;
   std::vector<ARADIAGDFlatBuffer::RoutineSubfunction*> RoutineSubfunctionVec;
   ARADIAGDFlatBuffer::flatbuffer::String               routineName( "SUPPLIER_SPECIFIC" );
   ARADIAGDFlatBuffer::flatbuffer::String               processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String               instanceSpecifier( "INSTANCE1" );

   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj1 );
   RoutineSubfunctionVec.push_back( &RoutineSubfunctionObj2 );

   EXPECT_CALL( routineControl, rid() ).Times( 1 ).WillOnce( Return( 0xf005 ) );
   EXPECT_CALL( routineControl, routineName() ).Times( 2 ).WillRepeatedly( Return( &routineName ) );
   EXPECT_CALL( routineControl, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( routineControl, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );
   EXPECT_CALL( routineControl, subfunction() ).Times( 1 ).WillOnce( Return( &RoutineSubfunctionVec ) );
   EXPECT_CALL( RoutineSubfunctionObj1, type() ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( RoutineSubfunctionObj1, minResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( RoutineSubfunctionObj1, maxResponseLength() ).Times( 1 ).WillOnce( Return( 1 ) );
   EXPECT_CALL( RoutineSubfunctionObj2, type() ).Times( 1 ).WillOnce( Return( 0x02 ) );
   EXPECT_CALL( RoutineSubfunctionObj2, minResponseLength() ).Times( 1 ).WillOnce( Return( 2 ) );
   EXPECT_CALL( RoutineSubfunctionObj2, maxResponseLength() ).Times( 1 ).WillOnce( Return( 4 ) );

   auto result = araComUdsServiceFactoryObj.createRoutineControl( routineControl );

   EXPECT_NE( nullptr, result );
}

/// Testing createSecurityAccess when routineName() returns nullptr.
/// Verify that SecurityAccess service is not created and createSecurityAccess returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_SecLevelName_Nullptr )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillOnce( Return( nullptr ) );
   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess when rbdiagProcessIdentifier() returns nullptr.
/// Verify that SecurityAccess service is not created and createSecurityAccess returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_RbdiagProcessIdentifier_Nullptr )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillOnce( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess when rbdiagInstanceSpecifier() returns nullptr.
/// Verify that SecurityAccess service is not created and createSecurityAccess returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_RbdiagInstanceSpecifier_Nullptr )
{
   ARADIAGDFlatBuffer::SecurityLevel      securityLevel;
   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillOnce( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess with invalid SecurityDelayTime (lower than min value)
/// Verify that SecurityAccess service is not created and createSecurityAccessService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_invalidMinValueSecurityDelayTime )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillRepeatedly( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &instanceSpecifier ) );

   EXPECT_CALL( securityLevel, securityDelayTime() ).Times( 1 ).WillOnce( Return( -1.0 ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess with invalid SecurityDelayTime (higher than max value)
/// Verify that SecurityAccess service is not created and createSecurityAccessService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_invalidMaxValueSecurityDelayTime )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillRepeatedly( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &instanceSpecifier ) );

   EXPECT_CALL( securityLevel, securityDelayTime() ).Times( 2 ).WillRepeatedly( Return( 65536.0 ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess with invalid SecurityDelayTimeOnBoot (lower than min value)
/// Verify that SecurityAccess service is not created and createSecurityAccessService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_invalidMinValueSecurityDelayTimeOnBoot )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillRepeatedly( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &instanceSpecifier ) );

   EXPECT_CALL( securityLevel, securityDelayTime() ).Times( 2 ).WillRepeatedly( Return( 8.0 ) );
   EXPECT_CALL( securityLevel, securityDelayTimeOnBoot() ).Times( 1 ).WillOnce( Return( -1.0 ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess with invalid SecurityDelayTimeOnBoot (higher than max value)
/// Verify that SecurityAccess service is not created and createSecurityAccessService returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_invalidMaxValueSecurityDelayTimeOnBoot )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( securityLevel, name() ).Times( 1 ).WillRepeatedly( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 1 ).WillOnce( Return( &instanceSpecifier ) );

   EXPECT_CALL( securityLevel, securityDelayTime() ).Times( 2 ).WillRepeatedly( Return( 8.0 ) );
   EXPECT_CALL( securityLevel, securityDelayTimeOnBoot() ).Times( 2 ).WillRepeatedly( Return( 65536.0 ) );

   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_EQ( nullptr, result );
}

/// Testing createSecurityAccess with all valid conditions.
/// Verify that SecurityAccess service is created and createSecurityAccessService returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createSecurityAccessService_Success )
{
   ARADIAGDFlatBuffer::SecurityLevel securityLevel;

   dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr = std::make_shared<dia::security::SecurityLevelConfigurationMock>();
   ARADIAGDFlatBuffer::flatbuffer::String secLevelName( "SECA_LEV_1" );
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( securityLevel, name() ).Times( 2 ).WillRepeatedly( Return( &secLevelName ) );
   EXPECT_CALL( securityLevel, rbdiagProcessIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( securityLevel, rbdiagInstanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   EXPECT_CALL( securityLevel, requestSeedId() ).Times( 1 ).WillOnce( Return( 0x05 ) );
   EXPECT_CALL( securityLevel, seedSize() ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( securityLevel, compareKeyId() ).Times( 1 ).WillOnce( Return( 0x03 ) );
   EXPECT_CALL( securityLevel, keySize() ).Times( 1 ).WillOnce( Return( 0x01 ) );
   EXPECT_CALL( securityLevel, numFailedSecurityAccess() ).Times( 1 ).WillOnce( Return( 0x7 ) );
   EXPECT_CALL( securityLevel, securityDelayTime() ).Times( 3 ).WillRepeatedly( Return( 8.0 ) );
   EXPECT_CALL( securityLevel, securityDelayTimeOnBoot() ).Times( 3 ).WillRepeatedly( Return( 8.0 ) );

   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setAccessTypeSeed( 0x05 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setSeedSize( 0x01 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setAccessTypeKey( 0x03 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setKeySize( 0x01 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setMaxNumberOfLogins( 0x07 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setLoginLockTime( 0x08 ) ).Times( 1 );
   EXPECT_CALL( *dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr, setLoginLockTimeOnBoot( 0x08 ) ).Times( 1 );
   auto result = araComUdsServiceFactoryObj.createSecurityAccess( securityLevel );

   EXPECT_NE( nullptr, result );
   dia::security::SecurityLevelConfiguration::SecurityLevelConfigurationMockPtr.reset();
}

/// Testing createServiceValidation when processIdentifier() returns nullptr.
/// Verify that createServiceValidation returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createServiceValidation_processIdentifier_nullptr )
{
   ARADIAGDFlatBuffer::ServiceValidation serviceValidation;

   EXPECT_CALL( serviceValidation, processIdentifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createServiceValidation( serviceValidation );

   EXPECT_EQ( nullptr, result );
}

/// Testing createServiceValidation when instanceSpecifier() returns nullptr.
/// Verify that createServiceValidation returns null pointer.
TEST_F( AraComUdsServiceFactory_UT, createServiceValidation_instanceSpecifier_nullptr )
{
   ARADIAGDFlatBuffer::ServiceValidation  serviceValidation;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );

   EXPECT_CALL( serviceValidation, processIdentifier() ).Times( 1 ).WillOnce( Return( &processIdentifier ) );
   EXPECT_CALL( serviceValidation, instanceSpecifier() ).Times( 1 ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createServiceValidation( serviceValidation );

   EXPECT_EQ( nullptr, result );
}

/// Testing createServiceValidation for manufacture validation as validation type and with all valid conditions.
/// Verify that createServiceValidation returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createServiceValidation_ManufactureValidation_success )
{
   ARADIAGDFlatBuffer::ServiceValidation  serviceValidation;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( serviceValidation, validationType() ).Times( 1 ).WillOnce( Return( ARADIAGDFlatBuffer::ValidationType::MANUFACTURER_VALIDATION ) );
   EXPECT_CALL( serviceValidation, processIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( serviceValidation, instanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createServiceValidation( serviceValidation );

   EXPECT_NE( nullptr, result );
}

/// Testing createServiceValidation for manufacture validation as validation type and with all valid conditions.
/// Verify that createServiceValidation returns valid pointer.
TEST_F( AraComUdsServiceFactory_UT, createServiceValidation_SupplierValidation_success )
{
   ARADIAGDFlatBuffer::ServiceValidation  serviceValidation;
   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS1" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE1" );

   EXPECT_CALL( serviceValidation, validationType() ).Times( 1 ).WillOnce( Return( ARADIAGDFlatBuffer::ValidationType::SUPPLIER_VALIDATION ) );
   EXPECT_CALL( serviceValidation, processIdentifier() ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( serviceValidation, instanceSpecifier() ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );

   auto result = araComUdsServiceFactoryObj.createServiceValidation( serviceValidation );

   EXPECT_NE( nullptr, result );
}

/// Verify that createAuthenticationService creates authentication service handler instance successfully
TEST_F( AraComUdsServiceFactory_UT, createAuthenticationService_successful )
{
   ARADIAGDFlatBuffer::Authentication authentication;

   ARADIAGDFlatBuffer::flatbuffer::String processIdentifier( "PROCESS" );
   ARADIAGDFlatBuffer::flatbuffer::String instanceSpecifier( "INSTANCE" );


   EXPECT_CALL( authentication, subFunction ).WillOnce( Return( 0x01 ) );

   EXPECT_CALL( authentication, rbdiagProcessIdentifier ).Times( 2 ).WillRepeatedly( Return( &processIdentifier ) );
   EXPECT_CALL( authentication, rbdiagInstanceSpecifier ).Times( 2 ).WillRepeatedly( Return( &instanceSpecifier ) );
   EXPECT_CALL( authentication, certificateEvaluationId ).WillOnce( Return( 0x1134 ) );

   auto result = araComUdsServiceFactoryObj.createAuthenticationService( authentication );

   EXPECT_NE( nullptr, result );
}

/// Verify that createAuthenticationService does not create authentication service handler when process identifier is empty
TEST_F( AraComUdsServiceFactory_UT, createAuthenticationService_failed )
{
   ARADIAGDFlatBuffer::Authentication authentication;

   EXPECT_CALL( authentication, rbdiagProcessIdentifier ).WillOnce( Return( nullptr ) );

   auto result = araComUdsServiceFactoryObj.createAuthenticationService( authentication );

   EXPECT_EQ( nullptr, result );
}
