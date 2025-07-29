//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ECURESETREQUESTIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ECURESETREQUESTIMPL_H_INCLUDED

#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/ecu_reset_request.h>
#include <ara/diag/internal/CancelNotifier.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ecuresethandler_skeleton.h>

namespace ara {

namespace diag {

class EcuResetRequest::Impl
   : public bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::skeleton::EcuResetHandlerSkeleton
{
public:
   Impl( const ara::core::InstanceSpecifier& f_araDiagInstanceSpecifier, EcuResetRequest* f_interfaceObj );

   ~Impl() override = default;

   ara::core::Result<void> offer();
   void stopOffer();

private:
   Impl() = delete;                         // delete default constructor

   Impl( const Impl& ) = delete;            // delete copy constructor

   Impl( Impl&& ) = delete;                 // delete move constructor

   Impl& operator=( const Impl& ) = delete; // delete copy assignment operator

   Impl& operator=( Impl&& ) = delete;      // delete move assignment operator

   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> processReset(
      uint32_t                                                                              f_requestId,
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType f_requestType,
      uint8_t                                                                               f_resetType,
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType          f_metaInfo ) override;

   /// @brief utility function to create a future with error code from UdsServiceNegativeResponseCode
   /// @param f_errorCode
   /// @return future with error code
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> createFutureWithResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode f_errorCode );

   void cancelReset( const uint32_t f_requestId ) override;

   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> onResetOperationResultFutureReady( ara::core::Future<void> f_requestResetOutputFuture );

   static ResetRequestType extractResetType( std::uint8_t f_resetType );

#if 0 // Not yet supported in VRTE
   static ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onEnableRapidShutdownResultFutureReady( ara::core::Future<void> f_enableRapidShutdownOutputFuture );
#endif

   EcuResetRequest*                            m_interfaceObj_p;
   ara::diag::internal::CancelNotifier         m_cancelNotifier { 0U };
   bool                                        m_isOffered { false };
   std::mutex                                  m_cancelNotifierMutex {};
   std::mutex                                  m_processMutex {};
   ara::core::pmr::thread_safe_memory_resource m_safeMemoryResourceCancel;
   ara::core::pmr::thread_safe_memory_resource m_safeMemoryResourceProcess;
   ara::core::pmr::thread_safe_memory_resource m_safeMemoryResourceProcessContinuation;

   ara::core::pmr::polymorphic_allocator<void>                                                                               m_polymorphicAllocatorCancel;
   ara::core::pmr::polymorphic_allocator<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset> m_polymorphicAllocatorProcess;
   ara::core::pmr::polymorphic_allocator<void>                                                                               m_polymorphicAllocatorProcessContinuation;
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ECURESETREQUESTIMPL_H_INCLUDED
