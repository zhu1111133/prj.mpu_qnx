//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ABSTRACTUDSSERVICESKELETONFACTORY_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ABSTRACTUDSSERVICESKELETONFACTORY_H_

#include "IUdsServiceSkeleton.h"
#include "UdsServiceRequestType.h"
#include <ara/core/instance_specifier.h>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

class AbstractUdsServiceSkeletonFactory
{
public:
   static AbstractUdsServiceSkeletonFactory& getConcreteFactory();

   virtual ~AbstractUdsServiceSkeletonFactory() = default;

   virtual std::shared_ptr<IUdsServiceSkeleton> getSkeleton( const ara::core::InstanceSpecifier& identifier,
                                                             UdsServiceRequestType               f_requestType ) = 0;

   AbstractUdsServiceSkeletonFactory() = default;                                                     // default constructor

   AbstractUdsServiceSkeletonFactory( const AbstractUdsServiceSkeletonFactory& ) = delete;            // delete copy constructor

   AbstractUdsServiceSkeletonFactory( AbstractUdsServiceSkeletonFactory&& ) = delete;                 // delete move constructor

   AbstractUdsServiceSkeletonFactory& operator=( const AbstractUdsServiceSkeletonFactory& ) = delete; // delete copy assignment operator
   AbstractUdsServiceSkeletonFactory& operator=( AbstractUdsServiceSkeletonFactory&& )      = delete; // delete move assignment operator
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
