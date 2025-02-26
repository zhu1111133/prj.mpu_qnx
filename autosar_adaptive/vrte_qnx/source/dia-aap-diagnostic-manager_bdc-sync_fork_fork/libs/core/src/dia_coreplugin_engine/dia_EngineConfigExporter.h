/*!
 * \file
 *
 * \brief      Write engine-confige to fs
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef INCLUDED_DIA_ENGINE_CONFIG_EXPORTER
#define INCLUDED_DIA_ENGINE_CONFIG_EXPORTER
#include <string>

namespace dia {

namespace ukernel { class File; }
namespace engine {

class EngineServerConfiguration;
class ServiceAccessInfo;

class EngineConfigExporter
{
public:
   tDiaResult exportServices( engine::EngineServerConfiguration const& config, dia::ukernel::File& dstFile );
   tDiaResult exportSubfunctions( engine::EngineServerConfiguration const& config, dia::ukernel::File& dstFile );

private:
   void convertAccessItem( engine::ServiceAccessInfo const& accessInfo, std::string& res );
};

} // namespace engine

} // namespace dia

#endif // INCLUDED_DIA_ENGINE_CONFIG_EXPORTER
