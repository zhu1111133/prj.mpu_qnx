/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_ENGINE_CLIENT_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_ENGINE_CLIENT_CONFIGURATION_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_EngineClientConfiguration.h>


namespace dia {

namespace engine {

class MockEngineClientConfiguration
   : public EngineClientConfiguration
{
public:
   //! class constructor
   MockEngineClientConfiguration( std::string const& f_Name, dia_enProtocol f_Protocol = DIA_EN_PROTOCOL_UDS )
      : EngineClientConfiguration( f_Name, f_Protocol )
   {
   }

   //! class destructor
   ~MockEngineClientConfiguration() override
   {
   }

   // MOCK_METHOD0(loadConfiguration, tDiaResult());
   // MOCK_CONST_METHOD1(validateProtocol, tDiaResult(const MessageBuffer& request));
   // MOCK_CONST_METHOD1(validateRequest, tDiaResult(const MessageBuffer& request));
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_MOCK_ENGINE_CLIENT_CONFIGURATION_H_INCLUDED
