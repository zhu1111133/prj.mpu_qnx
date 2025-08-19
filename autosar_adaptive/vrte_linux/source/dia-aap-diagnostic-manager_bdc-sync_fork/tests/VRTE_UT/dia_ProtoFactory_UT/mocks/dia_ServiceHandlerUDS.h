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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_H_INCLUDED

namespace dia {
namespace engine {

constexpr uint32_t DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS = 15000U;

class ServiceHandlerUDS : public ServiceHandler {
public:
    ServiceHandlerUDS(const char*, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS) { (void)timeoutVal; }
    ServiceHandlerUDS(const char*, uint8_t, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS) { (void)timeoutVal; }
    ServiceHandlerUDS(const char*, uint8_t, uint8_t, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS) { (void)timeoutVal; }
    ServiceHandlerUDS(const char*, uint8_t, uint16_t, uint32_t timeoutVal=DIA_C_U32_MAX_PROCESSING_TIME_SERVICE_UDS) { (void)timeoutVal; }
    ServiceHandlerUDS(const ServiceHandlerUDS&) {}
    virtual ~ServiceHandlerUDS() {}
};

} // namespace engine
} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_UDS_H_INCLUDED
