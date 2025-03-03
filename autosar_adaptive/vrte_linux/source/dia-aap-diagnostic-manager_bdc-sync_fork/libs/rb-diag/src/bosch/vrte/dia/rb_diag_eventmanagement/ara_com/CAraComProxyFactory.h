/*!
 * \file       CAraComProxyFactory.h
 *
 * \brief      CAraComProxyFactory Class Header
 *
 * \details    Provides helper functionality for ara::com
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMPROXYFACTORY_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMPROXYFACTORY_H_

#include <cstdint>

#include <ara/core/promise.h>
#include <ara/com/types.h>
#include <com/Types.hpp>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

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
    *  @brief Get proxy handle to be able to create a proxy for a certain ara::com service instance identifier.
    *  @param[in] f_instanceIdentifier ara::com service instance identifier
    *  @return future to handle for requested service instance
    */
   static ara::core::Future<::com::ServiceHandle> getProxyHandleAsync( const ara::com::InstanceIdentifier& f_instanceIdentifier );
};


inline ::com::ServiceHandle CAraComProxyFactory::getProxyHandle( const ara::com::InstanceIdentifier& f_instanceIdentifier )
{
   auto instanceIdentifier = f_instanceIdentifier;

   // This is using ara::com internals to create a handle without FindService
   ::com::SetDeploymentType( instanceIdentifier, ::ara::com::DeploymentType::IPC );

   // ara::com does not care about the version provided here
   constexpr std::uint32_t SERVICE_MINOR_VERSION_DUMMY = 0U;

   ::com::ServiceHandle handle { instanceIdentifier.getDeploymentType(), instanceIdentifier, SERVICE_MINOR_VERSION_DUMMY };

   return handle;
}

inline ara::core::Future<::com::ServiceHandle> CAraComProxyFactory::getProxyHandleAsync( const ara::com::InstanceIdentifier& f_instanceIdentifier )
{
   ara::core::Promise<::com::ServiceHandle> handlePromise;

   handlePromise.set_value( getProxyHandle( f_instanceIdentifier ) );

   return handlePromise.get_future();
}

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
