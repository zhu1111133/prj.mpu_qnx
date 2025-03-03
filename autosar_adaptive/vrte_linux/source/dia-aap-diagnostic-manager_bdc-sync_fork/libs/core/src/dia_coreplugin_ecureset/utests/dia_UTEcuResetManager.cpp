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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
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
        m_pEcuResetManager( nullptr )
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   EcuResetManager*                  m_pEcuResetManager;
   std::shared_ptr<EcuResetStrategy> m_pMockEcuResetStrategy_ResHard;
   std::shared_ptr<EcuResetStrategy> m_pMockEcuResetStrategy_ResSoft;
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

   m_pEcuResetManager = getInstanceOfEcuResetManager();

   ASSERT_NE( nullptr, m_pEcuResetManager );

   m_pMockEcuResetStrategy_ResHard = std::make_shared<MockEcuResetStrategy>( "MockEcuResetStrategy_ResHard", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );
   ASSERT_NE( nullptr, m_pMockEcuResetStrategy_ResHard );

   m_pMockEcuResetStrategy_ResSoft = std::make_shared<MockEcuResetStrategy>( "MockEcuResetStrategy_ResSoft", engine::defsUds::DIA_C_U8_UDS_RESET_SOFT );
   ASSERT_NE( nullptr, m_pMockEcuResetStrategy_ResSoft );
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
   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addEcuResetStrategy with EcuResetStrategy pointer is nullptr
///
/// Expected result:
///    return DIA_E_INVALID_POINTER.
TEST_F( UTEcuResetManager, test_addEcuResetStrategy_withNullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pEcuResetManager->addEcuResetStrategy( nullptr ) );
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
   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   EXPECT_NE( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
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
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   // remove 1st time should be successful
   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
   // remove a 2nd time should lead to an error
   EXPECT_NE( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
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
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );

   const UID uid = m_pMockEcuResetStrategy_ResHard->getUID();

   std::shared_ptr<EcuResetStrategy> pEcuResetStrategy_2;

   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->queryEcuResetStrategy( uid, pEcuResetStrategy_2 ) );
   ASSERT_NE( nullptr, pEcuResetStrategy_2 );
   EXPECT_EQ( uid, pEcuResetStrategy_2->getUID() );

   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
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
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft ) );

   const UID uid_strategy2 = m_pMockEcuResetStrategy_ResSoft->getUID();

   std::shared_ptr<EcuResetStrategy> pRequestedEcuResetStrategy;

   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->queryEcuResetStrategy( uid_strategy2, pRequestedEcuResetStrategy ) );
   ASSERT_NE( nullptr, pRequestedEcuResetStrategy );
   EXPECT_EQ( uid_strategy2, pRequestedEcuResetStrategy->getUID() );

   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );

   // check if query fails after removal of the strategy
   pRequestedEcuResetStrategy = nullptr;
   EXPECT_NE( DIA_SUCCESS, m_pEcuResetManager->queryEcuResetStrategy( uid_strategy2, pRequestedEcuResetStrategy ) );
   EXPECT_EQ( nullptr, pRequestedEcuResetStrategy );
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
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft ) );

   ResetType typeOfReset = engine::defsUds::DIA_C_U8_UDS_RESET_HARD;

   std::shared_ptr<EcuResetStrategy> pRequestedEcuResetStrategy;

   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->queryEcuResetStrategyByResetType( typeOfReset, pRequestedEcuResetStrategy ) );
   ASSERT_NE( nullptr, pRequestedEcuResetStrategy );

   pRequestedEcuResetStrategy = nullptr;
   typeOfReset                = engine::defsUds::DIA_C_U8_UDS_RESET_SOFT;
   EXPECT_EQ( DIA_SUCCESS, m_pEcuResetManager->queryEcuResetStrategyByResetType( typeOfReset, pRequestedEcuResetStrategy ) );
   ASSERT_NE( nullptr, pRequestedEcuResetStrategy );

   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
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
   EXPECT_EQ( 0U, m_pEcuResetManager->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   EXPECT_EQ( 1U, m_pEcuResetManager->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft ) );
   EXPECT_EQ( 2U, m_pEcuResetManager->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft->getUID() ) );
   EXPECT_EQ( 1U, m_pEcuResetManager->getSizeOfRepository() );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
   EXPECT_EQ( 0U, m_pEcuResetManager->getSizeOfRepository() );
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
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResHard ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->addEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft ) );

   std::map<UID, std::shared_ptr<EcuResetStrategy>> const& ecuResetStrategies = m_pEcuResetManager->getEcuResetStrategies();

   EXPECT_EQ( 2U, ecuResetStrategies.size() );

   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResSoft->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, m_pEcuResetManager->removeEcuResetStrategy( m_pMockEcuResetStrategy_ResHard->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ecureset

} // namespace dia
