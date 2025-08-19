//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>

#include <dia_EngineConfig.h>
#include "dia_PropertyManager.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_ConfigurationManager.h"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

constexpr uint32_t DIA_UID_SECURITY_LEVEL_NOT_ACTIVE = 0x7A210DACU;
constexpr uint8_t DIA_C_U8_RUNLEVEL_1 = 0x01U;


///<dt>Description</dt><dd>Test dia_EngineConfig LifeCycle with valid configuration data.</dd>
///<dt>Expected result</dt><dd>Data are correctly configured.</dd>
TEST(dia_EngineConfig_UT, LifeCycleWithValidConfiguration)
{
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pServicetableCfgItemMock      = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pServiceInfoCfgMock           = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pServiceDataCfgMock           = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pRoutineConfigItemMock        = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pDataIdentifierConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pDiagCommonPropItemsMock      = std::make_shared<dia::ukernel::ConfigurationItem>( );
   std::shared_ptr<dia::ukernel::ConfigurationItem>    pCoreEngineCfgItemsMock       = std::make_shared<dia::ukernel::ConfigurationItem>( );
   uint8_t                                             sid                          = 0x22U;
   uint16_t                                            subFuncId                    = 0xF109;
   uint8_t                                             runLevel                     = DIA_C_U8_RUNLEVEL_1;
   uint16_t                                            didLen                       = 0x01;
   std::vector<uint8_t>                                allowedSessions{ 0x01 };
   std::vector<uint32_t>                               reqSecaLvls{ DIA_UID_SECURITY_LEVEL_NOT_ACTIVE };
   std::unique_ptr<dia::ukernel::ConfigurationManager> pConfigurationManager{ dia::ukernel::getInstanceOfConfigurationManager( ) };

   EXPECT_CALL( *pConfigurationManager, queryConfigurationItem( _ ) )
      .Times( 3 )
      .WillOnce( Return( pServicetableCfgItemMock ) )
      .WillOnce( Return( pDiagCommonPropItemsMock ) )
      .WillOnce( Return( pCoreEngineCfgItemsMock ) );
   EXPECT_CALL( *pServicetableCfgItemMock, getNumberOfChildren( ) ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *pServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( pServiceInfoCfgMock ) );
   EXPECT_CALL( *pServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
      .Times( 1 )
      .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pServiceInfoCfgMock, getNumberOfChildren( ) ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *pServiceInfoCfgMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( pServiceDataCfgMock ) );
   EXPECT_CALL( *pServiceDataCfgMock, getAttributeByIDint16( _, _ ) )
      .Times( 2 )
      .WillOnce( DoAll( SetArgReferee<1>( subFuncId ), Return( dia::DIA_SUCCESS ) ) )
      .WillOnce( DoAll( SetArgReferee<1>( didLen ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pServiceDataCfgMock, getAttributeByIDint8( _, _ ) )
      .Times( 1 )
      .WillOnce( DoAll( SetArgReferee<1>( runLevel ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pServiceDataCfgMock, getAttributeByIDvectorint8( _, _ ) )
      .Times( 1 )
      .WillOnce( DoAll( SetArgReferee<1>( allowedSessions ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pServiceDataCfgMock, getAttributeByIDvectorint32( _, _ ) )
      .Times( 1 )
      .WillOnce( DoAll( SetArgReferee<1>( reqSecaLvls ), Return( dia::DIA_SUCCESS ) ) );

   uint16_t p2CounterMax{ 50U };
   EXPECT_CALL( *pDiagCommonPropItemsMock, getAttributeByIDint16( _, _ ) )
      .Times( 1 )
      .WillOnce( DoAll( SetArgReferee<1>( p2CounterMax ), Return( dia::DIA_SUCCESS ) ) );
   std::unique_ptr<dia::props::PropertyManager> pPropertyManager{ dia::props::getInstanceOfPropertyManager( ) };
   EXPECT_CALL( *pPropertyManager, setProperty( _, Matcher<uint16_t>( _ ) ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   bool permissionCheckManufacturerValue{ false };
   bool permissionCheckSupplierValue{ false };
   EXPECT_CALL( *pCoreEngineCfgItemsMock, getAttributeByIDbool( _, _ ) )
      .Times( 2 )
      .WillOnce( DoAll( SetArgReferee<1>( permissionCheckManufacturerValue ), Return( dia::DIA_SUCCESS ) ) )
      .WillOnce( DoAll( SetArgReferee<1>( permissionCheckSupplierValue ), Return( dia::DIA_SUCCESS ) ) );

   dia_EngineConfig engineConfig;

   ASSERT_EQ( sid, engineConfig.mSrvInfoRep[ 0 ].mSID );
   ASSERT_EQ( didLen, engineConfig.mSrvInfoRep[ 0 ].mDIDLen );
   ASSERT_EQ( reqSecaLvls[ 0 ], engineConfig.mSrvInfoRep[ 0 ].mSupportedSecurityLevels[ 0 ] );
   ASSERT_EQ( subFuncId, engineConfig.mSrvDataRep[ 0 ].mDID );
}

///<dt>Description</dt><dd>Test dia_EngineConfig LifeCycle with nullptr Of ConfigurationManager.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST(dia_EngineConfig_UT, LifeCycleWithNullptrOfConfigurationManager)
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;
   dia_EngineConfig engineConfig;
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
}
