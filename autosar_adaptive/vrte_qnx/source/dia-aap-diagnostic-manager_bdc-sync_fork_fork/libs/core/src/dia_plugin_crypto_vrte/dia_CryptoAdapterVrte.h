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
#ifndef DIA_PLUGIN_CRYPTO_VRTE_CRYPTO_ADAPTER_VRTE_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_VRTE_CRYPTO_ADAPTER_VRTE_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ICryptoAdapter.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace cryptoVrte {

class CryptoAdapterVrte
   : public crypto::ICryptoAdapter
{
public:
   CryptoAdapterVrte( std::string const f_adapterName );

   virtual ~CryptoAdapterVrte() noexcept;

   tDiaResult initialize() override;

   UID createSecureConnection( int /*f_fd*/ ) override
   {
      return 0U;
   }

   tDiaResult send( UID /*f_uid*/, std::vector<uint8_t> /*f_data*/ )  override
   {
      return DIA_SUCCESS;
   }

   tDiaResult receive( UID /*f_uid*/, std::vector<uint8_t>& /*f_data*/ )  override
   {
      return DIA_SUCCESS;
   }

   std::string getCryptoLibName() override;
};

} // namespace cryptoVrte

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_VRTE_CRYPTO_ADAPTER_VRTE_H_INCLUDED
