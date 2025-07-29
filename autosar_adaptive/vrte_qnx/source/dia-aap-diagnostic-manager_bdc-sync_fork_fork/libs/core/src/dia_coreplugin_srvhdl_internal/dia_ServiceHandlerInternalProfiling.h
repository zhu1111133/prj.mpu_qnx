/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerInternalProfiling class,
 *             which provides a generic service handler to adjust profiling behaviour of the
 *             uCore based application
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SERVICE_HANDLER_INTERNAL_PROFILING_H_INCLUDED
#define DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SERVICE_HANDLER_INTERNAL_PROFILING_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

constexpr uint8_t SERVICE_SUB_FUNC_PROFILING_MODE { 0x01U };      //!< SubfunctionID for LogState in the Message buffer

constexpr uint8_t PROFILING_MODE_ON { 1U };
constexpr uint8_t PROFILING_MODE_OFF { 0U };

class ServiceHandlerInternalProfiling
   : public engine::ServiceHandlerUDS
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerInternalProfiling );

   //! class constructor
   ServiceHandlerInternalProfiling();

   //! class destructor
   ~ServiceHandlerInternalProfiling() override;

   /**
    * \brief      handle the received request
    *
    *             After successful validation and service handler lookup the UDS server will call this Function
    *             to adjust the profiling behavior
    *
    * \param[in]  const std::vector<tArgsType>&    -
    */
   void vProcessRequest( const std::vector<tArgsType>& f_vecArgs ) override;
};

} // namespace srvhdl_internal

} // namespace dia

#endif // DIA_PLUGIN_SRVHDL_INTERNAL_DIA_SERVICE_HANDLER_INTERNAL_PROFILING_H_INCLUDED
