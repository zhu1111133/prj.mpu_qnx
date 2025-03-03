/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerInternalUtilities.h>
#include "dia_MessageBufferUDS.h"
#include <generics/dia_UTSetupEngine.h>
#include <dia_MockDemEventMemoryManager.h>

namespace dia {

using namespace engine::defsUds;

namespace dem {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( EventMemoryManager )

t_EventMemoryManagerFP getInstanceOfEventMemoryManagerFP = EventMemoryManager::getInstance;
t_voidFP releaseInstanceOfEventMemoryManagerFP = EventMemoryManager::deleteInstance;

// ----------------------------------------------------------------------------------------------------------------- //

void setEventMemoryManagerFunctionPointers( t_EventMemoryManagerFP getInstanceOfEventMemoryManager, t_voidFP releaseInstanceOfEventMemoryManager )
{
   getInstanceOfEventMemoryManagerFP     = getInstanceOfEventMemoryManager;
   releaseInstanceOfEventMemoryManagerFP = releaseInstanceOfEventMemoryManager;
}

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager* getInstanceOfEventMemoryManager()
{
   return getInstanceOfEventMemoryManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfEventMemoryManager()
{
   releaseInstanceOfEventMemoryManagerFP();
}

}
namespace srvhdl_internal {

class UTServiceHandlerInternalUtilities
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerInternalUtilities> m_TestObj;
   dia::dem::EventMemoryManager*                    m_pDemEventMemoryManager { nullptr };
};

void UTServiceHandlerInternalUtilities::SetUp()
{
   m_TestObj = std::make_shared<ServiceHandlerInternalUtilities>();
   SetupEngine( m_TestObj );
   dem::setEventMemoryManagerFunctionPointers( dem::UTgetInstanceOfEventMemoryManager, dem::UTreleaseInstanceOfEventMemoryManager );
   m_pDemEventMemoryManager = dem::UTgetInstanceOfEventMemoryManager();
}

void UTServiceHandlerInternalUtilities::TearDown()
{
   dem::UTreleaseInstanceOfEventMemoryManager();
   m_pDemEventMemoryManager = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, resetPeakValue )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x05U, 0xFFU } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x05U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

#define DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT   // Note that this is currently defined in dia_utilities.h for the production code
#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
TEST_F( UTServiceHandlerInternalUtilities, requestPeakValueNon0xFFInput )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x05U, 0x1U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, requestPeakValue )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x05U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } );
}
#endif

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, wait60ms )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x06U, 0x00U, 0x03CU } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x06U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, waitWithoutGivenTimeToEnterErrorBranch )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x06U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7F, 0xBBU, 0x13U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, waitWithTooManyParameters )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x06U, 0x00U, 0x03CU, 0x00U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x7F, 0xBBU, 0x13U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalUtilities, stopTracelogger )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x07U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x07U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with unknown subfunction
///
/// Expected result:
///    negtive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Unknown )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x99U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0xBBU, 0x12U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry failed
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Failed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x08U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x08U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry failed and an u8 ITC in the message
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Failed_Withu8ITC )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x08U, 0x02U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x08U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry failed and an u16 ITC in the message
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Failed_Withu16ITC )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x08U, 0x02U, 0x03U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x08U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry passed
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Passed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x09U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x09U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry passed and an u8 ITC in the message
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Passed_Withu8ITC )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x09U, 0x3U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x09U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate fake test report entry passed and an u32 ITC in the message
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_Generate_Fake_Testreport_Entry_Passed_Withu32ITC )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x09U, 0x1, 0x0, 0x3, 0x2 } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x09U } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate trace and no identifier
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_GenerateTrace_NoIdentifier )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x0AU } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x0AU } );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test for vProcessRequest functionality with generate trace and given identifier
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_GenerateTrace_GivenIdentifier )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x0AU, 0x1 } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x0AU } );
}

/// Description:
///    Test for vProcessRequest functionality with persist error memory
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( UTServiceHandlerInternalUtilities, vProcessRequest_PersistErrormemory )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES, 0x0BU } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0xFBU, 0x0BU } );
}

// ----------------------------------------------------------------------------

} // namespace srvhdl_internal

} // namespace dia
