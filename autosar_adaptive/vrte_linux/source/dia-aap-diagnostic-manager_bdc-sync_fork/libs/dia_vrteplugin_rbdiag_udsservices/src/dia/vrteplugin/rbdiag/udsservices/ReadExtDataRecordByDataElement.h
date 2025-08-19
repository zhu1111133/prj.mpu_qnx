//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READEXTDATARECORDBYDATAELEMENT_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READEXTDATARECORDBYDATAELEMENT_H_

#include <dia_ServiceHandlerUDS.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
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
   std::uint32_t                              byteOffset;
   std::uint32_t                              minDataElementLength;
};

class ReadExtDataRecordByDataElement
   : public engine::ServiceHandlerUDS,
     public IUdsServiceListener,
     public IActivatable
{
public:
   ReadExtDataRecordByDataElement( std::uint8_t f_extDataRecordNumber, std::vector<Process_Proxy_Handler> f_processProxyHandlerLst, std::uint32_t f_maxResponseLength );

   ~ReadExtDataRecordByDataElement() override;

   virtual void vProcessRequest( const std::vector<tArgsType>& ) override;
   virtual void vOnCancel() override;

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   virtual dia::tDiaResult activate() override;
   virtual dia::tDiaResult deactivate() override;

   //! Function to fill the response data with the padding value 0xFFU
   void fillPaddingValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse&, uint32_t );

   //! Function to fill the m_finalResponse with the response data and send the positive response
   void sendPositiveResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse );

private:
   std::vector<uint8_t>                               m_finalResponse;               // byte vector aggregating the data of the data elements comprised in the requested extended data record
   const std::vector<Process_Proxy_Handler>           m_processProxyHandlerList;     // list of process proxy handlers to read each data element comprised in the requested extended data record
   std::vector<Process_Proxy_Handler>::const_iterator m_processProxyHandlerIterator; // iterator over the list of process proxy handler
   std::uint32_t                                      m_maxResponseLength;           // Variable to store Max response length for perticular DID
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
