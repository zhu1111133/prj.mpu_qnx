//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED

#include <cstdint>

#include <ara/core/promise.h>
#include <ara/com/types.h>
#include <com/Types.hpp>
#include <ara/com/runtime/runtime.h>
#include <ara/core/abort.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

namespace ara_com {

/**
 *  @brief CAraComProxyFactory implementation class
 */
class CAraComProxyFactory
{
public:

   /**
    *  @brief Get proxy handle to be able to create a proxy for a certain ara::com service instance identifier.
    *  @param[in] f_instanceIdentifier ara::com service instance identifier
    *  @return handle for requested service instance
    */
   static ::com::ServiceHandle getProxyHandle( const ara::com::InstanceIdentifier& f_instanceIdentifier );

   /**
    * @brief Get proxy handle to be able to create a proxy for a certain ara::core service instance specifier.
    * @param[in] f_instanceSpecifier ara::core service instance specifier
    * @return handles for requested service instance
    */
   static ara::core::Vector<::com::ServiceHandle> getProxyHandles( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /**
    * @brief Get single proxy handle to be able to create a proxy for a certain ara::core service instance specifier.
    * @param[in] f_instanceSpecifier ara::core service instance specifier
    * @return handle for requested service instance
    */
   static ::com::ServiceHandle getSingleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier );
};


inline ::com::ServiceHandle CAraComProxyFactory::getProxyHandle( const ara::com::InstanceIdentifier& f_instanceIdentifier )
{
   // ara::com does not care about the service id and version provided here
   constexpr std::uint16_t SERVICE_ID_DUMMY { 0U };
   constexpr std::uint32_t SERVICE_MINOR_VERSION_DUMMY { 0U };

   // This is using ara::com internals to create a handle without FindService
   ::com::ServiceHandle handle { ::ara::com::NetworkBindingEnum::IMPLICIT, f_instanceIdentifier.getInstanceId(), SERVICE_ID_DUMMY, SERVICE_MINOR_VERSION_DUMMY };

   return handle;
}

inline ara::core::Vector<::com::ServiceHandle> CAraComProxyFactory::getProxyHandles( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   constexpr std::uint32_t                                  SERVICE_MINOR_VERSION_DUMMY { 0U };
   ara::core::Result<ara::com::InstanceIdentifierContainer> instanceIds = ara::com::runtime::ResolveInstanceIDs( f_instanceSpecifier );

   if( !instanceIds.HasValue() )
   {
      WRITE_COVERAGE_DATA()
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogFatal() << __func__ << " No instance IDs found for instance specifier: " << f_instanceSpecifier.ToString().data() << " Error during instanceIds creation: " << instanceIds.Error().Message() << " Aborting !";
      ara::core::Abort( "ResolveInstanceIDs failed !" );
   }

   ara::core::Vector<::com::ServiceHandle> returnValue;

   returnValue.reserve( instanceIds.Value().size() );

   for( const ara::com::InstanceIdentifier& instanceId : instanceIds.Value() )
   {
      // This is using ara::com internals to create a handle without FindService
      ::com::ServiceHandle handle { instanceId.getDeploymentType(), instanceId.getInstanceId(), instanceId.getServiceId(), SERVICE_MINOR_VERSION_DUMMY };
      returnValue.emplace_back( std::move( handle ) );
   }

   return returnValue;
}

inline ::com::ServiceHandle CAraComProxyFactory::getSingleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   auto serviceHandles { getProxyHandles( f_instanceSpecifier ) };

   if( serviceHandles.empty() )
   {
      WRITE_COVERAGE_DATA()
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogFatal() << __func__ << " No instance IDs found for instance specifier: " << f_instanceSpecifier.ToString().data() << " Aborting !";
      ara::core::Abort( "No instance IDs found !" );
   }

   if( serviceHandles.size() > 1U )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " There are more than 1 instance IDs for instance specifier: " << f_instanceSpecifier.ToString().data();
   }

   return serviceHandles.front();
}

} // namespace ara_com

} // namespace rb_diag_common

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED
