/*!
 * \file
 *
 * \brief      Authentication Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_PLUGIN_ENGINE_IAUTHENTICATION__
#define __INCLUDED_DIA_PLUGIN_ENGINE_IAUTHENTICATION__

#include <dia_core.h>

#include <vector>
#include <stdint.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_AUTHENTICATION = 0x5f619568; // {2551A27D-B0A0-43C4-ABB4-41BADEBCF823}

class IAuthentication
{
public:
   DIA_DECL_INTERFACE_IID( IID_AUTHENTICATION ) IAuthentication() = default;

   virtual ~IAuthentication()
   {
   };

   //! verify certificate unidirectional
   virtual tDiaResult verifyCertificateUnidirectional( uint8_t commConfig, std::vector<uint8_t> clientCertificate, std::vector<uint8_t> clientChallenge ) = 0;

   //! verify certificate bidirectional
   virtual tDiaResult verifyCertificateBidirectional( uint8_t commConfig, std::vector<uint8_t> clientCertificate, std::vector<uint8_t> clientChallenge ) = 0;

   // verify Ownership
   virtual tDiaResult verifyOwnership( std::vector<uint8_t> clientPOWN, std::vector<uint8_t> clientPublicKey ) = 0;

   // transmit certificate data
   virtual tDiaResult transmitCertificate( std::vector<uint8_t> certificateData ) = 0;
};

} // namespace engine

} // namespace dia

#endif // include protection __INCLUDED_DIA_PLUGIN_ENGINE_IAUTHENTICATION__
