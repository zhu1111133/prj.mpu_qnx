/*!
 * \file
 *
 * \brief      Crypto VRTE plugin
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_vrte
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_CRYPTO_VRTE_PLUGIN_CRYPTO_VRTE_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_VRTE_PLUGIN_CRYPTO_VRTE_H_INCLUDED

// project headers
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers
#include <memory>


namespace dia {

namespace cryptoVrte {

class PluginCryptoVrte
   : public ukernel::Plugin
{
public:
   PluginCryptoVrte( std::string const f_name );

   ~PluginCryptoVrte() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   //! Initialize all singletons for this plugin
   tDiaResult install() override;

   //! Free all singletons for this plugin
   tDiaResult deinstall() override;
};

} // namespace cryptoVrte

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_VRTE_PLUGIN_CRYPTO_VRTE_H_INCLUDED
