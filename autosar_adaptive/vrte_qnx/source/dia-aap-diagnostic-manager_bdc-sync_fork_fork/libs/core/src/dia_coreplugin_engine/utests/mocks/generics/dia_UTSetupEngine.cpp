/*!
 * \file
 *
 * \brief      UT for Setup Engine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

#include "dia_UTSetupEngine.h"
#include <dia_Factory.h>
#include <dia_MockFactory.h>
#include <dia_trace.h>
#include <dia_MessageBufferUDS.h>

namespace dia {

namespace engine {

//-----------------------------------------------------------------------------

dia_UTSetupEngine::dia_UTSetupEngine()
{
}

//-----------------------------------------------------------------------------

dia_UTSetupEngine::~dia_UTSetupEngine()
{
   if( nullptr != m_pMsg )
   {
      delete m_pMsg;
      m_pMsg = nullptr;
   }
}

//-----------------------------------------------------------------------------

void dia_UTSetupEngine::SetupEngine( std::shared_ptr<engine::ServiceHandlerUDS> serviceHandler )
{
   DIA_TR_SCOPE();

   mVecArgs.clear();
   mpFactory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();
   ASSERT_NE( nullptr, mpFactory );

   mpFactory->loadNRCMappings( mCommonNRCMapping.m_CommonNRCMapping );

   mpConfigManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, mpConfigManager );

   mpServiceHandler = serviceHandler;
   ASSERT_NE( nullptr, mpFactory );
   mpServiceHandler->setFactory( mpFactory );
}

void dia_UTSetupEngine::TearDownEngine()
{
   DIA_TR_SCOPE();
   props::releaseInstanceOfPropertyManager();      //delete mpSetupConfigManager;
   ukernel::releaseInstanceOfFactory();

   mpServiceHandler = nullptr;
}


void dia_UTSetupEngine::checkForNegativeResponse( uint8_t sid, uint8_t nrc )
{
   uint8_t* pResult = m_pMsg->u8GetBuffer();

   ASSERT_EQ( 3U, m_pMsg->u32GetDataLength() );
   ASSERT_EQ( 0x7F, pResult[0] );
   ASSERT_EQ( sid, pResult[1] );
   ASSERT_EQ( nrc, pResult[2] );
}

engine::MessageBufferUDS* dia_UTSetupEngine::setMsg( std::vector<uint8_t> const& data )
{
   delete m_pMsg;
   m_pMsg = new engine::MessageBufferUDS( data.data(), (uint16_t) data.size(), 0 );
   mpServiceHandler->setMsgBuffer( m_pMsg );

   return m_pMsg;
}

bool dia_UTSetupEngine::checkUdsResult( std::vector<uint8_t> const& udsExpect )
{
   std::vector<uint8_t> udsActual;
   uint32_t             numBytes { m_pMsg->u32GetDataLength() };
   uint8_t*             dataStart { m_pMsg->u8GetBuffer() };

   for( uint32_t i = 0; i < numBytes; ++i )
   {
      udsActual.push_back( dataStart[i] );
   }
   bool compResult { checkUdsVectors( udsExpect, udsActual ) };

   EXPECT_TRUE( compResult );

   return compResult;
}

bool dia_UTSetupEngine::checkUdsVectors( std::vector<uint8_t> const& udsExpect, std::vector<uint8_t>& udsActual )
{
   bool ok = true;

   printf( "     Expect Actual\n" );
   printf( "size %4u %4u", (uint32_t) udsExpect.size(), (uint32_t) udsActual.size() );

   if( udsExpect.size() != udsActual.size() )
   {
      ok = false;
      printf( "   !!!" );
   }
   printf( "\n" );

   size_t numBytes = udsExpect.size() > udsActual.size() ?  udsExpect.size() : udsActual.size();

   for( size_t i = 0; i < numBytes; ++i )
   {
      if( udsExpect.size() > i && udsActual.size() > i )
      {
         printf( "[%3u]   %02x    %02x", (uint32_t) i, udsExpect[i], udsActual[i] );

         if( udsExpect[i] != udsActual[i] )
         {
            printf( "   !!!" );
            ok = false;
         }
      }
      else if( udsExpect.size() > i )
      {
         ok = false;
         printf( "[%3u]   %02x    nil", (uint32_t) i, udsExpect[i] );
      }
      else
      {
         ok = false;
         printf( "[%3u]   nil  %02x", (uint32_t) i, udsActual[i] );
      }
      printf( "\n" );
   }

   return ok;
}

} // namespace engine

} // namespace dia
