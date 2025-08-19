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

#include <dia_DemOperationCycleManager.h>
#include "aradiagd_flatcfg_generated.h"
#define private   public
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagOperationCycleManager.h>
#undef private
#include <dia_ConfigurationItem.h>
#include <dia_ConfigurationManagerMock.cpp>


bool glb_returnInstanceOfOpCycMngr = false;
dia::dem::DemOperationCycleManager* dia::dem::DemOperationCycleManager::mpInstance = nullptr;
dia::dem::DemOperationCycleManager* dia::dem::getInstanceOfDemOperationCycleManager()
{
   if( glb_returnInstanceOfOpCycMngr )
   {
      return dia::dem::DemOperationCycleManager::getInstance();
   }
   else
   {
      return nullptr;
   }
}

void dia::dem::releaseInstanceOfDemOperationCycleManager()
{
   return dia::dem::DemOperationCycleManager::deleteInstance();
}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

class CRbDiagOperationCycleManager_UT
   : public Test
{
public:
   virtual ~CRbDiagOperationCycleManager_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
      configuration_manager                                             = ukernel::getInstanceOfConfigurationManager();

      glb_returnInstanceOfOpCycMngr = true;
      demOpCycMgr                   = dia::dem::getInstanceOfDemOperationCycleManager();
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::deleteInstance();

      dia::dem::releaseInstanceOfDemOperationCycleManager();
   }

   dia::ukernel::ConfigurationManager* configuration_manager;
   dia::dem::DemOperationCycleManager* demOpCycMgr;
};

/// Description:
///    Call constructor on this Plugin when DemOperationCycleManager is not available.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is not called.
///    queryConfigurationItem() is not called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_DemOperationCycleManagerIsNotAvailable )
{
   // set dem::getInstanceOfDemOperationCycleManager() return nullptr
   glb_returnInstanceOfOpCycMngr = false;

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 0 );
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 0 );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );
}

/// Description:
///    Call constructor on this Plugin when ConfigurationManager::queryConfigurationItem() returns nullptr.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_queryConfigurationItem_return_nullptr )
{
   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin when flatBufferPtr is nullptr
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is not called.
///    operationCycles() is not called.
///    operationCycleName() is not called.
///    m_pDemOpCycMgr->addOperationCycle() is not called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_flatBufferPtr_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = nullptr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 0 );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 0 );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 0 );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 0 );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin when dia_vrteplugin_rbdiag_eventmanagement() returns nullptr.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    operationCycles() is not called.
///    operationCycleName() is not called.
///    m_pDemOpCycMgr->addOperationCycle() is not called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_eventmanagement_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 0 );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 0 );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 0 );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin when operationCycles() returns nullptr.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    operationCycles() is called.
///    operationCycleName() is not called.
///    m_pDemOpCycMgr->addOperationCycle() is not called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_operationCycles_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 0 );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 0 );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin when operationCycleName() returns nullptr.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    operationCycles() is called.
///    operationCycleName() is called.
///    m_pDemOpCycMgr->addOperationCycle() is not called.
///    m_operationCycles is not set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_operationCycleName_is_nullptr )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( nullptr ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 0 );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 0, manager.m_operationCycles.size() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin. (successful route)
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    operationCycles() is called.
///    operationCycleName() is called.
///    m_pDemOpCycMgr->addOperationCycle() is called.
///    m_operationCycles is set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   ASSERT_NE( manager.m_operationCycles.find( 999 ), manager.m_operationCycles.end() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call constructor on this Plugin.
///
/// Expected result:
///    m_pDemOpCycMgr->addListener() is called.
///    queryConfigurationItem() is called.
///    getAttributeByIDDiaDaemonPointer() is called.
///    dia_vrteplugin_rbdiag_eventmanagement() is called.
///    operationCycles() is called.
///    operationCycleName() is called.
///    m_pDemOpCycMgr->addOperationCycle() is called and returns DIA_FAILED.
///    m_operationCycles is set.
TEST_F( CRbDiagOperationCycleManager_UT, constructor_AddOperationCycle_Failed )
{
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   // call constructor
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   ASSERT_NE( manager.m_operationCycles.find( 999 ), manager.m_operationCycles.end() );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call destructor on this Plugin when DemOperationCycleManager is not available.
///
/// Expected result:
///    m_pDemOpCycMgr->removeListener() is not called.
///    m_operationCycles is not clear.
TEST_F( CRbDiagOperationCycleManager_UT, destructor_DemOperationCycleManagerIsNotAvailable )
{
   // set dem::getInstanceOfDemOperationCycleManager() return nullptr
   glb_returnInstanceOfOpCycMngr = false;

   // call constructor for destructor
   CRbDiagOperationCycleManager* manager = new CRbDiagOperationCycleManager( *configuration_manager );

   ASSERT_NE( nullptr, manager );

   UID                                            uid { 999 };
   std::string                                    opCycName { "OpCycA" };
   std::unique_ptr<CRbDiagOperationCycleSkeleton> pOpCycSkeleton = std::make_unique<CRbDiagOperationCycleSkeleton>( uid, opCycName );

   ASSERT_NE( nullptr, pOpCycSkeleton );

   manager->m_operationCycles.insert( std::pair<UID, std::unique_ptr<CRbDiagOperationCycleSkeleton>>( uid, std::move( pOpCycSkeleton ) ) );
   ASSERT_NE( 0, manager->m_operationCycles.size() );

   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 0 );

   // call destructor
   delete manager;

   ASSERT_NE( 0, manager->m_operationCycles.size() );
}

/// Description:
///    Call destructor on this Plugin (successful route)
///
/// Expected result:
///    m_pDemOpCycMgr->removeListener() is called.
///    m_pDemOpCycMgr->removeOperationCycle() is called.
///    m_operationCycles is clear.
TEST_F( CRbDiagOperationCycleManager_UT, destructor )
{
   // for constructor
   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor for destructor
   CRbDiagOperationCycleManager* manager = new CRbDiagOperationCycleManager( *configuration_manager );

   ASSERT_NE( nullptr, manager );

   UID                                            uid { 999 };
   std::string                                    opCycName { "OpCycA" };
   std::unique_ptr<CRbDiagOperationCycleSkeleton> pOpCycSkeleton = std::make_unique<CRbDiagOperationCycleSkeleton>( uid, opCycName );

   ASSERT_NE( nullptr, pOpCycSkeleton );

   manager->m_operationCycles.insert( std::pair<UID, std::unique_ptr<CRbDiagOperationCycleSkeleton>>( uid, std::move( pOpCycSkeleton ) ) );
   ASSERT_NE( 0, manager->m_operationCycles.size() );

   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call destructor
   delete manager;

   ASSERT_EQ( 0, manager->m_operationCycles.size() );
}

/// Description:
///    Call activate on this Plugin
///
/// Expected result:
///    OfferService of CRbDiagOperationCycleSkeleton is called.
///    etOperationCycleName of CRbDiagOperationCycleSkeleton is called.
TEST_F( CRbDiagOperationCycleManager_UT, activate )
{
   // for constructor
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call constructor for activate
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   auto itr = manager.m_operationCycles.find( 999 );

   ASSERT_NE( itr, manager.m_operationCycles.end() );

   EXPECT_CALL( *itr->second, OfferService() ).Times( 1 );
   EXPECT_CALL( *itr->second, getOperationCycleName() ).Times( 1 ).WillOnce( Return( std::string( "999" ) ) );

   // call activate
   manager.activate();

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call deactivate on this Plugin
///
/// Expected result:
///    StopOfferService of CRbDiagOperationCycleSkeleton is called.
TEST_F( CRbDiagOperationCycleManager_UT, deactivate )
{
   // for constructor
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call constructor for deactivate
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   auto itr = manager.m_operationCycles.find( 999 );

   ASSERT_NE( itr, manager.m_operationCycles.end() );

   EXPECT_CALL( *itr->second, StopOfferService() ).Times( 1 );

   // call deactivate
   manager.deactivate();

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call onOperationStateChange on this Plugin
///
/// Expected result:
///    There is no expected result for onOperationStateChange  method because there is no processing.
///    (Should increase code coverage.)
TEST_F( CRbDiagOperationCycleManager_UT, onOperationStateChange )
{
   // for constructor
   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor for onOperationStateChange
   CRbDiagOperationCycleManager manager( *configuration_manager );

   // call onOperationStateChange
   manager.onOperationStateChange( 0, 0 );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call onOperationCycleStart on this Plugin with available UID
///
/// Expected result:
///    onOperationStateChange() of CRbDiagOperationCycleSkeleton is called.
TEST_F( CRbDiagOperationCycleManager_UT, onOperationCycleStart_AvailableUID )
{
   // for constructor
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call constructor for onOperationCycleStart
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   auto itr = manager.m_operationCycles.find( 999 );

   ASSERT_NE( itr, manager.m_operationCycles.end() );

   EXPECT_CALL( *itr->second, onOperationStateChange( OperationCycleStateKeyType::kStart ) ).Times( 1 );

   // call onOperationCycleStart
   manager.onOperationCycleStart( 999 );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call onOperationCycleStart on this Plugin with not available UID
///
/// Expected result:
///    onOperationStateChange() of CRbDiagOperationCycleSkeleton is not called.
TEST_F( CRbDiagOperationCycleManager_UT, onOperationCycleStart_NotAvailableUID )
{
   // for constructor
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr   = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   auto                                                      configItemsMock = std::make_shared<dia::ukernel::ConfigurationItem>();

   ASSERT_NE( nullptr, flatBufferPtr );
   ASSERT_NE( nullptr, configItemsMock );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement                                          evtmngmntObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagEventmanagement*> evtmngmntVec;

   evtmngmntVec.push_back( &evtmngmntObj );

   ARADIAGDFlatBuffer::OperationCycle                                          opCycObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::OperationCycle*> opCycVec;

   opCycVec.push_back( &opCycObj );

   ARADIAGDFlatBuffer::flatbuffer::String opCycName( "999" );

   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( configItemsMock ) );
   EXPECT_CALL( *configItemsMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr](auto arg0, auto& arg1)->tDiaResult
               {
                  EXPECT_EQ( arg0, "FlatBufferPointer" );
                  arg1 = flatBufferPtr;

                  return DIA_SUCCESS;
               } );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_eventmanagement() ).Times( 1 ).WillOnce( Return( &evtmngmntVec ) );
   EXPECT_CALL( evtmngmntObj, operationCycles() ).Times( 2 ).WillRepeatedly( Return( &opCycVec ) );
   EXPECT_CALL( opCycObj, operationCycleName() ).Times( 1 ).WillOnce( Return( &opCycName ) );

   EXPECT_CALL( *demOpCycMgr, addOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   // call constructor for onOperationCycleStart
   CRbDiagOperationCycleManager manager( *configuration_manager );

   ASSERT_EQ( 1, manager.m_operationCycles.size() );
   auto itr = manager.m_operationCycles.find( 999 );

   ASSERT_NE( itr, manager.m_operationCycles.end() );

   EXPECT_CALL( *itr->second, onOperationStateChange( OperationCycleStateKeyType::kStart ) ).Times( 0 );

   // call onOperationCycleStart
   manager.onOperationCycleStart( 0 );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *demOpCycMgr, removeOperationCycle( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

/// Description:
///    Call onOperationCycleEnd on this Plugin
///
/// Expected result:
///    There is no expected result for onOperationCycleEnd  method because there is no processing.
///    (Should increase code coverage.)
TEST_F( CRbDiagOperationCycleManager_UT, onOperationCycleEnd )
{
   // for constructor
   EXPECT_CALL( *demOpCycMgr, addListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( *configuration_manager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   // call constructor for onOperationCycleEnd
   CRbDiagOperationCycleManager manager( *configuration_manager );

   // call onOperationCycleEnd
   manager.onOperationCycleEnd( 0 );

   // for destructor
   EXPECT_CALL( *demOpCycMgr, removeListener( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
