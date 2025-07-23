//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_AUTHENTICATIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_AUTHENTICATIONIMPL_H_


#include <ara/diag/authentication.h>
#include <ara/diag/internal/AraUdsServiceHandler.h>


namespace ara {

namespace diag {

class Authentication::Impl
   : public internal::AraUdsServiceHandler
{
public:

   Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, Authentication* f_interfaceObj );

   ~Impl() override = default;

protected:

   void implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ) override;
   void implOffer() override;
   void implStopOffer() override;

   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
                                                                                          ara::core::Span<const uint8_t>                               f_requestData,
                                                                                          const ara::diag::MetaInfo&                                   f_metaInfo,
                                                                                          ara::diag::CancellationHandler                               f_cancellationHandler ) override;

private:

   Impl() = delete;                         // delete default constructor

   Impl( const Impl& ) = delete;            // delete copy constructor

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // delete copy assignment operator
   Impl& operator=( Impl&& )      = delete; // delete move assignment operator


   //! @brief Processes the future received from the application after execution of verifyCertificateUnidirectional
   //! @param[in] f_authentificationOutputFuture future of a tuple containing challengeServer and ephemeralPublicKeyServer
   //! @returns Either a positive or negative service response

   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onVerifyCertificateUnidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>, ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture );


   //! @brief Processes the future received from the application after execution of VerifyCertificateBidirectional
   //! @param[in] f_authentificationOutputFuture future of a tuple containing challengeServer, certificateServer, proofOfOwnershipServer and ephemeralPublicKeyServer
   //! @returns Either a positive or negative service response

   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onVerifyCertificateBidirectionalResultReady( ara::core::Future<std::tuple<ara::core::Span<ara::core::Byte>,
                                                                                                                                                              ara::core::Span<ara::core::Byte>,
                                                                                                                                                              ara::core::Span<ara::core::Byte>,
                                                                                                                                                              ara::core::Span<ara::core::Byte>>> f_authentificationOutputFuture );


   //! @brief Deserializes and validates the received request with VerifyCertificateUnidirectional sub-function and calls the VerifyCertificateUnidirectional API.
   //! @returns UDS service response
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> validateAndCallVerifyCertificateUnidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                             const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                             ara::diag::CancellationHandler f_cancellationHandler ) const;


   //! @brief Deserializes and validates the received request with VerifyCertificateBidirectional sub-function and calls the VerifyCertificateBidirectional API.
   //! @returns UDS service response
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> validateAndCallVerifyCertificateBidirectional( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                            const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                            ara::diag::CancellationHandler f_cancellationHandler )  const;


   //! @brief Deserializes and validates the received request with VerifyOwnership sub-function and calls the VerifyOwnership API.
   //! @returns UDS service response
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> validateAndCallVerifyOwnership( ara::core::Span<const uint8_t> f_requestData,
                                                                                                             const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                             ara::diag::CancellationHandler f_cancellationHandler ) const;


   //! @brief Deserializes and validates the received request with TransmitCertificate sub-function and calls the TransmitCertificate API.
   //! @returns UDS service response
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> validateAndCallTransmitCertificate( ara::core::Span<const uint8_t> f_requestData,
                                                                                                                 const ara::diag::MetaInfo&     f_metaInfo,
                                                                                                                 ara::diag::CancellationHandler f_cancellationHandler ) const;

   //! @brief Creates service response with a given error code
   //! @returns future of a service Response
   static ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> createServiceResponseWithErrorCode( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode f_error );


   //! @brief Checks if the error code received from the application matches one of the internal error codes
   //! @returns Internal error code
   static bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode getErrorCode( ara::core::ErrorCode f_error );

   Authentication* m_interfaceObj;

   std::shared_ptr<IUdsServiceSkeleton> m_authenticationSkeleton;
};

} // namespace diag

} // namespace ara

#endif
