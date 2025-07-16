//! @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef ABSTRACT_UDS_SERVICE_SKELETON_FACTORY_MOCK_H_INCLUDED
#define ABSTRACT_UDS_SERVICE_SKELETON_FACTORY_MOCK_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/IUdsServiceSkeleton.h>
#include <gmock/gmock.h>

class AbstractUdsServiceSkeletonFactoryMock
   : public bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory
{
public:
   AbstractUdsServiceSkeletonFactoryMock()
   {
   }

   virtual ~AbstractUdsServiceSkeletonFactoryMock()
   {
   }

   MOCK_METHOD2( getSkeleton,
                 std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton>( const ara::core::InstanceSpecifier& spec, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType type ) );
};

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

AbstractUdsServiceSkeletonFactory& AbstractUdsServiceSkeletonFactory::getConcreteFactory()
{
   static AbstractUdsServiceSkeletonFactoryMock abstractUdsServiceSkeletonFactoryMock;

   return abstractUdsServiceSkeletonFactoryMock;
}

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // ABSTRACT_UDS_SERVICE_SKELETON_FACTORY_MOCK_H_INCLUDED
