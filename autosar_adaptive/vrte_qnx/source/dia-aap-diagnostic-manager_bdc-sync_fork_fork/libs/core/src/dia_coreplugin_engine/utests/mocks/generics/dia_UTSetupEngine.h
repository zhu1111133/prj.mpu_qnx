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
 * \copyright  (c) 2015-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.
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

class dia_UTSetupEngine
{
public:
   dia_UTSetupEngine();

   virtual ~dia_UTSetupEngine();


   virtual void SetupEngine( std::shared_ptr<engine::ServiceHandlerUDS> serviceHandler );
   virtual void TearDownEngine();

   void checkForNegativeResponse( uint8_t sid, uint8_t nrc );

   engine::MessageBufferUDS* setMsg( std::vector<uint8_t> const& data );

   bool checkUdsResult( std::vector<uint8_t> const& udsExpect );
   bool checkUdsVectors( std::vector<uint8_t> const& udsExpect, std::vector<uint8_t>& udsActual );

public:
   ukernel::CommonNRCMapping                  mCommonNRCMapping;
   props::MockPropertyManager*                mpConfigManager { nullptr };
   ukernel::MockFactory*                      mpFactory { nullptr };
   engine::MessageBufferUDS*                  m_pMsg { nullptr };
   std::shared_ptr<engine::ServiceHandlerUDS> mpServiceHandler { nullptr };
   std::vector<tArgsType>                     mVecArgs;
};

} // namespace engine

} // namespace dia
