/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#ifndef DISPATCHER_H
#define DISPATCHER_H

/* Include std libraries */
#include "factory.h"
#include <map>
#include <tuple>
#include <vector>

/* PRQA S 1030 EOF #RB_DEVIATION_PJ-W3_qacpp_1030 */

namespace Diag {
namespace MDiag {
/*SID      sub        id   */
using ServiceId = std::tuple<uint8_t, uint8_t, uint16_t>;

struct DiagRespInfo {
    bool ret;
    std::vector<uint8_t> responseData;
};

class Dispatcher
{
public:
    virtual ~Dispatcher() = default;
    Dispatcher() = default;

    // The custom payload that give to command specific child class's interface.
    using T_VdfPayload = std::vector<uint8_t>;

    /**
    * @brief "IMessageIdHandler" is the interface which is going to get called
    *        whenever the concerned message ID get identified.
    * @param vendorRequest custom payload of request.
    * @param vendorResponse custom payload for the response.
    */
    virtual int32_t IMessageIdHandler(const T_VdfPayload& vendorRequest,
                                      T_VdfPayload& vendorResponse) = 0;

    using DispatcherFactory = FactoryPlant<Dispatcher>;
    /**
     * @brief set message id; need called before method:IMessageIdHandler()
     * @param msgId message id which mapping this Dispatcher
     */
    void setMessageId(const std::tuple<uint8_t, uint8_t, uint16_t>& msgId)
    {
        m_msgId = msgId;
    }

protected:
    std::tuple<uint8_t, uint8_t, uint16_t> m_msgId;
    inline uint8_t getServiceId()
    {
        return std::get<0>(m_msgId);
    }
    inline uint8_t getSubFunId()
    {
        return std::get<1>(m_msgId);
    }
    inline uint16_t getId()
    {
        return std::get<2>(m_msgId);
    }
private:
    Dispatcher(const Dispatcher&) = delete;
    Dispatcher& operator = (const Dispatcher&) = delete;
};

extern std::map<ServiceId, Dispatcher::DispatcherFactory*> T_factories;
extern std::map<ServiceId, Dispatcher::DispatcherFactory*> conditionCheckFactories;

} // end of namespace MDiag
} // end of namespace Diag

/**
 * marco define handler class which is child class of Dispatcher
 */
#define DEF_DISPACTHER_HANDLER(HANDLER_NAME)                                                          \
    class HANDLER_NAME : public Dispatcher                                                            \
    {                                                                                                 \
    public:                                                                                           \
        int32_t IMessageIdHandler(const T_VdfPayload& vendor_request, T_VdfPayload& vendor_response) override; \
        static Factory<Dispatcher, HANDLER_NAME> myFactory;                                           \
    };

/**
 * marco define handler class static member
 */
#define DEF_HANDLER_FACTORY(HANDLER_NAME) Factory<Dispatcher, HANDLER_NAME> HANDLER_NAME::myFactory;

/**
 * marco define handler class static member amd handler class method:IMessageIdHandler
 */
#define DEF_HANDLER_FACTORY_AND_METHOD_IMPL(HANDLER_NAME) \
    DEF_HANDLER_FACTORY(HANDLER_NAME)                     \
    int32_t HANDLER_NAME::IMessageIdHandler(const T_VdfPayload& vendor_request, T_VdfPayload& vendor_response)

/**
 * marco define handler class static member amd handler class method:IMessageIdHandler; and unused request parameter
 */
#define DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(HANDLER_NAME) \
    DEF_HANDLER_FACTORY(HANDLER_NAME)                               \
    int32_t HANDLER_NAME::IMessageIdHandler(const T_VdfPayload&, T_VdfPayload& vendor_response)

/**
 * marco define handler class static member amd handler class method:IMessageIdHandler; and unused response parameter
 */
#define DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(HANDLER_NAME) \
    DEF_HANDLER_FACTORY(HANDLER_NAME)                                \
    int32_t HANDLER_NAME::IMessageIdHandler(const T_VdfPayload& vendor_request, T_VdfPayload&)

#endif
