//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETONFACTORY_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETONFACTORY_H_

#include <ara/core/instance_specifier.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <memory>
#include <mutex>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

class AraComUdsServiceSkeletonFactory
   : public bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory
{
public:
   AraComUdsServiceSkeletonFactory();

   ~AraComUdsServiceSkeletonFactory() noexcept override = default;

   std::shared_ptr<IUdsServiceSkeleton> getSkeleton( const ara::core::InstanceSpecifier& identifier,
                                                     UdsServiceRequestType               f_requestType ) override;

   AraComUdsServiceSkeletonFactory( const AraComUdsServiceSkeletonFactory& ) = delete;            // delete copy constructor

   AraComUdsServiceSkeletonFactory( AraComUdsServiceSkeletonFactory&& ) = delete;                 // delete move constructor

   AraComUdsServiceSkeletonFactory& operator=( const AraComUdsServiceSkeletonFactory& ) = delete; // delete copy assignment operator
   AraComUdsServiceSkeletonFactory& operator=( AraComUdsServiceSkeletonFactory&& )      = delete; // delete move assignment operator

private:
   std::weak_ptr<AraComUdsServiceSkeleton> processSkeleton {};
   std::mutex                              creationMutex {};
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
