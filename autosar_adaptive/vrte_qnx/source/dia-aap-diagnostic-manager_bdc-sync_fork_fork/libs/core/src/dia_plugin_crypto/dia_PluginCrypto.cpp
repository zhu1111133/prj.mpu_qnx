/*!
 * \file
 *
 * \brief      Crypto plugin
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PluginCrypto.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

// ------------------------------------------------------------------------------------------------

PluginCrypto::PluginCrypto( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
}

// ------------------------------------------------------------------------------------------------

PluginCrypto::~PluginCrypto()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCrypto::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCrypto::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCrypto::install()
{
   DIA_TR_SCOPE();
   m_cryptoMgr_p = getInstanceOfCryptoManager();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCrypto::deinstall()
{
   DIA_TR_SCOPE();
   m_cryptoMgr_p = nullptr;
   releaseInstanceOfCryptoManager();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace crypto

} // namespace dia
