#ifndef MSG_HANDLER_EINC_H_
#define MSG_HANDLER_EINC_H_
#include <vector>

#include "einc/eincinterface_proxy.h"


#include "inc/msg_handler/MsgHandlerBase.hpp"
#include "inc/IMessage.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

#include "EventLoop.hpp"

namespace stm
{
namespace ipc
{
class IEincStateObserver;
constexpr uint32_t PENDING_MSG_CONTAINER_SIZE = 30;

class EINCHandler : public Handler
{
public:
    using EincInterfaceProxy = com::bosch::wave3::einc::proxy::EincInterfaceProxy;

    explicit EINCHandler(MessageRouter &router, uint32_t pending_msg_container_size = PENDING_MSG_CONTAINER_SIZE);
    ~EINCHandler() noexcept override;
    EINCHandler(EINCHandler const &) = delete;
    EINCHandler &operator=(EINCHandler const &) & = delete;
    EINCHandler(EINCHandler &&) = delete;
    EINCHandler &operator=(EINCHandler &&) & = delete;

    void Init();
    void Stop();
    void SendMessage(IOutMessage &msg) override;

    void AddObserver(IEincStateObserver *observer)
    {
        _observers.push_back(observer);
    }
private:
    void doSendEINCMsg(EDomain dest, const std::vector<uint8_t> &msg_pack);

    enum class EincProxyState : uint8_t
    {
        PENDING,
        OK,
        // LOST
    };

    void doFindServiceHandler(ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType> container);

    void receiveEINCData();
    void receiveEINCStatus();

private:
    RawDataProtocol _protocol;
    msg_loop::EventLoop _event_loop;

    EincProxyState _state;
    ara::com::FindServiceHandle _handle{};
    std::unique_ptr<EincInterfaceProxy> _einc_proxy;

    struct PendingMsg
    {
        EDomain domain;
        uint8_t msg_id;
        std::vector<uint8_t> payload;
    };
    const uint32_t _pending_msg_container_size;
    std::vector<PendingMsg> _pending_msgs{};

    bool _first_time_online{true};
    std::vector<IEincStateObserver*> _observers{};
};

}  // namespace inc
}  // namespace stm

#endif
