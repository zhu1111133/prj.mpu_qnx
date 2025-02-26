/*!
 * \file
 *
 * \brief      Crypto Adapter
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_CRYPTO_CRYPTO_ADAPTER_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_CRYPTO_ADAPTER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_File.h>
#include <dia_CryptoContext.h>
#include <dia_CryptoTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

class ICryptoAdapter
   : public ukernel::ObjectWithUID
{
public:
   //! Constructor
   //! \param[in] f_adapterName -- Unique name of this adapter
   ICryptoAdapter( std::string const f_adapterName )
      : ukernel::Object(),
        ObjectWithUID( f_adapterName )
   {
   }

   virtual ~ICryptoAdapter() noexcept
   {
   }

   virtual tDiaResult initialize()                                       = 0;
   virtual UID createSecureConnection( int f_fd )                        = 0;
   virtual tDiaResult send( UID f_uid, std::vector<uint8_t> f_data )     = 0;
   virtual tDiaResult receive( UID f_uid, std::vector<uint8_t>& f_data ) = 0;

   // Load server certificates for specific CTXT
   virtual std::string getCryptoLibName() = 0;
};

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_CRYPTO_ADAPTER_H_INCLUDED
