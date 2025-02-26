/*
 * AraUdsServiceHandler.h
 *
 *  Created on: 09.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ARAUDSSERVICEHANDLER_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_ARAUDSSERVICEHANDLER_H_

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/diag/cancellation_handler.h>
#include <ara/diag/internal/CancelNotifier.h>
#include <ara/diag/meta_info.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

#include <mutex>

namespace ara {

namespace diag {

namespace internal {

class AraUdsServiceHandler
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler
{
public:

   ~AraUdsServiceHandler() override
   {
   }

   AraUdsServiceHandler( const AraUdsServiceHandler& ) = delete;            // delete copy constructor

   AraUdsServiceHandler( AraUdsServiceHandler&& ) = delete;                 // delete move constructor

   AraUdsServiceHandler& operator=( const AraUdsServiceHandler& ) = delete; // delete copy assignment operator
   AraUdsServiceHandler& operator=( AraUdsServiceHandler&& )      = delete; // delete move assignment operator

   /// @brief Register the service handler at the skeletons.
   /// @param f_handler shared_ptr to the service handler itself. This is needed because \e this is only a raw pointer.
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void registerHandler( std::shared_ptr<AraUdsServiceHandler> f_handler );

   ara::core::Result<void> offer();
   void stopOffer();

   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process( std::uint32_t f_requestId, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType, ara::core::Span<const uint8_t> f_requestData, const ara::diag::MetaInfo& f_metaInfo ) final;

   //! \brief Cancel the process
   //!
   //! \details Call implCancel () to cancel the process
   void cancel( std::uint32_t request_id ) final;


protected:
   // Some convenience typedefs
   using IUdsServiceSkeleton               = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton;
   using AbstractUdsServiceSkeletonFactory = bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory;

   AraUdsServiceHandler( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier );

   /// @brief Register the service handler at the skeletons.
   ///
   /// The subclasses shall register themselves at the skeletons here.
   /// @param f_handler shared_ptr to the service handler itself.
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual void implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler ) = 0;
   virtual void implOffer()                                                                                                 = 0;
   virtual void implStopOffer()                                                                                             = 0;

   /// \brief Implement the processing of the particular diagnostic service.
   ///
   /// The subclass should implement the logic to process the diagnostic request in this
   /// method.
   ///
   /// \param f_requestType          Type of the request
   /// \param f_requestData          The full UDS request
   /// \param f_metaInfo             Meta-data on the diagnostic request (currently empty)
   /// \param f_cancellationHandler  Handle to cancel the processing of the diagnostic request
   ///
   /// \returns Future that either contains the response data for the UDS request or an error
   // TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
   // RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
      ara::core::Span<const uint8_t>                               f_requestData,
      const ara::diag::MetaInfo&                                   f_metaInfo,
      ara::diag::CancellationHandler                               f_cancellationHandler
      ) = 0;

   //! \brief Implement additional logic to cancel the processing of the particular diagnostic service.
   //!
   //! If a particular service handler wants its own cancellation logic, that service handler can override implCancel()
   //! method.
   //!
   //! The signalling via the CancellationHandler is already handled in this super class.
   virtual void implCancel();

   const ara::core::InstanceSpecifier m_ara_diag_instance_specifier;


private:
   CancelNotifier m_cancelNotifier { 0U };
   bool           m_isOffered { false };
   std::mutex     m_cancelNotifierMutex {};
   std::mutex     m_implProcessMutex {};
};

} /* namespace internal */

} /* namespace diag */

} /* namespace ara */

#endif
