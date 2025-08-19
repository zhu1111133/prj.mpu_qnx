/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_MockDemEventMemoryManager.h>
#include "dia_DemOperationCycle.h"

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemOperationCycle
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<DemOperationCycle> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemOperationCycle::SetUp()
{
   setEventMemoryManagerFunctionPointers( UTgetInstanceOfEventMemoryManager, UTreleaseInstanceOfEventMemoryManager );
   m_TestObj = std::make_shared<DemOperationCycle>( "OperationCycle" );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemOperationCycle::TearDown()
{
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setup() );
   ASSERT_TRUE( m_TestObj->isSetupDone() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_setup_noEventMemoryManager )
{
   setEventMemoryManagerFunctionPointers( UTgetInstanceOfEventMemoryManagerNullptr, UTreleaseInstanceOfEventMemoryManager );
   ASSERT_EQ( DIA_FAILED, m_TestObj->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_operationCycleStart )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setup() );
   ASSERT_TRUE( m_TestObj->isSetupDone() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->operationCycleStart() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_operationCycleEnd_noEventMemoryManager )
{
   setEventMemoryManagerFunctionPointers( UTgetInstanceOfEventMemoryManagerNullptr, UTreleaseInstanceOfEventMemoryManager );
   ASSERT_EQ( DIA_FAILED, m_TestObj->operationCycleEnd() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_operationCycleEnd )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setup() );
   ASSERT_TRUE( m_TestObj->isSetupDone() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->operationCycleStart() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->operationCycleEnd() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_operationCycleStart_noEventMemoryManager )
{
   setEventMemoryManagerFunctionPointers( UTgetInstanceOfEventMemoryManagerNullptr, UTreleaseInstanceOfEventMemoryManager );
   ASSERT_EQ( DIA_FAILED, m_TestObj->operationCycleStart() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_isSetupDone_notInitialized )
{
   ASSERT_FALSE( m_TestObj->isSetupDone() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemOperationCycle, OPCycle_setOperationCycleActive )
{
   m_TestObj->setOperationCycleActive();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
