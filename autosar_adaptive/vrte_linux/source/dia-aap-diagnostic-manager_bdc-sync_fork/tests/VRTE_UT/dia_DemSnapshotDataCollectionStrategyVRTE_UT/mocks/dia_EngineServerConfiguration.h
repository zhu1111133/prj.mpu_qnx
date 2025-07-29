/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED

#include <dia_EngineConfiguration.h>
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace ukernel { class ConfigurationItem; }
namespace engine {

class EngineServerConfiguration
   : public EngineConfiguration
{
public:
   EngineServerConfiguration()
   {
   }

   virtual ~EngineServerConfiguration()
   {
   }

   MOCK_CONST_METHOD0( getSubFunctionConfiguration, std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> const& () );
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED
