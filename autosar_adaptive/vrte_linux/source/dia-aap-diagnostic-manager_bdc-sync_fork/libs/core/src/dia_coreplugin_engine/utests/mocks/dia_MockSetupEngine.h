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
#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SETUP_ENGINE_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SETUP_ENGINE_H_INCLUDED

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.
#include "dia_ServiceHandlerUDS.h"
#include <dia_MessageBufferUDS.h>
#include <dia_MockPropertyManager.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockFactory.h>
#include <dia_MockSession.h>

using namespace ::testing;

namespace dia {

namespace engine {

class MessageBufferUDS;

class MockSetupEngine
{
public:
   MockSetupEngine();

   virtual ~MockSetupEngine();

   virtual void setupEngine( std::shared_ptr<engine::ServiceHandlerUDS> f_ServiceHandler );
   virtual void tearDownEngine();

   void checkForNegativeResponse( uint8_t f_Sid, uint8_t f_Nrc );

   engine::MessageBufferUDS* setMsg( std::vector<uint8_t> const& f_Data );

   bool checkUdsResult( std::vector<uint8_t> const& f_UdsExpect );

public:
   ukernel::CommonNRCMapping                  m_CommonNRCMapping;
   props::MockPropertyManager*                m_ConfigManager { nullptr };
   ukernel::MockFactory*                      m_Factory { nullptr };
   engine::MessageBufferUDS*                  m_Msg { nullptr };
   std::shared_ptr<engine::ServiceHandlerUDS> m_ServiceHandler { nullptr };
   std::vector<tArgsType>                     m_VecArgs;
};

} // namespace engine

} // namespace dia


#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCKS_DIA_MOCK_SETUP_ENGINE_H_INCLUDED
