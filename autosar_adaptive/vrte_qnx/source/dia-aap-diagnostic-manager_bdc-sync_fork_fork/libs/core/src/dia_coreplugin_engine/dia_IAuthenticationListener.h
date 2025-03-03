/*!
 * \file
 *
 * \brief      Definition of the listener interface to authentication interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_PLUGIN_ENGINE_INTERFACE_AUTHENTICATION_LISTENER__
#define __INCLUDED_DIA_PLUGIN_ENGINE_INTERFACE_AUTHENTICATION_LISTENER__

#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_AUTHENTICATION_LISTENER = 0x872db315;  // {6E3163B2-3204-4994-B29B-5D52A74CD718}

/// @brief IAuthenticationListener class
/// @version IAuthenticationListener_MAJOR_1
/// @version IAuthenticationListener_MINOR_0
class IAuthenticationListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_AUTHENTICATION_LISTENER )

public:
   //! triggered when the result of verify certificate unidirectional was successful
   virtual void onVerificationCertificateUnidirectionalOk( std::vector<uint8_t> challenge, std::vector<uint8_t> publicKey ) = 0;

   //! triggered when the result of verify certificate unidirectional failed
   virtual void onVerificationCertificateUnidirectionalFailed( tDiaResult errorCode ) = 0;

   //! triggered when the result of verify certificate bidirectional was successful
   virtual void onVerificationCertificateBidirectionalOk( std::vector<uint8_t> challenge, std::vector<uint8_t> certificate, std::vector<uint8_t> proofOfOwnership, std::vector<uint8_t> publicKey ) = 0;

   //! triggered when the result of verify certificate bidirectional failed
   virtual void onVerificationCertificateBidirectionalFailed( tDiaResult errorCode ) = 0;

   //! triggered when the result of proof of ownership was successful
   virtual void onVerificationProofOfOwnershipOk( std::vector<uint8_t> sessionKey ) = 0;

   //! triggered when the result of proof of ownership failed
   virtual void onVerificationProofOfOwnershipFailed( tDiaResult errorCode ) = 0;

protected:
   //! virtual base class destructor
   ~IAuthenticationListener() override
   {
   }
};

/**
 *
 *  \class IAuthenticationListenerImpl
 *
 */

class IAuthenticationListenerImpl
   : public IAuthenticationListener
{
public:

   //! triggered when the result of verify certificate unidirectional was successful
   void onVerificationCertificateUnidirectionalOk( std::vector<uint8_t> /*challenge*/, std::vector<uint8_t> /*publicKey*/ ) override
   {
   }

   //! triggered when the result of verify certificate unidirectional failed
   void onVerificationCertificateUnidirectionalFailed( tDiaResult /*errorCode*/ ) override
   {
   }

   //! triggered when the result of verify certificate bidirectional was successful
   void onVerificationCertificateBidirectionalOk( std::vector<uint8_t> /*challenge*/, std::vector<uint8_t> /*certificate*/, std::vector<uint8_t> /*proofOfOwnership*/, std::vector<uint8_t> /*publicKey*/ ) override
   {
   }

   //! triggered when the result of verify certificate bidirectional failed
   void onVerificationCertificateBidirectionalFailed( tDiaResult /*errorCode*/ ) override
   {
   }

   //! triggered when the result of proof of ownership was successful
   void onVerificationProofOfOwnershipOk( std::vector<uint8_t> /*sessionKey*/ ) override
   {
   }

   //! triggered when the result of proof of ownership failed
   void onVerificationProofOfOwnershipFailed( tDiaResult /*errorCode*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IAuthenticationListenerImpl() override
   {
   }
};


/**
 *
 *  \class IAuthenticationNotifier
 *
 */
class IAuthenticationNotifier
   : public IAuthenticationListener,
     public ukernel::Notifier<IAuthenticationListener>
{
public:

   DIA_M_ADD_NOTIFIER_TWO_ARG( onVerificationCertificateUnidirectionalOk, std::vector<uint8_t>, std::vector<uint8_t> );
   DIA_M_ADD_NOTIFIER_ONE_ARG( onVerificationCertificateUnidirectionalFailed, tDiaResult );
   DIA_M_ADD_NOTIFIER_FOUR_ARG( onVerificationCertificateBidirectionalOk, std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t> );
   DIA_M_ADD_NOTIFIER_ONE_ARG( onVerificationCertificateBidirectionalFailed, tDiaResult );
   DIA_M_ADD_NOTIFIER_ONE_ARG( onVerificationProofOfOwnershipOk, std::vector<uint8_t> );
   DIA_M_ADD_NOTIFIER_ONE_ARG( onVerificationProofOfOwnershipFailed, tDiaResult );
};

} // namespace engine

} // namespace dia


#endif /* __INCLUDED_DIA_PLUGIN_ENGINE_INTERFACE_AUTHENTICATION_LISTENER__ */
