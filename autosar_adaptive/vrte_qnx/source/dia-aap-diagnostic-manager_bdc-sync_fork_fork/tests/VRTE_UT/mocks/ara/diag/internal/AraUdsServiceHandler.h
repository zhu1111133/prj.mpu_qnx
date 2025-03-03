//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_ARAUDSSERVICEHANDLER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_ARAUDSSERVICEHANDLER_H_INCLUDED

#include <ara/core/future.h>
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
#include <cstdlib>
#include <gmock/gmock.h>
#include <memory>

namespace ara {

namespace diag {

namespace internal {

// In this mock we only keep the functions that are needed by the subclasses and make them public
class AraUdsServiceHandler
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler
{
public:

   virtual ~AraUdsServiceHandler() = default;

   AraUdsServiceHandler( const AraUdsServiceHandler& ) = delete;            // delete copy constructor

   AraUdsServiceHandler( AraUdsServiceHandler&& ) = delete;                 // delete move constructor

   AraUdsServiceHandler& operator=( const AraUdsServiceHandler& ) = delete; // delete copy assignment operator
   AraUdsServiceHandler& operator=( AraUdsServiceHandler&& )      = delete; // delete move assignment operator

   void registerHandler( std::shared_ptr<AraUdsServiceHandler> f_handler )
   {
      if( this != f_handler.get() )
      {
         std::abort();
      }
      implRegisterHandler( f_handler );
   }

   MOCK_METHOD( ara::core::Result<void>, offer, ( ) );
   MOCK_METHOD( void, stopOffer, ( ) );

   // Only definition to satisfy interface
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process( std::uint32_t /*f_requestId*/, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, ara::core::Span<const uint8_t> /*f_requestData*/, const ara::diag::MetaInfo& ) final
   {
      std::abort();
   }

   // Only definition to satisfy interface
   void cancel( std::uint32_t /*f_requestId*/ ) final
   {
      std::abort();
   }

   // Only definition to satisfy interface
   void initRequestId() final
   {
      std::abort();
   }

   // Some convenience typedefs
   using IUdsServiceSkeleton               = bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton;
   using AbstractUdsServiceSkeletonFactory = bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory;

   AraUdsServiceHandler( const ara::core::InstanceSpecifier& f_ara_diag_instance_specifier )
      : m_ara_diag_instance_specifier{ f_ara_diag_instance_specifier }
   {
   }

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
   // RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> implProcess(
      bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
      ara::core::Span<const uint8_t>                               f_requestData,
      const ara::diag::MetaInfo&                                   f_metaInfo,
      ara::diag::CancellationHandler                               f_cancellationHandler
      ) = 0;

   const ara::core::InstanceSpecifier m_ara_diag_instance_specifier;
};

} /* namespace internal */

} /* namespace diag */

} /* namespace ara */

#endif // TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_ARAUDSSERVICEHANDLER_H_INCLUDED
