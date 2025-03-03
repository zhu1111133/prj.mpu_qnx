/*
 * IUdsServiceSkeleton.h
 *
 *  Created on: 09.07.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_RB_DIAG_SRC_RBA_DIA_IUDSSERVICESKELETON_H_
#define LIBS_RB_DIAG_SRC_RBA_DIA_IUDSSERVICESKELETON_H_

#include <ara/core/instance_specifier.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceHandler.h>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

class IUdsServiceSkeleton
{
public:
   virtual ~IUdsServiceSkeleton() = default;

   virtual void offer()     = 0;
   virtual void stopOffer() = 0;

   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   virtual void registerHandler( const ara::core::InstanceSpecifier& ara_diag_instance_specifier,
                                 std::shared_ptr<IUdsServiceHandler> handler ) = 0;

   IUdsServiceSkeleton() = default;                                       // default constructor

   IUdsServiceSkeleton( const IUdsServiceSkeleton& ) = delete;            // delete copy constructor

   IUdsServiceSkeleton( IUdsServiceSkeleton&& ) = delete;                 // delete move constructor

   IUdsServiceSkeleton& operator=( const IUdsServiceSkeleton& ) = delete; // delete copy assignment operator
   IUdsServiceSkeleton& operator=( IUdsServiceSkeleton&& )      = delete; // delete move assignment operator
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
