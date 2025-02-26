//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETON_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_ARA_COM_ARACOMUDSSERVICESKELETON_H_

#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/com/types.h>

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

namespace ara_com {

class AraComUdsServiceSkeleton
   : public bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton
{
public:
   virtual ~AraComUdsServiceSkeleton()
   {
   }

   virtual void offer() override
   {
   }

   virtual void stopOffer() override
   {
   }

   virtual void registerHandler( const ara::core::InstanceSpecifier&, std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> ) override
   {
   }

   AraComUdsServiceSkeleton( const ara::core::InstanceSpecifier&, const ara::diag::internal::PrivateApi& )
   {
   }
};

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
