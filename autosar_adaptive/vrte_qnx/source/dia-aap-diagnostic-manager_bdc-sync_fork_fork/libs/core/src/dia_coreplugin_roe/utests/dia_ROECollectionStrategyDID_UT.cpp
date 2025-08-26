/*!
 * \file       dia_ROECollectionStrategyDID_UT.cpp
 *
 * \brief      ROECollectionStrategyDID UTs
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#define ROECollectionStrategy   UTForROEStrategy
#define protected               public
#include "dia_ROECollectionStrategyDID.h"
#undef protected
#undef ROECollectionStrategy

#define RoEManager   UTForManager
#define private      public
#include "dia_ResponseOnEventManager.h"
#undef private
#undef RoEManager

#include "mocks/dia_MockResponseOnEventManager.h"
#include "mocks/dia_MockResponseOnEventDIDScheduler.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class UTRoeCollectionStrategy
   : public ::testing::Test
{
public:
   UTRoeCollectionStrategy()
      : ::testing::Test()
   {
   }

protected:
   std::shared_ptr<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> m_RoeCollectionStrategyDIDItem { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTRoeCollectionStrategy::SetUp()
{
   m_RoeCollectionStrategyDIDItem = std::make_shared<ROECollectionStrategyDID::ROECollectionStrategyDIDItem>();
   ASSERT_NE( nullptr, m_RoeCollectionStrategyDIDItem );
}

void UTRoeCollectionStrategy::TearDown()
{
   m_RoeCollectionStrategyDIDItem = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem default constructor
///
/// Expected result:
/// Return !nullptr

TEST_F( UTRoeCollectionStrategy, default_constructor_success )
{
   ASSERT_NE( nullptr, m_RoeCollectionStrategyDIDItem );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem constructor with params
///
/// Expected result:
/// Return !nullptr

TEST_F( UTRoeCollectionStrategy, constructor_success )
{
   std::vector<uint8_t> data { 0x01, 0x02 };

   m_RoeCollectionStrategyDIDItem = std::make_shared<ROECollectionStrategyDID::ROECollectionStrategyDIDItem>( 0x57, std::move( data ) );
   ASSERT_NE( nullptr, m_RoeCollectionStrategyDIDItem );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem setDID & getDID
///
/// Expected result:
/// Return 0x12

TEST_F( UTRoeCollectionStrategy, getDID_success )
{
   m_RoeCollectionStrategyDIDItem->setDID( 0x12 );
   EXPECT_EQ( 0x12, m_RoeCollectionStrategyDIDItem->getDID() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem setDIDData & releaseData
///
/// Expected result:
/// Return m_didData

TEST_F( UTRoeCollectionStrategy, releaseData_success )
{
   std::vector<uint8_t> data { 0x01, 0x02 };

   m_RoeCollectionStrategyDIDItem->setDIDData( std::move( data ) );
   std::vector<uint8_t> released_data {};

   released_data = m_RoeCollectionStrategyDIDItem->releaseData();
   std::vector<uint8_t> toCmp { 0x01, 0x02 };

   EXPECT_EQ( toCmp, released_data );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem reserveData & addDataByte
///
/// Expected result:
/// Return

TEST_F( UTRoeCollectionStrategy, addDataByte_success )
{
   m_RoeCollectionStrategyDIDItem->reserveData( 1 );
   m_RoeCollectionStrategyDIDItem->addDataByte( 0x03 );

   std::vector<uint8_t> released_data {};

   released_data = m_RoeCollectionStrategyDIDItem->releaseData();

   EXPECT_EQ( 1, released_data.size() );
   EXPECT_EQ( 0x03, released_data[0] );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem onResponseReady, roeManager is nullptr
///
/// Expected result:
/// Return

TEST_F( UTRoeCollectionStrategy, onResponseReady_roeManager_nullptr )
{
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;
   std::vector<uint8_t>                                                data { 0x01, 0x02 };

   items.push_back( ROECollectionStrategyDID::ROECollectionStrategyDIDItem( 0x18, std::move( data ) ) );
   MockResponseOnEventManager::preventSingletonCreation = true;
   MockResponseOnEventManager::useMockSingleton         = true;
   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );

   ROECollectionStrategyDID::onResponseReady( std::move( items ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem onResponseReady, didScheduler is nullptr
///
/// Expected result:
/// Return

TEST_F( UTRoeCollectionStrategy, onResponseReady_didScheduler_nullptr )
{
   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;
   std::vector<uint8_t>                                                data { 0x01, 0x02 };

   items.push_back( ROECollectionStrategyDID::ROECollectionStrategyDIDItem( 0x18, std::move( data ) ) );

   ROECollectionStrategyDID::onResponseReady( std::move( items ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test ROECollectionStrategyDIDItem onResponseReady, postFunctorEvent returns success
///
/// Expected result:
/// Return

TEST_F( UTRoeCollectionStrategy, onResponseReady_postFunctorEvent_success )
{
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   ASSERT_NE( nullptr, roeManager_sp );
   roeManager_sp->m_schedulerDID_sp = std::make_shared<MockResponseOnEventDIDScheduler>();
   ASSERT_NE( nullptr, roeManager_sp->m_schedulerDID_sp );

   std::vector<ROECollectionStrategyDID::ROECollectionStrategyDIDItem> items;
   std::vector<uint8_t>                                                data { 0x01, 0x02 };

   items.push_back( ROECollectionStrategyDID::ROECollectionStrategyDIDItem( 0x18, std::move( data ) ) );

   ROECollectionStrategyDID::onResponseReady( std::move( items ) );
}

} // namespace roe

} // namespace dia
