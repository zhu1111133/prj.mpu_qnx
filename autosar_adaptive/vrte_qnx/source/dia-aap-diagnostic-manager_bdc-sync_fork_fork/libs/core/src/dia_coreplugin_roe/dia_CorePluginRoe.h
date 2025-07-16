/*!
 * \file       dia_CorePluginRoe.h
 *
 * \brief      Core Plugin: Response On Event (ROE)
 *
 * \details    Core Plugin: Response On Event (ROE)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ROE_DIA_COREPLUGIN_ROE_H_INCLUDED
#define DIA_COREPLUGIN_ROE_DIA_COREPLUGIN_ROE_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ConfigurationManager.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace roe {

class ResponseOnEventManager;

class CorePluginRoe
   : public ukernel::Plugin
{
public:
   CorePluginRoe( std::string const f_name );

   CorePluginRoe( CorePluginRoe const& ) = delete;

   CorePluginRoe( CorePluginRoe&& ) = delete;

   CorePluginRoe& operator=( CorePluginRoe const& ) = delete;
   CorePluginRoe& operator=( CorePluginRoe&& )      = delete;

   ~CorePluginRoe() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override;

private:
   static bool isROEServiceConfigured();
   tDiaResult loadROEConfiguration() const;
   tDiaResult updateROEConfiguration( ukernel::ConfigurationItem const& f_configItem ) const;

   bool                                    m_isROEConfigured;
   std::shared_ptr<ResponseOnEventManager> m_manager_sp { nullptr }; //!< cached pointer to the ROE manager singleton
};

} // namespace roe

} // namespace dia

#endif // DIA_COREPLUGIN_ROE_DIA_COREPLUGIN_ROE_H_INCLUDED
