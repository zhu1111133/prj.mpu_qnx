/*!
 * \file
 *
 * \brief      Interface for Security Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER__
#define __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER__

#include "dia_ISecurityLevelListener.h"

#include <dia_core.h>
#include <map>

namespace dia {

namespace security {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_SECURITY_MANAGER          = 0x703aeee6U;  // {99595e85-0652-44c4-b146-7c6a4aa8d384}
constexpr IID IID_SECURITY_MANAGER_LISTENER = 0x0ab91118U;  // {379b6a79-b66b-460c-af20-a2bd6281fd85}

/// @brief ISecurityManager class
/// @version ISecurityManager_MAJOR_1
/// @version ISecurityManager_MINOR_0
class ISecurityManager
{
   DIA_DECL_INTERFACE_IID( IID_SECURITY_MANAGER )
public:

   //! install a signal handler
   virtual tDiaResult addSecurityLevel( std::shared_ptr<SecurityLevel> f_secLevel_sp ) = 0;

   //! install a signal handler
   virtual tDiaResult removeSecurityLevel( UID f_uid ) = 0;

   //! fill the given list with pointers to all active security levels
   virtual void getActiveLevels( std::list<std::shared_ptr<SecurityLevel>>& f_activeLevels ) = 0;

   //! return the security level object for the given UID
   virtual std::shared_ptr<SecurityLevel> pGetLevel( UID f_uid ) = 0;

   //! return the signal object with the given UDS identifier
   virtual std::shared_ptr<SecurityLevel> pGetLevelUDS( uint8_t f_udsID ) = 0;

   //! return status of the given security level
   virtual SecurityLevelStatus getStatus( UID f_uid ) = 0;

   //! return the access types for this security level
   virtual tDiaResult getAccessTypes( std::vector<uint16_t>& f_accessTypes ) = 0;

   //! register a security level listener
   virtual tDiaResult addListener( std::shared_ptr<ISecurityLevelListener> f_listener_sp ) = 0;

   //! unregister a session listener
   virtual tDiaResult removeListener( std::shared_ptr<ISecurityLevelListener> f_listener_sp ) = 0;

   //! request a seed for the given security level
   virtual tDiaResult requestSeed( std::shared_ptr<SecurityLevel> f_level_sp ) = 0;

   //! check the provided key and react accordingly
   virtual tDiaResult acceptKey( std::shared_ptr<SecurityLevel> f_level_sp, std::vector<uint8_t>& f_keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

   //! provision of seed generation result
   virtual void onSeedResult( tDiaResult& f_resultCode, std::vector<uint8_t> const& f_seedValue, security::SecurityLevel const& f_secLevel ) = 0;

   //! provision of key validation result
   virtual void onKeyValidationResult( tDiaResult f_resultCode, security::SecurityLevel const& f_secLevel ) = 0;

   //! notification that the current seed key policy was cancelled
   virtual void onCancellationConfirmed( security::SecurityLevel const& f_secLevel ) = 0;

protected:
   //! virtual base class destructor
   virtual ~ISecurityManager()
   {
   }
};

} // namespace security

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_SECURITY_MANAGER__ */
