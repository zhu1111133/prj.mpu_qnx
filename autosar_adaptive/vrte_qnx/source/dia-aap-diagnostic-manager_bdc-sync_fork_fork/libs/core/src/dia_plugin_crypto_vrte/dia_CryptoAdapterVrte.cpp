/*!
 * \file
 *
 * \brief      Crypto Adapter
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
#include <dia_CryptoAdapterVrte.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace cryptoVrte {

CryptoAdapterVrte::CryptoAdapterVrte( std::string const f_adapterName )
   : crypto::ICryptoAdapter( f_adapterName )
{
   // WOLFSSL_CTX* ctx;
   // WOLFSSL*     ssl;
}

// ------------------------------------------------------------------------------------------------

CryptoAdapterVrte::~CryptoAdapterVrte() noexcept
{
}

// ------------------------------------------------------------------------------------------------

std::string CryptoAdapterVrte::getCryptoLibName()
{
   DIA_TR_SCOPE();

   return "VRTE";
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoAdapterVrte::initialize()
{
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace cryptoVrte

} // namespace dia
