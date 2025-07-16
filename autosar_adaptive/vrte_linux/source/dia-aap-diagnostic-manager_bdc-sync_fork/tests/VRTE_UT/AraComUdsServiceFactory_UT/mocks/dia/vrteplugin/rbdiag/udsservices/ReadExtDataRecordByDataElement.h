/*!
 * \file       ReadExtDataRecordByDataElement.h
 *
 * \brief      ReadExtDataRecordByDataElement internal service
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_vrteplugin_rbdiag_udsservices
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READEXTDATARECORDBYDATAELEMENT_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READEXTDATARECORDBYDATAELEMENT_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

struct Process_Proxy_Handler
{
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                          araDiagInstanceSpecifier;
   uint32_t                                   byteOffset;
   uint32_t                                   minDataElementLength;
};

class ReadExtDataRecordByDataElement
   : public IActivatable
{
public:
   ReadExtDataRecordByDataElement( std::uint8_t, std::vector<Process_Proxy_Handler>, std::uint32_t )
   {
   }

   virtual ~ReadExtDataRecordByDataElement()
   {
   }

   virtual void vProcessRequest( const std::vector<tArgsType>& )
   {
   }

   virtual void vOnTimeout()
   {
   }

   virtual void vOnCancel()
   {
   }

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse )
   {
   }

   virtual dia::tDiaResult activate()
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult deactivate()
   {
      return DIA_SUCCESS;
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
