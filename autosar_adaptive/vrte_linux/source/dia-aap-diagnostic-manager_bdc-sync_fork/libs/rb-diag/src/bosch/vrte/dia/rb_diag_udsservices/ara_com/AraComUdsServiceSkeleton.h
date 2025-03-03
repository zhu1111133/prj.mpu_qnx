/*
 * AraComUdsServiceSkeleton.h
 *
 *  Created on: 10.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETON_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETON_H_

#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <atomic>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_skeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <memory>

namespace ara {

namespace diag {

namespace internal {

// Forward declaration to protect access
class PrivateApi;

}

}

}

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

/**
 * This namespace contains the ara::com implementation for the IUdsServiceSkeleton.
 *
 * Other platforms than VRTE might replace this with their own implementation that provides the communication
 * with the daemon.
 */
namespace ara_com {

// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "false positive, analyzed with PWI #35001", false);
class AraComUdsServiceSkeleton
   : public servicehandler::skeleton::ServiceHandlerSkeleton,
     public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton
{
public:
   //! Constructor shall only be called by AraComUdsServiceSkeletonFactory
   // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "PrivateApi is not copyable, see PWI #36646", false);
   AraComUdsServiceSkeleton( const ara::com::InstanceIdentifier& instance_identifier, const ara::diag::internal::PrivateApi& );

   AraComUdsServiceSkeleton() = delete;                                             // delete default constructor

   AraComUdsServiceSkeleton( const AraComUdsServiceSkeleton& ) = delete;            // delete copy constructor

   AraComUdsServiceSkeleton( AraComUdsServiceSkeleton&& ) = delete;                 // delete move constructor

   AraComUdsServiceSkeleton& operator=( const AraComUdsServiceSkeleton& ) = delete; // delete copy assignment operator
   AraComUdsServiceSkeleton& operator=( AraComUdsServiceSkeleton&& )      = delete; // delete move assignment operator

   ~AraComUdsServiceSkeleton() override = default;

   void offer() override;
   void stopOffer() override;

   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void registerHandler( const ara::core::InstanceSpecifier&                                        ara_diag_instance_specifier,
                         std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> handler ) override;

   // TODO SCA: check_expensive_to_copy_in_parameter ( f_requestData ) handled by introducing UdsServiceRequest class
   // TODO SCA: check_parameter_name_match to be solved with PWI #37408
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "because of COM-API", true);
   ara::core::Future<servicehandler::Outputprocess> process(
      const servicehandler::ByteVectorType        ara_diag_instance_specifier,
      const uint32_t                              request_id,
      const servicehandler::UdsServiceRequestType f_requestType,
      const servicehandler::ByteVectorType        f_requestData,
      const servicehandler::MetaInfoType          f_metaInfo
      ) override;

   //! \brief Cancel the process
   //!
   //! \param[in] ara_diag_instance_specifier - ByteVectorType for instance specifier
   //! \param[in] f_metaInfo - MetaInfoType
   //!
   //! \details Cancel the process
   // TODO SCA: check_parameter_name_match to be solved with PWI #37408
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "because of COM-API", true);
   void cancel(
      const servicehandler::ByteVectorType ara_diag_instance_specifier,
      const uint32_t                       request_id
      ) override;

private:
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static ara::core::Result<servicehandler::Outputprocess> onServiceResponseFutureReady( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> serviceResponseFuture );

   std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> lookupHandler( const ara::core::InstanceSpecifier& ara_diag_instance_specifier );

   ara::core::Map<ara::core::InstanceSpecifier, std::weak_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler>> handlers;
   std::atomic_size_t                                                                                                     offerCount;
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
