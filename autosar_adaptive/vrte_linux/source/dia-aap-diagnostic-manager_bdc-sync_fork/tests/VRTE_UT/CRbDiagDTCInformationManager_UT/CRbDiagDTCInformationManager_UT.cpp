//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;
using ::testing::Test;

#include <dia_InterfaceManager.h>
#include "aradiagd_flatcfg_generated.h"
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationManager.h>
#undef private
#include <dia_ConfigurationItem.h>
#include <dia_ConfigurationManagerMock.cpp>

bool glb_SetInterfaceResultFail { false };

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

class CRbDiagDTCInformationManager_UT
   : public Test
{
public:
   virtual ~CRbDiagDTCInformationManager_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
      configuration_manager                                             = ukernel::getInstanceOfConfigurationManager();
      glb_SetInterfaceResultFail                                        = false;
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::deleteInstance();
   }

   dia::ukernel::ConfigurationManager* configuration_manager;
};

/// Description:
///    Call constructor on this Plugin. (successful route)
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() of is called.
///    memoryKind() is called.
///    udsMemoryId() is called.
///    dtcCodes() is called.
///    dtc() is called.
///    m_dtcInformations is set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "1" );
   ARADIAGDFlatBuffer::flatbuffer::String memKind( "DiagnosticMemoryDestinationPrimary" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   ARADIAGDFlatBuffer::DtcCode                                          dtcCodeObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcCode*> dtcCodeVec;

   dtcCodeVec.push_back( &dtcCodeObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( &memId ) );

   EXPECT_CALL( dtcInfoObj, memoryKind() ).Times( 1 ).WillOnce( Return( &memKind ) );
   EXPECT_CALL( dtcInfoObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( dtcInfoObj, dtcCodes() ).Times( 2 ).WillRepeatedly( Return( &dtcCodeVec ) );
   EXPECT_CALL( dtcCodeObj, dtc() ).Times( 1 ).WillOnce( Return( 100U ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_dtcInformations.size() );
   ASSERT_NE( manager.m_dtcInformations.find( 1U ), manager.m_dtcInformations.end() );
}

/// Description:
///    Call constructor on this Plugin when setInterfaceListener() failed.
///
/// Expected result:
///    queryConfigurationItem() is not called.
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_setInterfaceListener_failed )
{
   glb_SetInterfaceResultFail = true;

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 0 );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when queryConfigurationItem() returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_queryConfigurationItem_return_nullptr )
{
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when flatBufferPtr is nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called. (set nullptr to output argument)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_flatBufferPtr_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = nullptr;

                  return DIA_SUCCESS;
               } );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when dia_vrteplugin_rbdiag_eventmanagement() returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_eventmanagement_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when dtcInformations() returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_dtcInformations_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when memoryId() of DTCInformation returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_memoryId_of_DTCInformation_return_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "1" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when memoryKind() returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() is called.
///    memoryKind() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_memoryKind_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "1" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( &memId ) );
   EXPECT_CALL( dtcInfoObj, memoryKind() ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when memoryKind() returns user defined. (successful route)
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() is called.
///    memoryKind() is called. (return user defined)
///    udsMemoryId() is called.
///    dtcCodes() is called.
///    dtc() is called.
///    m_dtcInformations is set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_memoryKind_is_user_defined )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "2" );
   ARADIAGDFlatBuffer::flatbuffer::String memKind( "DiagnosticMemoryDestinationUserDefined" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   ARADIAGDFlatBuffer::DtcCode                                          dtcCodeObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcCode*> dtcCodeVec;

   dtcCodeVec.push_back( &dtcCodeObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( &memId ) );
   EXPECT_CALL( dtcInfoObj, memoryKind() ).Times( 1 ).WillOnce( Return( &memKind ) );
   EXPECT_CALL( dtcInfoObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 2U ) );
   EXPECT_CALL( dtcInfoObj, dtcCodes() ).Times( 2 ).WillRepeatedly( Return( &dtcCodeVec ) );
   EXPECT_CALL( dtcCodeObj, dtc() ).Times( 1 ).WillOnce( Return( 200U ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_dtcInformations.size() );
   ASSERT_NE( manager.m_dtcInformations.find( 0x100U + 2U ), manager.m_dtcInformations.end() );
}

/// Description:
///    Call constructor on this Plugin when udsMemoryId() returns invalid value. (over 256)
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() is called.
///    memoryKind() is called.
///    udsMemoryId() is called. (return over 256)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_udsMemoryId_is_invalid )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "2" );
   ARADIAGDFlatBuffer::flatbuffer::String memKind( "DiagnosticMemoryDestinationUserDefined" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( &memId ) );
   EXPECT_CALL( dtcInfoObj, memoryKind() ).Times( 1 ).WillOnce( Return( &memKind ) );
   EXPECT_CALL( dtcInfoObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 256U ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call constructor on this Plugin when eventRecords() returns nullptr.
///
/// Expected result:
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    dtcInformations() is called.
///    memoryId() is called.
///    memoryKind() is called.
///    udsMemoryId() is called.
///    dtcCodes() is called. (return nullptr)
///    m_dtcInformations is not set.
TEST_F( CRbDiagDTCInformationManager_UT, constructor_dtcCodes_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::flatbuffer::String memId( "1" );
   ARADIAGDFlatBuffer::flatbuffer::String memKind( "DiagnosticMemoryDestinationPrimary" );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::DtcInformation                                          dtcInfoObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DtcInformation*> dtcInfoVec;

   dtcInfoVec.push_back( &dtcInfoObj );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillRepeatedly( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).Times( 1 ).WillRepeatedly( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );

   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, dtcInformations() ).Times( 2 ).WillRepeatedly( Return( &dtcInfoVec ) );
   EXPECT_CALL( dtcInfoObj, memoryId() ).Times( 1 ).WillOnce( Return( &memId ) );
   EXPECT_CALL( dtcInfoObj, memoryKind() ).Times( 1 ).WillOnce( Return( &memKind ) );
   EXPECT_CALL( dtcInfoObj, udsMemoryId() ).Times( 1 ).WillOnce( Return( 1U ) );
   EXPECT_CALL( dtcInfoObj, dtcCodes() ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor
   CRbDiagDTCInformationManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_dtcInformations.size() );
}

/// Description:
///    Call destructor on this Plugin (successful route)
///
/// Expected result:
///    m_dtcInformations is clear.
TEST_F( CRbDiagDTCInformationManager_UT, destructor )
{
   glb_SetInterfaceResultFail = true;

   // call constructor for destructor
   CRbDiagDTCInformationManager* manager = new CRbDiagDTCInformationManager( *configuration_manager );

   ASSERT_NE( nullptr, manager );

   std::string                                    memName { "memory" };
   uint16_t                                       memID { 1U };
   std::vector<uint32_t>                          DTCs { 100U };
   std::unique_ptr<CRbDiagDTCInformationSkeleton> dtcInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memName, memID, DTCs ) };

   ASSERT_NE( nullptr, dtcInfoSkeleton );

   manager->m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( dtcInfoSkeleton ) ) );
   ASSERT_NE( 0, manager->m_dtcInformations.size() );

   // call destructor
   delete manager;

   EXPECT_EQ( 0, manager->m_dtcInformations.size() );
}

/// Description:
///    Call activate on this Plugin
///
/// Expected result:
///    updateDTCStatus of CRbDiagDTCInformationSkeleton is called.
///    OfferService of CRbDiagDTCInformationSkeleton is called.
TEST_F( CRbDiagDTCInformationManager_UT, activate )
{
   glb_SetInterfaceResultFail = true;

   std::string                                    memName { "memory" };
   uint16_t                                       memID { 1U };
   std::vector<uint32_t>                          DTCs { 100U };
   std::unique_ptr<CRbDiagDTCInformationSkeleton> dtcInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memName, memID, DTCs ) };

   ASSERT_NE( nullptr, dtcInfoSkeleton );

   // call constructor for activate
   CRbDiagDTCInformationManager manager( *configuration_manager );

   manager.m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( dtcInfoSkeleton ) ) );
   auto itr { manager.m_dtcInformations.find( memID ) };

   ASSERT_NE( itr, manager.m_dtcInformations.end() );

   EXPECT_CALL( *itr->second, updateDTCStatus() ).Times( 1 );
   EXPECT_CALL( *itr->second, OfferService() ).Times( 1 );
   EXPECT_CALL( *itr->second, getInstanceId() ).Times( 1 ).WillOnce( Return( std::string( "memory" ) ) );

   // call activate
   manager.activate();
}

/// Description:
///    Call deactivate on this Plugin
///
/// Expected result:
///    StopOfferService of CRbDiagDTCInformationSkeleton is called.
TEST_F( CRbDiagDTCInformationManager_UT, deactivate )
{
   glb_SetInterfaceResultFail = true;

   std::string                                    memName { "memory" };
   uint16_t                                       memID { 1U };
   std::vector<uint32_t>                          DTCs { 100U };
   std::unique_ptr<CRbDiagDTCInformationSkeleton> dtcInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memName, memID, DTCs ) };

   ASSERT_NE( nullptr, dtcInfoSkeleton );

   // call constructor for deactivate
   CRbDiagDTCInformationManager manager( *configuration_manager );

   manager.m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( dtcInfoSkeleton ) ) );
   auto itr { manager.m_dtcInformations.find( memID ) };

   ASSERT_NE( itr, manager.m_dtcInformations.end() );

   EXPECT_CALL( *itr->second, StopOfferService() ).Times( 1 );

   // call deactivate
   manager.deactivate();
}

/// Description:
///    Call onSendChangedEventRecords on this Plugin with not available Memory ID
///
/// Expected result:
///    onDTCStatusChanged of CRbDiagDTCInformationSkeleton is not called.
TEST_F( CRbDiagDTCInformationManager_UT, onSendChangedEventRecords_NotAvailableMemID )
{
   glb_SetInterfaceResultFail = true;

   std::string                                    memName { "memory" };
   uint16_t                                       memID { 1U };
   std::vector<uint32_t>                          DTCs { 100U };
   std::unique_ptr<CRbDiagDTCInformationSkeleton> dtcInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memName, memID, DTCs ) };

   ASSERT_NE( nullptr, dtcInfoSkeleton );

   std::shared_ptr<dem::EventRecord>              evtRcd { std::make_shared<dem::EventRecord>() };
   std::vector<std::shared_ptr<dem::EventRecord>> changedRecords;

   ASSERT_NE( nullptr, evtRcd );

   changedRecords.push_back( evtRcd );

   // call constructor for onSendChangedEventRecords
   CRbDiagDTCInformationManager manager( *configuration_manager );

   manager.m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( dtcInfoSkeleton ) ) );
   auto itr { manager.m_dtcInformations.find( memID ) };

   ASSERT_NE( itr, manager.m_dtcInformations.end() );

   EXPECT_CALL( *itr->second, onDTCStatusChanged( _ ) ).Times( 0 );

   // call onSendChangedEventRecords
   manager.onSendChangedEventRecords( 0U, changedRecords );
}

/// Description:
///    Call onSendChangedEventRecords on this Plugin with available Memory ID
///
/// Expected result:
///    onDTCStatusChanged of CRbDiagDTCInformationSkeleton is called.
TEST_F( CRbDiagDTCInformationManager_UT, onSendChangedEventRecords_AvailableMemID )
{
   glb_SetInterfaceResultFail = true;

   std::string                                    memName { "memory" };
   uint16_t                                       memID { 1U };
   std::vector<uint32_t>                          DTCs { 100U };
   std::unique_ptr<CRbDiagDTCInformationSkeleton> dtcInfoSkeleton { std::make_unique<CRbDiagDTCInformationSkeleton>( memName, memID, DTCs ) };

   ASSERT_NE( nullptr, dtcInfoSkeleton );

   std::shared_ptr<dem::EventRecord>              evtRcd { std::make_shared<dem::EventRecord>() };
   std::vector<std::shared_ptr<dem::EventRecord>> changedRecords;

   ASSERT_NE( nullptr, evtRcd );

   changedRecords.push_back( evtRcd );

   // call constructor for onSendChangedEventRecords
   CRbDiagDTCInformationManager manager( *configuration_manager );

   manager.m_dtcInformations.insert( std::pair<uint16_t, std::unique_ptr<CRbDiagDTCInformationSkeleton>>( memID, std::move( dtcInfoSkeleton ) ) );
   auto itr { manager.m_dtcInformations.find( memID ) };

   ASSERT_NE( itr, manager.m_dtcInformations.end() );

   EXPECT_CALL( *itr->second, onDTCStatusChanged( _ ) ).Times( 1 );

   // call onSendChangedEventRecords
   manager.onSendChangedEventRecords( 1U, changedRecords );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
