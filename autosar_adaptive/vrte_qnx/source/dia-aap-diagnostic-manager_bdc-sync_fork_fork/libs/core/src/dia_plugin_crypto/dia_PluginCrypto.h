/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_CRYPTO_PLUGIN_CRYPTO_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_PLUGIN_CRYPTO_H_INCLUDED

// project headers
#include <dia_Plugin.h>
#include <dia_CryptoManager.h>

// 3rd library headers

// C++ standard library headers
#include <memory>


namespace dia {

namespace crypto {

class PluginCrypto
   : public ukernel::Plugin
{
public:
   PluginCrypto( std::string const f_name );

   ~PluginCrypto() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   //! Initialize all singletons for this plugin
   tDiaResult install() override;

   //! Free all singletons for this plugin
   tDiaResult deinstall() override;

private:
   CryptoManager* m_cryptoMgr_p { nullptr };
};

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_PLUGIN_CRYPTO_H_INCLUDED
