/*!
 * \file
 *
 * \brief
 *
 * \details    This file contains UTs with non fully mocked environment
 *             (see dia_UTSetupEngine.h)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerGenericClearDiagnosticInformation.h>
#include "dia_MessageBufferUDS.h"
#include <generics/dia_UTSetupEngine.h>
#include <dia_MockEngineManager.h>

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

class UTServiceHandlerGenericClearDiagnosticInformation1
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

public:
   tDiaResult fakeResponseEvent( std::shared_ptr<ukernel::Event> f_event_sp )
   {
      if( nullptr != f_event_sp )
      {
         f_event_sp->execute();
      }

      return DIA_SUCCESS;
   }

protected:
   std::shared_ptr<ServiceHandlerGenericClearDiagnosticInformation> m_TestObj { nullptr };
};

void UTServiceHandlerGenericClearDiagnosticInformation1::SetUp()
{
   m_TestObj = std::make_shared<ServiceHandlerGenericClearDiagnosticInformation>();
   SetupEngine( m_TestObj );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation1::fakeResponseEvent ) );
}

void UTServiceHandlerGenericClearDiagnosticInformation1::TearDown()
{
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------

// Traces OFF
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation1, wrong_Conditions_0 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------

// Traces OFF
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation1, wrong_Conditions_1 )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0x01, 0x00 } );
   m_TestObj->vProcessRequest( mVecArgs );
   checkForNegativeResponse( DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericClearDiagnosticInformation1, vOnClearError )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0x01, 0x00 } );
   m_TestObj->vOnClearError( DIA_SUCCESS );

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkForNegativeResponse( DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, defaultNrc );
}

// ----------------------------------------------------------------------------

} // namespace dem_srvhdl

} // namespace dia
