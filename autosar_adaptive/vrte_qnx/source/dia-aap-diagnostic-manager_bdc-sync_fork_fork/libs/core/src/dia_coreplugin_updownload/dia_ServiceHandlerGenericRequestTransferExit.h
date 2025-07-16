/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_TRANSFER_EXIT_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_TRANSFER_EXIT_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace updownload {

class ServiceHandlerGenericRequestTransferExit
   : public engine::ServiceHandlerUDS
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericRequestTransferExit );

public:
   //! class constructor
   ServiceHandlerGenericRequestTransferExit();

   //! class destructor
   ~ServiceHandlerGenericRequestTransferExit() override;

   //! process the received request
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

//protected:
//   //! validation of input data
//   virtual tDiaResult validateData ( std::vector<uint8_t>& data );
};

} // namespace updownload

} // namespace dia

#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_TRANSFER_EXIT_H_INCLUDED
