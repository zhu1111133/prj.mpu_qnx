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
// project headers
#include <dia_core.h>
#include <dia_HashCalculator.h>
#include <dia_CryptoManager.h>
#include <dia_CryptoTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace crypto {

t_GetInstanceOfCryptoManagerFP     g_getInstanceOfCryptoManagerFP { CryptoManager::getInstance };
t_ReleaseInstanceOfCryptoManagerFP g_releaseInstanceOfCryptoManagerFP { CryptoManager::deleteInstance };

// ------------------------------------------------------------------------------------------------


void setCryptoManagerFunctionPointers(
   t_GetInstanceOfCryptoManagerFP     getInstanceOfCryptoManager,
   t_ReleaseInstanceOfCryptoManagerFP releaseInstanceOfCryptoManager
   )
{
   g_getInstanceOfCryptoManagerFP     = getInstanceOfCryptoManager;
   g_releaseInstanceOfCryptoManagerFP = releaseInstanceOfCryptoManager;
}

// ------------------------------------------------------------------------------------------------

CryptoManager* getInstanceOfCryptoManager()
{
   return g_getInstanceOfCryptoManagerFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfCryptoManager()
{
   g_releaseInstanceOfCryptoManagerFP();
}

// ------------------------------------------------------------------------------------------------

CryptoManager::CryptoManager()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

CryptoManager::~CryptoManager()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::setupSingleton()
{
   DIA_TR_SCOPE();

   readConfig();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::tearDownSingleton()
{
   DIA_TR_SCOPE();

   m_cryptoAdapter_up = nullptr;
   m_ctxtRepo.clear();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::readConfig()
{
   DIA_TR_SCOPE();

   // parse config tree --> create CTXT
   // id = createNewCtxt(...)
   DIA_TR_WRN( "Values are not yet read from config" );

   std::string ctxtName { "Context1" };
   Protocol    protocolType { Protocol::TLS };
   Version     version { Version::VERSION_1_3 };
   Version     minVersion { Version::VERSION_1_2 };

   // return code handling
   createNewCtxt( ctxtName, protocolType, version, minVersion );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::setAdapter( std::unique_ptr<ICryptoAdapter> f_adapter_up )
{
   DIA_TR_SCOPE();

   if( nullptr == f_adapter_up )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( nullptr != m_cryptoAdapter_up )
   {
      DIA_TR_INF( "Replacing existing adapter >>%s<< with >>%s<<", m_cryptoAdapter_up->getName(), f_adapter_up->getName() );
   }
   m_cryptoAdapter_up = std::move( f_adapter_up );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::removeAdapter( std::string const f_adapterName )
{
   DIA_TR_SCOPE();

   return removeAdapter( ukernel::getHashCodeFromString( f_adapterName ) );
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::removeAdapter( UID const f_uid )
{
   DIA_TR_SCOPE();

   if( nullptr == m_cryptoAdapter_up )
   {
      DIA_TR_MIN( "CryptoAdapter is a nullptr, cannot be removed." );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "Trying to remove adapter with UID == %u", f_uid );

   if( m_cryptoAdapter_up->getUid() == f_uid )
   {
      DIA_TR_INF( "UIDs match, remove adapter." );
      // delete old adapter
      m_cryptoAdapter_up.reset();
      m_cryptoAdapter_up = nullptr;
      retCode            = DIA_SUCCESS;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

UID CryptoManager::createNewCtxt( std::string const f_name, Protocol const f_protocolType, Version const f_version, Version const f_minVersion )
{
   DIA_TR_SCOPE();

   auto newContext { std::make_unique<CryptoContext>( f_name, f_protocolType, f_version, f_minVersion ) };
   auto ctxtId { newContext->getUid() };

   m_ctxtRepo[ctxtId] = std::move( newContext );

   return ctxtId;
}

// ------------------------------------------------------------------------------------------------

UID CryptoManager::createSecureConnection( int f_fd )
{
   if( nullptr == m_cryptoAdapter_up )
   {
      DIA_TR_WRN( "m_cryptoAdapter_up is a nullptr" );

      return 0U;
   }

   return m_cryptoAdapter_up->createSecureConnection( f_fd );
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::send( UID f_uid, std::vector<uint8_t> f_data )
{
   if( nullptr == m_cryptoAdapter_up )
   {
      DIA_TR_WRN( "m_cryptoAdapter_up is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   return m_cryptoAdapter_up->send( f_uid, f_data );
}

// ------------------------------------------------------------------------------------------------

tDiaResult CryptoManager::receive( UID f_uid, std::vector<uint8_t>& f_data )
{
   if( nullptr == m_cryptoAdapter_up )
   {
      DIA_TR_WRN( "m_cryptoAdapter_up is a nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   return m_cryptoAdapter_up->receive( f_uid, f_data );
}

// ------------------------------------------------------------------------------------------------


std::shared_ptr<CertificateInfo const> const CryptoManager::getCertificateInfo( UID const f_ctxtId, UID const f_certId ) const
{
   DIA_TR_SCOPE();
   auto const pos { m_ctxtRepo.find( f_ctxtId ) };

   if( pos != m_ctxtRepo.end() )
   {
      DIA_TR_INF( "Found Context with UID = 0x%x", f_ctxtId );

      // no nullptr check needed since our repo will never contain a nullptr
      return pos->second->getCertificateInfo( f_certId );
   }

   DIA_TR_WRN( "No Context with UID = 0x%x available.", f_ctxtId );

   return nullptr;
}

} // namespace crypto

} // namespace dia
