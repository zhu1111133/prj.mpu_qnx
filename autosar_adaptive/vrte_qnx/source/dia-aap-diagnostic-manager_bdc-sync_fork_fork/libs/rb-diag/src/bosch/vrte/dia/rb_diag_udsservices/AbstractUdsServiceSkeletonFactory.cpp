//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "AbstractUdsServiceSkeletonFactory.h"
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeletonFactory.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

AbstractUdsServiceSkeletonFactory& AbstractUdsServiceSkeletonFactory::getConcreteFactory()
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static ara_com::AraComUdsServiceSkeletonFactory araComUdsServiceSkeletonFactoryInstance {};

   return araComUdsServiceSkeletonFactoryInstance;
}

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
