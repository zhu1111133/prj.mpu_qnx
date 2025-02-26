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
#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_TRANSFER_DATA_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_TRANSFER_DATA_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>

namespace dia {

namespace updownload {

class ServiceHandlerGenericTransferData
   : public engine::ServiceHandlerUDS
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericTransferData );

   //! class constructor
   ServiceHandlerGenericTransferData();

   //! class destructor
   ~ServiceHandlerGenericTransferData() override;

   //! process the received request
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

//protected:
//   //! validation of input data
//   virtual tDiaResult validateData ( std::vector<uint8_t>& data );
//   //! check if length is inside of the given range
//   virtual tDiaResult checkLength ( uint32_t length, uint32_t minValue, uint32_t maxValue );
};

} // namespace updownload

} // namespace dia

#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_SERVICE_HANDLER_GENERIC_TRANSFER_DATA_H_INCLUDED
