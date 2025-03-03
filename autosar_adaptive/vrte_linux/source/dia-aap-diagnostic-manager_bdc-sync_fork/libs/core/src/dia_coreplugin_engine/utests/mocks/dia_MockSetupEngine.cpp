/*!
 * \file
 *
 * \brief      Mock for Setup Engine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include "dia_MockSetupEngine.h"
#include <dia_Factory.h>
#include <dia_MockFactory.h>
#include <dia_trace.h>
#include <dia_MessageBufferUDS.h>
#include <dia_UTHelpers.h>

namespace dia {

namespace engine {

// ----------------------------------------------------------------------------------------------------------------- //

MockSetupEngine::MockSetupEngine()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

MockSetupEngine::~MockSetupEngine()
{
   if( nullptr != m_Msg )
   {
      delete m_Msg;
      m_Msg = nullptr;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void MockSetupEngine::setupEngine( std::shared_ptr<engine::ServiceHandlerUDS> f_serviceHandler )
{
   DIA_TR_SCOPE();

   m_VecArgs.clear();
   m_Factory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();
   ASSERT_NE( nullptr, m_Factory );

   m_Factory->loadNRCMappings( m_CommonNRCMapping.m_CommonNRCMapping );

   m_ConfigManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, m_ConfigManager );

   m_ServiceHandler = f_serviceHandler;
   ASSERT_NE( nullptr, m_ServiceHandler );

   m_ServiceHandler->setFactory( m_Factory );
}

// ----------------------------------------------------------------------------------------------------------------- //

void MockSetupEngine::tearDownEngine()
{
   DIA_TR_SCOPE();

   props::releaseInstanceOfPropertyManager(); //delete mpSetupConfigManager;
   ukernel::releaseInstanceOfFactory();

   m_ServiceHandler = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

void MockSetupEngine::checkForNegativeResponse( uint8_t f_Sid, uint8_t f_Nrc )
{
   uint8_t* pResult { m_Msg->u8GetBuffer() };

   ASSERT_EQ( 3U, m_Msg->u32GetDataLength() );
   ASSERT_EQ( 0x7Fu, pResult[0] );
   ASSERT_EQ( f_Sid, pResult[1] );
   ASSERT_EQ( f_Nrc, pResult[2] );
}

// ----------------------------------------------------------------------------------------------------------------- //

engine::MessageBufferUDS* MockSetupEngine::setMsg( std::vector<uint8_t> const& f_data )
{
   delete m_Msg;
   m_Msg = new MessageBufferUDS( &f_data[0], (uint16_t) f_data.size(), 0 );
   m_ServiceHandler->setMsgBuffer( m_Msg );

   return m_Msg;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool MockSetupEngine::checkUdsResult( std::vector<uint8_t> const& f_udsExpect )
{
   std::vector<uint8_t> udsActual;
   uint32_t             numBytes { m_Msg->u32GetDataLength() };
   uint8_t*             dataStart { m_Msg->u8GetBuffer() };

   for( uint32_t i { 0u }; i < numBytes; ++i )
   {
      udsActual.push_back( dataStart[i] );
   }

   bool res { ukernel::ut::checkVectors( f_udsExpect, udsActual ) };

   EXPECT_EQ( true, res );

   return res;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
