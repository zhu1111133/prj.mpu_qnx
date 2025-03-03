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
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerInternalLogAndTrace.h>
#include "dia_MessageBufferUDS.h"
#include <generics/dia_UTSetupEngine.h>

namespace dia {

using namespace engine::defsUds;

namespace srvhdl_internal {

constexpr uint8_t SERVICE_ID_POS_RESPONSE { 0xFAU };       // 0xBA + 0x40
constexpr uint8_t TRACE_INVALID_LOGLEVEL { 0x0FU };


class UTServiceHandlerInternalLogAndTrace
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerInternalLogAndTrace> m_TestObj { nullptr };
};

void UTServiceHandlerInternalLogAndTrace::SetUp()
{
   m_TestObj = std::make_shared<ServiceHandlerInternalLogAndTrace>();
   SetupEngine( m_TestObj );
}

void UTServiceHandlerInternalLogAndTrace::TearDown()
{
}

// ------------------------------------------------------------------------------------------------

// Traces OFF
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_00 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_OFF } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - FATAL
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_FATAL )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_ERR ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - WARNING
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_WARNING )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_WRN ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - MINIMAL
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_MINIMAL )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_MIN ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO (same as INFO5)
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO1
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO1 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF1 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO2
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO2 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF2 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO3
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO3 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF3 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO4
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO4 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF4 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - INFO5
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_INFO5 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_INF5 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ------------------------------------------------------------------------------------------------

// Traces ON - DEBUG
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - DEBUG1
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG1 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB1 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - DEBUG2
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG2 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB2 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - DEBUG3
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG3 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB3 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - DEBUG4
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG4 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB4 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - DEBUG5
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_DEBUG5 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB5 ) } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Traces ON - UNKOWN
TEST_F( UTServiceHandlerInternalLogAndTrace, setTrace_01_UNKNOWN )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, TRACE_INVALID_LOGLEVEL } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_OUT_OF_RANGE );
}

// ------------------------------------------------------------------------------------------------

// Get trace level
TEST_F( UTServiceHandlerInternalLogAndTrace, getTraceLevel )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, TRACE_MODE_ON } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, uint8_t( TR_LEVEL_VRB5 ) } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_SET } );

   // TODO: the parameter logmode '0x01' is not required for this service request and should be removed
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_GET, 0x01U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_LEVEL_GET, uint8_t( TR_LEVEL_VRB5 ) } );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_1 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF, 0x12U, 0x34U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_2 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_STATE_ONOFF } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_3 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_LEVEL_SET, 0x05U, 0x00U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_4 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, 0x03U, 0x01U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_5 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, 0x06U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, WrongConditions_6 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, 0x07U, 0x01U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTServiceHandlerInternalLogAndTrace, LogTagAdd_01 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE, SERVICE_SUB_FUNC_LOG_TAG_ADD, 0U, 1U, 2U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ SERVICE_ID_POS_RESPONSE, SERVICE_SUB_FUNC_LOG_TAG_ADD } );
}

// ------------------------------------------------------------------------------------------------

} // namespace srvhdl_internal

} // namespace dia
