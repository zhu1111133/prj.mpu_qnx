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
#ifndef DIA_PLUGIN_CRYPTO_CRYPTO_MANAGER_H_INCLUDED
#define DIA_PLUGIN_CRYPTO_CRYPTO_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Singleton.h>
#include <dia_ICryptoAdapter.h>

// 3rd library headers

// C++ standard library headers
#include <map>
#include <memory> // for shared pointer


namespace dia {

namespace crypto {

class CryptoManager
   : public ukernel::Singleton<CryptoManager>
{
   //! Singleton can create this Manager
   friend Singleton;

public:
   //! Assign provided adapter as crypto adapter.
   //!
   //! \retval DIA_SUCCESS -- if new adapter is set
   //! \retval DIA_E_INVALID_POINTER -- if a nullptr is provided
   tDiaResult setAdapter( std::unique_ptr<ICryptoAdapter> f_adapter_up );

   //! \retval DIA_SUCCESS           -- Adapter successfully removed
   //! \retval DIA_FAILED            -- Currently active adapter has a different UID
   //! \retval DIA_E_INVALID_POINTER -- No adapter active
   tDiaResult removeAdapter( std::string const f_adapterName );
   tDiaResult removeAdapter( UID const f_uid );

   std::shared_ptr<CertificateInfo const> const getCertificateInfo( UID const f_ctxtId, UID const f_certId ) const;

   //!
   UID createSecureConnection( int f_fd );
   tDiaResult send( UID f_uid, std::vector<uint8_t> f_data );
   tDiaResult receive( UID f_uid, std::vector<uint8_t>& f_data );

private:
   tDiaResult readConfig();

   //! Create new CryptoContext and add to repo (we support several ctxts)
   //!
   //! \param[in] f_name         -- Unique name of this context
   //! \param[in] f_protocolType -- Protocol type
   //! \param[in] f_version      -- Version of the protocol
   //! \param[in] f_minVersion   -- Minimum version of the protocol
   //!
   //! \retval UID -- UID of the created context or 0 if no adapter is set
   UID createNewCtxt( std::string const f_name, Protocol const f_protocolType = Protocol::TLS, Version const f_version = Version::VERSION_1_3, Version const f_minVersion = Version::VERSION_1_2 );

protected:
   CryptoManager();

   virtual ~CryptoManager();

private:
   tDiaResult setupSingleton() override;
   tDiaResult tearDownSingleton() override;

   std::unique_ptr<ICryptoAdapter>               m_cryptoAdapter_up { nullptr }; //!< Crypto adapter which shall be used for crypto handling
   std::map<UID, std::unique_ptr<CryptoContext>> m_ctxtRepo;                     //!< Repository for the created contexts
};

CryptoManager* getInstanceOfCryptoManager();
void releaseInstanceOfCryptoManager();

using t_GetInstanceOfCryptoManagerFP     = CryptoManager * ( * ) ();
using t_ReleaseInstanceOfCryptoManagerFP = void ( * ) ();

extern t_GetInstanceOfCryptoManagerFP     g_getInstanceOfCryptoManagerFP;
extern t_ReleaseInstanceOfCryptoManagerFP g_releaseInstanceOfCryptoManagerFP;

void setCryptoManagerFunctionPointers(
   t_GetInstanceOfCryptoManagerFP     getInstanceOfCryptoManager,
   t_ReleaseInstanceOfCryptoManagerFP releaseInstanceOfCryptoManager
   );

} // namespace crypto

} // namespace dia

#endif // DIA_PLUGIN_CRYPTO_CRYPTO_MANAGER_H_INCLUDED
