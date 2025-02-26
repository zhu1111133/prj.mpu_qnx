/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
 */

#if 0

#include <climits>
#include "gtest/gtest.h"

#include "dia_osal_mock.h"
#include "common/framework/application/dia_common.h"
#include "common/framework/sysadapters/dia_SystemAdapterFacade.h"
#include "common/framework/security/dia_security.h"
#include "common/framework/security/dia_SecurityLevelBosch.cpp"

#include "dia_MockConfigManager.h"
#include "dia_MockSecurityManager.h"
//#include "interfaces/dia_IMockAuthorizationLevel.h"
//#include "interfaces/dia_IMockAuthorizationLevelListener.h"
#include "common/framework/application/dia_Factory.h" //factory/dia_factoryMethods.h"

using namespace ::testing;

//
//static const uint8_t dataMainboardSerialNumber[7] = {
//      0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36
//};

//-----------------------------------------------------------------------------

class dia_TestSecurityLevelBosch
   : public dia_SecurityLevelBosch
{
public:
   //! class constructor
   dia_TestSecurityLevelBosch( dia_SecurityLevelConfiguration& config )
      : dia_SecurityLevelBosch( config )
   {
   }

   virtual ~dia_TestSecurityLevelBosch()
   {
   }

//   //! load the lock status of the security level
//   virtual void loadLockStatus ( void ) { dia_SecurityLevelALD::loadLockStatus(); }
//   virtual tDiaResult saveLockStatus ( UID uid ) const { return dia_SecurityLevelALD::saveLockStatus(uid); }
//
//   virtual tDiaResult getInitializationVector ( std::vector<uint8_t>& initVector ) { return dia_SecurityLevelALD::getInitializationVector(initVector); }
//
//   void mock_setActiveSecurityLevel ( uint16_t level ) { mActiveLevel = level; }
   const char* mock_getStateName( void )
   {
      return ( mpFSM ) ? mpFSM->getStateName() : "";
   }

   virtual void printStateName( void )
   {
      if( mpFSM )
      {
         DIA_TR_INF( "STATENAME: %s (%p)", mpFSM->getStateName(), mpFSM );
      }
      else
      {
         DIA_TR_INF( "STATENAME: <NULL>" );
      }
   }
};

//-----------------------------------------------------------------------------

class dia_UTSecurityLevelBosch
   : public ::testing::Test
{
public:
//   tDiaResult fakeGetMainboardSerialNumber ( uint32_t propID, std::vector<uint8_t>& dataVec )
//   {
//      dataVec.insert(dataVec.end(), &dataMainboardSerialNumber[0], &dataMainboardSerialNumber[sizeof(dataMainboardSerialNumber)/sizeof(uint8_t)]);
//      return DIA_SUCCESS;
//   }
//
//   tDiaResult fakeReadFeatureALDCMDiagnosisEnabled ( uint32_t /*propID*/, bool& value )
//   {
//      value = mIsFeatureALDCMDiagnosisEnabled;
//      return DIA_SUCCESS;
//   }

   tDiaResult fakePropertyReadInterfaceLock( uint32_t /*propID*/, uint8_t& propValue )
   {
      propValue = mInterfaceLock;

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   dia_MockConfigManager*          mpConfigManager;
   dia_MockSecurityManager*        mpSecurityManager;
   dia_SecurityLevelConfiguration* mTestObjConfig;
   dia_TestSecurityLevelBosch*     mTestObj;
//   bool mIsFeatureALDCMDiagnosisEnabled;
   uint8_t mInterfaceLock;
};

//-----------------------------------------------------------------------------

void dia_UTSecurityLevelBosch::SetUp( void )
{
   dia_MockSecurityManager::useMockSingleton = true;

//   mIsFeatureALDCMDiagnosisEnabled = false;
   mInterfaceLock = 0;

   mpConfigManager   = (dia_MockConfigManager*) getInstanceOfConfigManager();
   mpSecurityManager = (dia_MockSecurityManager*) getInstanceOfSecurityManager();

   // explicitly release the SystemAdapterFacade so that all static lookup tables are cleared
   releaseInstanceOfSystemAdapterFacade();

   mTestObjConfig = DIA_NEW dia_SecurityLevelConfiguration;
   mTestObjConfig->setAccessTypeSeed( 0x61 );
   mTestObjConfig->setAccessTypeKey( 0x62 );
   mTestObjConfig->setSecurityLevelBitmask( DIA_U32_BITMASK_SECURITY_LEVEL_MAUSKEY );
   mTestObjConfig->setSecurityLevelBitmaskSCC( 0x01 );

   mTestObj = OSAL_NEW dia_TestSecurityLevelBosch( *mTestObjConfig );
}

//-----------------------------------------------------------------------------

void dia_UTSecurityLevelBosch::TearDown( void )
{
   DIA_DELETE mTestObj;
   DIA_DELETE mTestObjConfig;

   releaseInstanceOfSecurityManager();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityLevelBosch, initialStateDisabled )
{
//	std::string expectedStateNameAfter  = "SecurityAccessDisabled";
//
   EXPECT_FALSE( mTestObj->isActive() );

   EXPECT_CALL( *mpConfigManager, getProperty( DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, An<uint8_t&>() ) ).WillOnce( Invoke( this, &dia_UTSecurityLevelBosch::fakePropertyReadInterfaceLock ) );
   EXPECT_CALL( *mpSecurityManager, onSecurityLevelUpdate( An<dia_SecurityLevel&>() ) ).Times( 1 );

   mTestObj->initialize();

   EXPECT_TRUE( mTestObj->isActive() );
   EXPECT_EQ( std::string( "SecurityAccessDisabled" ), mTestObj->mock_getStateName() );
}

////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, getInitializationVector_NOK)
//{
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_FAILED));
//
//   std::vector<uint8_t> initVector;
//
//   // push some arbitrary data to the vector that need to be cleared
//   initVector.push_back(0x01);
//   initVector.push_back(0x02);
//   initVector.push_back(0x03);
//   initVector.push_back(0x04);
//   initVector.push_back(0x05);
//
//   EXPECT_EQ(DIA_FAILED, mTestObj->getInitializationVector(initVector));
//   EXPECT_EQ(0,initVector.size());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, loadLockStatus_UnableToReadProperties)
//{
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillOnce(Return(DIA_FAILED));
//
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   mTestObj->loadLockStatus();
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, loadLockStatus_UseCase_01_CMDiagnosis_Feature_Disabled)
//{
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   mTestObj->mock_setActiveSecurityLevel(50);
//   mTestObj->loadLockStatus();
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, loadLockStatus_UseCase_02_CMDiagnosis_Feature_Disabled_ALD_NotConnected)
//{
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   mTestObj->loadLockStatus();
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
////TEST_F(dia_UTSecurityLevelALD, loadLockStatus_UseCase_03_CMDiagnosis_Feature_Enabled)
////{
////   mIsFeatureALDCMDiagnosisEnabled  = true;
////
////   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
////
////   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
////   mTestObj->mock_setActiveSecurityLevel(50);
////   mTestObj->loadLockStatus();
////   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
////}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, loadLockStatus_UseCase_04_CMDiagnosis_Feature_Enabled_ALD_NotConnected)
//{
//   mIsFeatureALDCMDiagnosisEnabled  = true;
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   mTestObj->loadLockStatus();
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, getSeed_OK)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//
//   // DIA_E_FSM_NOT_AVAILABLE is expected here as we have not created the FSM and we can omit the final trigger here
//   EXPECT_EQ(DIA_E_FSM_NOT_AVAILABLE,mTestObj->getSeed());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, getSeed_Failed_UnableToGetSeedInitializationVector)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_FAILED));
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).Times(0);
//
//   EXPECT_EQ(DIA_FAILED,mTestObj->getSeed());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, getSeed_Failed_NoInterfaceToSystemAdapter)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).Times(0);
//
//   EXPECT_EQ(DIA_FAILED,mTestObj->getSeed());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, getSeed_Failed_UnableToSendRequestToALD)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_FAILED));
//
//   EXPECT_EQ(DIA_FAILED,mTestObj->getSeed());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, acceptKey_OK)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//
//   std::vector<uint8_t> keyData;
//   // DIA_E_FSM_NOT_AVAILABLE is expected here as we have not created the FSM and we can omit the final trigger here
//   EXPECT_EQ(DIA_E_FSM_NOT_AVAILABLE,mTestObj->acceptKey(keyData));
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, acceptKey_Failed_NoInterfaceToSystemAdapter)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//
////   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).Times(0);
//
//   std::vector<uint8_t> keyData;
//   EXPECT_EQ(DIA_FAILED,mTestObj->acceptKey(keyData));
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, acceptKey_Failed_UnableToSendRequestToALD)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
////   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_FAILED));
//
//   std::vector<uint8_t> keyData;
//   EXPECT_EQ(DIA_FAILED,mTestObj->acceptKey(keyData));
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, unlockAuthorizationLevel_OK)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   // create mock object for the ALD system adapter
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1);
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, getActiveLevel()).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillRepeatedly(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   // initialize the security level object (e.g. create the internal state machine object)
//   mTestObj->initialize();
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("Idle",mTestObj->mock_getStateName());
//
//   dia_IAuthorizationLevelListener* pListener = 0;
//   EXPECT_EQ(DIA_SUCCESS,querySysAdapterListener<dia_IAuthorizationLevelListener>(&pListener));
//   EXPECT_NE((dia_IAuthorizationLevelListener*) NULL,pListener);
//
//   pListener->vOnLevel(50);
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("SecLevelNotActive",mTestObj->mock_getStateName());
//
//   // request the seed
//   EXPECT_EQ(DIA_E_NO_ERROR,mTestObj->getSeed());
//
//   // simulate that by ALD returns a seed value
//   uint8_t vecSeedData[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> seedVec;
//   seedVec.insert(seedVec.end(), &vecSeedData[0], &vecSeedData[sizeof(vecSeedData)/sizeof(uint8_t)]);
//
//   mTestObj->vOnSeed(seedVec);
//
//   // simulate that the external tester sends a key calculated on base of the returned seed
//   uint8_t vecKeyData[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> keyVec;
//   keyVec.insert(keyVec.end(), &vecKeyData[0], &vecKeyData[sizeof(vecKeyData)/sizeof(uint8_t)]);
//
//   EXPECT_EQ(DIA_E_RESPONSE_PENDING,mTestObj->acceptKey(keyVec));
//
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1); //WillOnce(Return(true));
//
//   // we assume that the enable flag is available in the persistent partition
//   mIsFeatureALDCMDiagnosisEnabled = true;
//
//   // simulate that the ALD has accepted the key
//   mTestObj->vOnKeyValidationResult(DIA_SUCCESS);
//
//   // at the end the security level must be activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, startup_EnabledByAccident_Level0)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   // create mock object for the ALD system adapter
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   // we assume that the file switch is available although we are in ALD level 0 (all interfaces locked)
//   mIsFeatureALDCMDiagnosisEnabled = true;
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillRepeatedly(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
////   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1);
////   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
////   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, getActiveLevel()).WillOnce(Return(DIA_SUCCESS));
//
//   // initialize the security level object (e.g. create the internal state machine object)
//   mTestObj->initialize();
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("Idle",mTestObj->mock_getStateName());
//   // if we check explicitly the level must return that it is not yet active
//   EXPECT_FALSE(mTestObj->isActive());
//
//   dia_IAuthorizationLevelListener* pListener = 0;
//   EXPECT_EQ(DIA_SUCCESS,querySysAdapterListener<dia_IAuthorizationLevelListener>(&pListener));
//   EXPECT_NE((dia_IAuthorizationLevelListener*) NULL,pListener);
//
//   // we assume that the device was locked at EOL
//   pListener->vOnLevel(0);
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("SecLevelNotActive",mTestObj->mock_getStateName());
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   // if we check explicitly the level must return that it is not active as we are in level 0
//   EXPECT_FALSE(mTestObj->isActive());
//
////   // request the seed
////   EXPECT_EQ(DIA_E_NO_ERROR,mTestObj->getSeed());
////
////   // simulate that by ALD returns a seed value
////   uint8_t vecSeedData[] = {
////         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
////         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
////   };
////
////   std::vector<uint8_t> seedVec;
////   seedVec.insert(seedVec.end(), &vecSeedData[0], &vecSeedData[sizeof(vecSeedData)/sizeof(uint8_t)]);
////
////   mTestObj->vOnSeed(seedVec);
////
////   // simulate that the external tester sends a key calculated on base of the returned seed
////   uint8_t vecKeyData[] = {
////         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
////         0x00, 0x00, 0x00, 0x00,
////         0x00, 0x00, 0x00, 0x00,
////         0x00, 0x00, 0x00, 0x00
////   };
////
////   std::vector<uint8_t> keyVec;
////   keyVec.insert(keyVec.end(), &vecKeyData[0], &vecKeyData[sizeof(vecKeyData)/sizeof(uint8_t)]);
////
////   EXPECT_EQ(DIA_E_RESPONSE_PENDING,mTestObj->acceptKey(keyVec));
////
////   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1); //WillOnce(Return(true));
////
////   // we assume that the enable flag is available in the persistent partition
////   mIsFeatureALDCMDiagnosisEnabled = true;
////
////   // simulate that the ALD has accepted the key
////   mTestObj->vOnKeyValidationResult(DIA_SUCCESS);
////
////   // at the end the security level must be activated
////   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, startup_PermanentlyEnabled)
//{
//   // diagnosis waits
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   // create mock object for the ALD system adapter
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
////   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(2);
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, getActiveLevel()).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillRepeatedly(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   // we assume that the enable flag is available in the persistent partition
//   mIsFeatureALDCMDiagnosisEnabled = true;
//
//   // initialize the security level object (e.g. create the internal state machine object)
//   mTestObj->initialize();
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("Idle",mTestObj->mock_getStateName());
//
//   mTestObj->vOnLevel(50);
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("SecLevelActiveNoRestriction",mTestObj->mock_getStateName());
//
////   // at beginning it is assumed that the security level is not activated
////   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
////
////   // request the seed
////   EXPECT_EQ(DIA_E_NO_ERROR,mTestObj->getSeed());
////
////   // simulate that by ALD returns a seed value
////   uint8_t vecSeedData[] = {
////         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
////         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
////   };
////
////   std::vector<uint8_t> seedVec;
////   seedVec.insert(seedVec.end(), &vecSeedData[0], &vecSeedData[sizeof(vecSeedData)/sizeof(uint8_t)]);
////
////   mTestObj->vOnSeed(seedVec);
////
////   // simulate that the external tester sends a key calculated on base of the returned seed
////   uint8_t vecKeyData[] = {
////         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
////         0x00, 0x00, 0x00, 0x00,
////         0x00, 0x00, 0x00, 0x00,
////         0x00, 0x00, 0x00, 0x00
////   };
////
////   std::vector<uint8_t> keyVec;
////   keyVec.insert(keyVec.end(), &vecKeyData[0], &vecKeyData[sizeof(vecKeyData)/sizeof(uint8_t)]);
////
////   EXPECT_EQ(DIA_E_RESPONSE_PENDING,mTestObj->acceptKey(keyVec));
////
////   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1); //WillOnce(Return(true));
////
////   // simulate that the ALD has accepted the key
////   mTestObj->vOnKeyValidationResult(DIA_SUCCESS);
//
//   // at the end the security level must be activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTSecurityLevelALD, failedToUnlockNewAuthorizationLevel_DiagnosisActivatedInOldAndNewLevel)
//{
//   dia_SystemAdapterFacade* pSAFacade = createInstanceOfSystemAdapterFacade();
//
//   // create mock object for the ALD system adapter
//   dia_IMockAuthorizationLevel* pAuthorizationLevel = new dia_IMockAuthorizationLevel();
//   pSAFacade->setInterface<dia_IAuthorizationLevel>(pAuthorizationLevel);
//   tDiaResult retCode = assignInterfaceAndNotifier<dia_IAuthorizationLevel,dia_IAuthorizationLevelListener,dia_IAuthorizationLevelNotifier>(pAuthorizationLevel);
//
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_ALD_SEED_INPUT_DATA,An<std::vector<uint8_t>&>())).WillRepeatedly(Invoke(this, &dia_UTSecurityLevelALD::fakeGetMainboardSerialNumber));
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1);
//   EXPECT_CALL(*pAuthorizationLevel, requestSeed(An<const std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, provideKey(An<const std::vector<uint8_t>&>())).WillRepeatedly(Return(DIA_SUCCESS));
//   EXPECT_CALL(*pAuthorizationLevel, getActiveLevel()).WillOnce(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_FEATURE_ALD_SUPPLIER_DIAGNOSIS_ENABLED,An<bool&>())).WillRepeatedly(Invoke(this, &dia_UTSecurityLevelALD::fakeReadFeatureALDCMDiagnosisEnabled));
//
//   // initialize the security level object (e.g. create the internal state machine object)
//   mTestObj->initialize();
//
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_NOT_ACTIVE,mTestObj->getStatus());
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("Idle",mTestObj->mock_getStateName());
//
//   dia_IAuthorizationLevelListener* pListener = 0;
//   EXPECT_EQ(DIA_SUCCESS,querySysAdapterListener<dia_IAuthorizationLevelListener>(&pListener));
//   EXPECT_NE((dia_IAuthorizationLevelListener*) NULL,pListener);
//
//   pListener->vOnLevel(50);
//   // at beginning it is assumed that the security level is not activated
//   EXPECT_STREQ("SecLevelNotActive",mTestObj->mock_getStateName());
//
//   // request the seed
//   EXPECT_EQ(DIA_E_NO_ERROR,mTestObj->getSeed());
//
//   // simulate that by ALD returns a seed value
//   uint8_t vecSeedData[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> seedVec;
//   seedVec.insert(seedVec.end(), &vecSeedData[0], &vecSeedData[sizeof(vecSeedData)/sizeof(uint8_t)]);
//
//   mTestObj->vOnSeed(seedVec);
//
//   // simulate that the external tester sends a key calculated on base of the returned seed
//   uint8_t vecKeyData[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> keyVec;
//   keyVec.insert(keyVec.end(), &vecKeyData[0], &vecKeyData[sizeof(vecKeyData)/sizeof(uint8_t)]);
//
//   EXPECT_EQ(DIA_E_RESPONSE_PENDING,mTestObj->acceptKey(keyVec));
//
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(1); //WillOnce(Return(true));
//
//   // we assume that the enable flag is available in the persistent partition
//   mIsFeatureALDCMDiagnosisEnabled = true;
//
//   // simulate that the ALD has accepted the key
//   mTestObj->vOnKeyValidationResult(DIA_SUCCESS);
//
//   // at the end the security level must be activated
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
//
//   // request a seed for activating the next level
//   EXPECT_EQ(DIA_E_NO_ERROR,mTestObj->getSeed());
//
//   // simulate that by ALD returns a seed value
//   uint8_t vecSeedData2[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> seedVec2;
//   seedVec2.insert(seedVec2.end(), &vecSeedData2[0], &vecSeedData2[sizeof(vecSeedData2)/sizeof(uint8_t)]);
//
//   mTestObj->vOnSeed(seedVec2);
//
//   // simulate that the external tester sends a key calculated on base of the returned seed
//   uint8_t vecKeyData2[] = {
//         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00,
//         0x00, 0x00, 0x00, 0x00
//   };
//
//   std::vector<uint8_t> keyVec2;
//   keyVec2.insert(keyVec2.end(), &vecKeyData2[0], &vecKeyData2[sizeof(vecKeyData2)/sizeof(uint8_t)]);
//
//   EXPECT_EQ(DIA_E_RESPONSE_PENDING,mTestObj->acceptKey(keyVec2));
//
//   EXPECT_CALL(*mpSecurityManager, onSecurityLevelUpdate(An<dia_SecurityLevel&>())).Times(0); //WillOnce(Return(true));
//
//   // we assume that the enable flag is available in the persistent partition
//   mIsFeatureALDCMDiagnosisEnabled = true;
//
//   // simulate that the ALD has rejected the key, e.g. because it has an invalid length
//   mTestObj->vOnKeyValidationResult(DIA_FAILED);
//
//   // as we started in level 50 where all interfaces are unlocked we should retain in that state
//   EXPECT_EQ(DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE,mTestObj->getStatus());
//}
//

#endif
