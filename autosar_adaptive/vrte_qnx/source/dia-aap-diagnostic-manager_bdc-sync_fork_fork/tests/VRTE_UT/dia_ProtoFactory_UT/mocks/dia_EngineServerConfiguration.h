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
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_ENGINE_SERVER_CONFIGURATION_H_INCLUDED
