/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerInternalUtilities class,
 *             which provides a generic service handler to address the internal diagnostic Request to engineering utilities
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_UTILITIES_H_INCLUDED
#define DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_UTILITIES_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_dem_types.h>

namespace dia {

namespace srvhdl_internal {

class ServiceHandlerInternalUtilities
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerInternalUtilities );

   //! class constructor
   ServiceHandlerInternalUtilities();

   //! class destructor
   ~ServiceHandlerInternalUtilities() override;

   //! process the received request
   void vProcessRequest( std::vector<tArgsType> const& f_VecArgs ) override;

private:
   dem::ITC getFakedITCFromMsgBuffer( uint32_t f_DataLength );
};

} // namespace srvhdl_internal

} // namespace dia
#endif // DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_UTILITIES_H_INCLUDED
