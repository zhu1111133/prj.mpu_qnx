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
#ifndef DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_ADAPTER_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_ADAPTER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_File.h>
#include <dia_ICryptoAdapter.h>
#include <dia_CryptoTypes.h>
#include <dia_CryptoContext.h>

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers
#include <string>

namespace dia {

namespace crypto {

class MockCryptoAdapter
   : public ICryptoAdapter
{
public:
   MockCryptoAdapter( std::string const f_adapterName );

   virtual ~MockCryptoAdapter();

   MOCK_METHOD( tDiaResult, initialize, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, createSecureConnection, ( int ), ( override ) );

   MOCK_METHOD( tDiaResult, send, ( UID, std::vector<uint8_t> ), ( override ) );
   MOCK_METHOD( tDiaResult, receive, ( UID, std::vector<uint8_t>& ), ( override ) );

   MOCK_METHOD( std::string, getCryptoLibName, ( ), ( override ) );
};

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_MOCK_CRYPTO_ADAPTER_H_INCLUDED
