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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_ServiceHandlerInternalContextUpdateTrigger.h>
#include <dia_MessageBufferUDS.h>
#include <generics/dia_UTSetupEngine.h>

namespace dia {

using namespace engine::defsUds;
namespace srvhdl_internal {

class UTServiceHandlerInternalContextUpdateTrigger
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerInternalContextUpdateTrigger> m_TestObj { nullptr };
};

void UTServiceHandlerInternalContextUpdateTrigger::SetUp()
{
   m_TestObj = std::make_shared<ServiceHandlerInternalContextUpdateTrigger>();
   SetupEngine( m_TestObj );
}

void UTServiceHandlerInternalContextUpdateTrigger::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalContextUpdateTrigger, contextUpdateTrigger )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, 0x01U } );
   m_TestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0xFDU, 0x01U } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalContextUpdateTrigger, tooLongMsg_NegativeResponse )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, 0x01U, 0x12U, 0x34U } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalContextUpdateTrigger, tooShortMsg_NegativeResponse )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerInternalContextUpdateTrigger, undefinedSubFunction_NegativeResponse )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, 0x02 } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace srvhdl_internal

} // namespace dia
