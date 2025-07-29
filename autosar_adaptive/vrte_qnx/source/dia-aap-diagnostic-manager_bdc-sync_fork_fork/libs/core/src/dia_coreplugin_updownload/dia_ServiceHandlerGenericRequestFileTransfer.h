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
#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_FILE_TRANSFER_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_FILE_TRANSFER_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace updownload {

class ServiceHandlerGenericRequestFileTransfer
   : public engine::ServiceHandlerUDS
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericRequestFileTransfer );

public:
   //! class constructor
   ServiceHandlerGenericRequestFileTransfer();

   //! class destructor
   ~ServiceHandlerGenericRequestFileTransfer() override;

   //! process the received request
   void vProcessRequest( const std::vector<tArgsType>& f_VecArgs ) override;
};

} // namespace updownload

} // namespace dia

#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_REQUEST_FILE_TRANSFER_H_INCLUDED
