/**
 * \file
 *
 * \brief      Contains unit tests for class dia::EcuResetManager
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_EcuReset.h"
#include "dia_EcuResetManager.h"
#include "dia_MockEcuResetManager.h"
#include "dia_MockEcuResetStrategy.h"

namespace dia {

namespace ecureset {

/*!
 * \class   UTResetEcuManager
 *
 * \brief   base class for unittest related to dia_EcuResetManager
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_coreplugin_ecureset_UT
 *
 */
class UTEcuResetManager
   : public ::testing::Test
{
public:
   UTEcuResetManager()
      : ::testing::Test(),
        m_ecuResetManager_p( nullptr )
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   EcuResetManager*                  m_ecuResetManager_p;
   std::shared_ptr<EcuResetStrategy> m_mockEcuResetStrategyResHard_sp;
   std::shared_ptr<EcuResetStrategy> m_mockEcuResetStrategyResSoft_sp;
};

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
void UTEcuResetManager::SetUp()
{
   MockEcuResetManager::useMockSingleton = false;

   m_ecuResetManager_p = getInstanceOfEcuResetManager();

   ASSERT_NE( nullptr, m_ecuResetManager_p );

   m_mockEcuResetStrategyResHard_sp = std::make_shared<MockEcuResetStrategy>( "MockEcuResetStrategy_ResHard", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   m_mockEcuResetStrategyResSoft_sp = std::make_shared<MockEcuResetStrategy>( "MockEcuResetStrategy_ResSoft", engine::defsUds::DIA_C_U8_UDS_RESET_SOFT );
}

//-----------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
void UTEcuResetManager::TearDown()
{
   releaseInstanceOfEcuResetManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test addEcuResetStrategy
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_addEcuResetStrategy )
{
   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT calls getInstance a second time
TEST_F( UTEcuResetManager, test_getInstanceSecondTime )
{
   EXPECT_NE( nullptr, m_ecuResetManager_p->getInstance() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT calls queryEcuResetStrategyByResetType with a reset type that is not supported
TEST_F( UTEcuResetManager, test_queryEcuResetStrategyByResetType_withUnsupportedResetType )
{
   std::shared_ptr<EcuResetStrategy> requestedEcuResetStrategy_sp { nullptr };

   EXPECT_EQ( DIA_FAILED, m_ecuResetManager_p->queryEcuResetStrategyByResetType( 0xAAU, requestedEcuResetStrategy_sp ) );
   EXPECT_EQ( nullptr, requestedEcuResetStrategy_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT calls queryEcuResetStrategyByResetType with an existing reset type
TEST_F( UTEcuResetManager, test_queryEcuResetStrategyByResetType_withSupportedResetType )
{
   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );

   std::shared_ptr<EcuResetStrategy> requestedEcuResetStrategy_sp { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategyByResetType( engine::defsUds::DIA_C_U8_UDS_RESET_HARD, requestedEcuResetStrategy_sp ) );
   ASSERT_NE( nullptr, requestedEcuResetStrategy_sp );
   EXPECT_EQ( engine::defsUds::DIA_C_U8_UDS_RESET_HARD, requestedEcuResetStrategy_sp->getResetType() );

   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT calls some functions which enter the branch where the resulting reset strategy is nullptr
TEST_F( UTEcuResetManager, test_functions_withStoredNullptrAsResetStrategy )
{
   releaseInstanceOfEcuResetManager();
   MockEcuResetManager::useMockSingleton = true;

   MockEcuResetManager* ecuResetManager_p { static_cast<MockEcuResetManager*>( getInstanceOfEcuResetManager() ) };

   ASSERT_NE( nullptr, ecuResetManager_p );

   EXPECT_EQ( DIA_SUCCESS, ecuResetManager_p->EcuResetManager::addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );

   std::shared_ptr<EcuResetStrategy> requestedEcuResetStrategy_sp { nullptr };

   ecuResetManager_p->vAddNullptrStrategyIntoMapForHardResetType();
   ecuResetManager_p->vAddNullptrStrategyIntoPluginMapForId( m_mockEcuResetStrategyResHard_sp->getUID() );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ecuResetManager_p->EcuResetManager::queryEcuResetStrategyByResetType( engine::defsUds::DIA_C_U8_UDS_RESET_HARD, requestedEcuResetStrategy_sp ) );
   ASSERT_EQ( nullptr, requestedEcuResetStrategy_sp );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ecuResetManager_p->EcuResetManager::queryEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID(), requestedEcuResetStrategy_sp ) );
   ASSERT_EQ( nullptr, requestedEcuResetStrategy_sp );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ecuResetManager_p->EcuResetManager::removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );

   releaseInstanceOfEcuResetManager();
   MockEcuResetManager::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addEcuResetStrategy with EcuResetStrategy pointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_POINTER.
TEST_F( UTEcuResetManager, test_addEcuResetStrategy_withNullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_ecuResetManager_p->addEcuResetStrategy( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test addEcuResetStrategyTwice
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_addEcuResetStrategyTwice )
{
   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   EXPECT_NE( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test removeEcuResetStrategy
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_removeEcuResetStrategy )
{
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   // remove 1st time should be successful
   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
   // remove a 2nd time should lead to an error
   EXPECT_NE( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test queryEcuResetStrategy (1)
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_queryEcuResetStrategy_withOneStrategy )
{
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );

   const UID uid { m_mockEcuResetStrategyResHard_sp->getUID() };

   std::shared_ptr<EcuResetStrategy> ecuResetStrategy_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategy( uid, ecuResetStrategy_p ) );
   ASSERT_NE( nullptr, ecuResetStrategy_p );
   EXPECT_EQ( uid, ecuResetStrategy_p->getUID() );

   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test queryEcuResetStrategy (2)
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_queryEcuResetStrategy_withTwoStrategies )
{
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp ) );

   const UID uid_strategy { m_mockEcuResetStrategyResSoft_sp->getUID() };

   std::shared_ptr<EcuResetStrategy> requestedEcuResetStrategy_sp;

   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategy( uid_strategy, requestedEcuResetStrategy_sp ) );
   ASSERT_NE( nullptr, requestedEcuResetStrategy_sp );
   EXPECT_EQ( uid_strategy, requestedEcuResetStrategy_sp->getUID() );

   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );

   // check if query fails after removal of the strategy
   requestedEcuResetStrategy_sp = nullptr;
   EXPECT_NE( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategy( uid_strategy, requestedEcuResetStrategy_sp ) );
   EXPECT_EQ( nullptr, requestedEcuResetStrategy_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test queryEcuResetStrategyByResetType
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_queryEcuResetStrategyByResetType )
{
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp ) );

   ResetType typeOfReset { engine::defsUds::DIA_C_U8_UDS_RESET_HARD };

   std::shared_ptr<EcuResetStrategy> requestedEcuResetStrategy_sp { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategyByResetType( typeOfReset, requestedEcuResetStrategy_sp ) );
   ASSERT_NE( nullptr, requestedEcuResetStrategy_sp );

   requestedEcuResetStrategy_sp = nullptr;
   typeOfReset                  = engine::defsUds::DIA_C_U8_UDS_RESET_SOFT;
   EXPECT_EQ( DIA_SUCCESS, m_ecuResetManager_p->queryEcuResetStrategyByResetType( typeOfReset, requestedEcuResetStrategy_sp ) );
   ASSERT_NE( nullptr, requestedEcuResetStrategy_sp );

   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test getSizeOfRepository
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_getSizeOfRepository )
{
   EXPECT_EQ( 0U, m_ecuResetManager_p->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   EXPECT_EQ( 1U, m_ecuResetManager_p->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp ) );
   EXPECT_EQ( 2U, m_ecuResetManager_p->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp->getUID() ) );
   EXPECT_EQ( 1U, m_ecuResetManager_p->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
   EXPECT_EQ( 0U, m_ecuResetManager_p->getSizeOfRepository() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test getEcuResetStrategies
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTEcuResetManager, test_getEcuResetStrategies )
{
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResHard_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->addEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp ) );

   std::map<UID, std::shared_ptr<EcuResetStrategy>> const& ecuResetStrategies { m_ecuResetManager_p->getEcuResetStrategies() };

   EXPECT_EQ( 2U, ecuResetStrategies.size() );

   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResSoft_sp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_ecuResetManager_p->removeEcuResetStrategy( m_mockEcuResetStrategyResHard_sp->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ecureset

} // namespace dia
