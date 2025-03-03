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
// project headers
#include <dia_CryptoManager.h>
#include <dia_CryptoAdapterVrte.h>
#include <dia_PluginCryptoVrte.h>


#include <dia_CryptoTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace cryptoVrte {

constexpr char ADAPTER_NAME[] = "CryptoAdapterVrte";

// ------------------------------------------------------------------------------------------------

PluginCryptoVrte::PluginCryptoVrte( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
}

// ------------------------------------------------------------------------------------------------

PluginCryptoVrte::~PluginCryptoVrte()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCryptoVrte::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCryptoVrte::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCryptoVrte::install()
{
   DIA_TR_SCOPE();
   tDiaResult returnCode { DIA_E_INVALID_POINTER };

   auto                   cryptoAdapter_up { std::make_unique<CryptoAdapterVrte>( ADAPTER_NAME ) };
   crypto::CryptoManager* cryptoMgr_p { crypto::getInstanceOfCryptoManager() };

   if( nullptr != cryptoMgr_p )
   {
      returnCode = cryptoMgr_p->setAdapter( std::move( cryptoAdapter_up ) );
   }

   return returnCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginCryptoVrte::deinstall()
{
   DIA_TR_SCOPE();
   tDiaResult returnCode { DIA_E_INVALID_POINTER };

   crypto::CryptoManager* cryptoMgr_p { crypto::getInstanceOfCryptoManager() };

   if( nullptr != cryptoMgr_p )
   {
      returnCode = cryptoMgr_p->removeAdapter( ADAPTER_NAME );
   }

   return returnCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace cryptoVrte

} // namespace dia
