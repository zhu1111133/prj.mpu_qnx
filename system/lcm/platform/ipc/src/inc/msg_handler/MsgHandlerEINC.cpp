#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "inc/msg_handler/MsgHandlerEINC.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"
#include "einc/IEincStateObserver.hpp"

namespace stm
{
namespace ipc
{
/* lcm einc channel name*/
static constexpr const char* LCM_EINC_CHANNEL = "SystemState";

EINCHandler::EINCHandler(MessageRouter &router, uint32_t pending_msg_container_size)
: Handler(static_cast<uint8_t>(EMsgHandler::EINC))
, _protocol{router}
, _event_loop{"einc_handler"}
, _state{EincProxyState::PENDING}
, _einc_proxy{}
, _pending_msg_container_size{pending_msg_container_size}
{

}

void EINCHandler::Init()
{
    _event_loop.Start();

    const auto handler = [this] (ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType> container, ara::com::FindServiceHandle handle) -> void
    {
        std::ignore = handle;
        _event_loop.PostTask(std::bind(&EINCHandler::doFindServiceHandler, this, container));
    };

    const ara::com::InstanceIdentifier inst_id("101");
    const auto handle_result = EincInterfaceProxy::StartFindService(handler, inst_id);
    if (handle_result.HasValue()) {
        _handle = handle_result.Value();
    }
}

EINCHandler::~EINCHandler() noexcept
{
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void EINCHandler::Stop()
{
    EincInterfaceProxy::StopFindService(_handle);
    _event_loop.Stop();

    _einc_proxy.reset();
}

void EINCHandler::SendMessage(IOutMessage &msg)
{
    std::vector<uint8_t> buf{};
    if (_protocol.Serialize(msg, buf) == true) {
        _event_loop.PostTask(std::bind(&EINCHandler::doSendEINCMsg, this, msg.getDomain(), buf));
    } else {
        LOG_ERROR << "EINC message Serialize failed";
    }
}

void EINCHandler::doFindServiceHandler(ara::com::ServiceHandleContainer<EincInterfaceProxy::HandleType> container)
{
    LOG_DEBUG;
    if (0 == container.size()) {
        LOG_ERROR << "EINC server found but list is 0";
        _state = EincProxyState::PENDING;
        return;
    }

    _einc_proxy = std::make_unique<EincInterfaceProxy>(container[0U]);    /*PRQA S 3813*/

    std::ignore = _einc_proxy->EventIncData.Subscribe(1);
    std::ignore = _einc_proxy->EventIncData.SetReceiveHandler(
        static_cast<ara::com::EventReceiveHandler>(std::bind(&EINCHandler::receiveEINCData, this)));

    std::ignore = _einc_proxy->EventIncStatus.Subscribe(1);
    std::ignore = _einc_proxy->EventIncStatus.SetReceiveHandler(
        static_cast<ara::com::EventReceiveHandler>(std::bind(&EINCHandler::receiveEINCStatus, this)));
    LOG_WARN << "EINC service found";
    _state = EincProxyState::OK;

    if (_first_time_online) {
        _first_time_online = false;
        for (auto& observer : _observers) {
            observer->Online();
        }
    }

    for (auto& pending_msg : _pending_msgs) {
        _einc_proxy->MethodSendIncDataAsync(static_cast<uint8_t>(pending_msg.domain), LCM_EINC_CHANNEL, pending_msg.msg_id, pending_msg.payload);
    }
    _pending_msgs.clear();
}

void EINCHandler::receiveEINCData()
{
    const auto result = _einc_proxy->EventIncData.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncData> l_samples) -> void  /*PRQA S 2009*/
        {
            //bool ret = false;
            //  msg status:
            //  0: NO ERROR
            // -1: EINC COUNTER ERROR
            // -2: E2E CRC ERROR
            // -3: EINC LINK ERROR
            // -4: EINC SEND/REC ERROR
            // -5: SYSTEM ERROR
            if ((0 == (*l_samples).msg_status) || (-1 == (*l_samples).msg_status))
            {
                if (-1 == (*l_samples).msg_status) {
                    LOG_ERROR << "EINC data counter error, lcm will hander this frame";
                } else {
                    //do nothing, just for QAC
                }

                const uint8_t msg_id = (*l_samples).msg_id;
                auto& msg_payload = (*l_samples).msg_data;

#if 0 // used to debug for reading payload data
                if (0 == msg_id) {
                    // heartbeat ignored
                } else {
                    LOG_DEBUG << "receive EINC data msgid: "<< "[" << std::to_string(msg_id) << "]";
                    for (auto& data : msg_payload) {
                        LOG_ERROR << "receive EINC payload: " << static_cast<int32_t>(data);
                    }
                }
#endif

                // LOG_DEBUG << "receive EINC data msgid: "<< "[" << std::to_string(msg_id) << "]";
                if (_protocol.Parse(msg_id, msg_payload) == true) {
                } else {
                }
          
            }
            else
            {
                LOG_ERROR << "Drop EINC data from  MCU with error, msg_status is: " << (*l_samples).msg_status;
            }
        });

    if (!result.HasValue())
    {
        LOG_INFO << "error: No EINC data received!";
    }
}

void EINCHandler::receiveEINCStatus()
{
    const auto result = _einc_proxy->EventIncStatus.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncStatus> l_samples) -> void    /*PRQA S 2009*/
        {
            // log the inc status
            if (l_samples->inc_status != 0) {
                LOG_DEBUG << "Received EINC status : " << l_samples->inc_status;
            }
        });

    if (!result.HasValue())
    {
        LOG_INFO << "error: No EINC status received!";
    }
}

void EINCHandler::doSendEINCMsg(EDomain dest, const std::vector<uint8_t> &msg_pack)
{

    if (msg_pack.empty()) {
        LOG_ERROR << "EINC NO payload, pls check";
        return;
    }

    // if (_state == EincProxyState::LOST) {
    //     LOG_ERROR << "einc is lost, send not work, pls check";
    //     return;
    // }

    const uint8_t msg_id = msg_pack[0];
    std::vector<uint8_t> payload;

    //when payload size = 0, EINC will report error ,so add 0x55 reserved value
    if(msg_pack.size() == 1) {
        payload.push_back(0x55);
    } else {
        payload.assign(msg_pack.begin()+1, msg_pack.end());
    }
    #if 1
    if (63 != msg_id)
    {
        LOG_INFO << "Send EINC Msg: " << "Domain:" << std::to_string(static_cast<uint8_t>(dest)) << "msgid: " << std::to_string(msg_id) ;
        for (auto& data : payload) {
            LOG_INFO << "payload: " << std::to_string(static_cast<int32_t>(data));
        }
    }
    #endif
    if (_state == EincProxyState::OK) {
        _einc_proxy->MethodSendIncDataAsync(static_cast<uint8_t>(dest), LCM_EINC_CHANNEL, msg_id, payload);
        return;
    }

    // einc channel is still pending
    if (_pending_msgs.size() >= _pending_msg_container_size) {
        LOG_ERROR << "einc is still pending, msg size is over " << _pending_msg_container_size << ", will be dropped, pls check";
        return;
    }

    _pending_msgs.push_back({dest, msg_id, payload});
    LOG_INFO << "msg(" << static_cast<uint32_t>(dest) << "," << static_cast<uint32_t>(msg_id) << ") is pending, num:" << _pending_msgs.size();
}

}  // namespace inc
}  // namespace stm


