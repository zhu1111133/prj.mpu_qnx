/*!
 * \file
 *
 * \brief      Crypto Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_MOCK
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_CONTEXT_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_CONTEXT_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers
#include <string>


namespace dia {

namespace crypto {

class MockCryptoContext
   : public ICryptoContext
{
   MockCryptoContext( std::string const f_adapterName );

   virtual ~MockCryptoContext();

   tDiaResult initialize() override
   {
      return DIA_SUCCESS;
   }
};

} // namespace crypto

} // namespace dia
#endif // DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_CONTEXT_H_INCLUDED
