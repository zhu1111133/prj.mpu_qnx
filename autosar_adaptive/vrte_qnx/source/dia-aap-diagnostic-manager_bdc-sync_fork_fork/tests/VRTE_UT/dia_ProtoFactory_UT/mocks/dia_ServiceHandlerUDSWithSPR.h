/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>

namespace dia {
namespace engine {

class ServiceHandlerUDSWithSPR : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerUDSWithSPR ( const char* name, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS ):ServiceHandlerUDS(name, timeoutVal) {}
   ServiceHandlerUDSWithSPR ( const char* name, uint8_t sid, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS ):ServiceHandlerUDS(name, sid, timeoutVal) {}
   ServiceHandlerUDSWithSPR ( const char* name, uint8_t sid, uint8_t did, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS ):ServiceHandlerUDS(name, sid, did, timeoutVal) {}
   ServiceHandlerUDSWithSPR ( const char* name, uint8_t sid, uint16_t did, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS ):ServiceHandlerUDS(name, sid, did, timeoutVal) {}
   virtual ~ServiceHandlerUDSWithSPR() {}
};

} // namespace engine
} // namespace dia
#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_WITH_SPR_H_INCLUDED
