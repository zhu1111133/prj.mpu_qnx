#include "sec_einc_client.hpp"

namespace SecManager {

SecEincClient::SecEincClient()
    : mtx_(), einc_proxy_(nullptr),
      response_data_(-1, -1, std::vector<uint8_t>()), cv_() {
    SECM_LOG_I() << "Init SecEincClient.";
}

void SecEincClient::Stop() {
    if (nullptr != einc_proxy_) {
        einc_proxy_->EventIncData.Unsubscribe();
        einc_proxy_->EventIncStatus.Unsubscribe();
        std::ignore = einc_proxy_->EventIncData.UnsetReceiveHandler();
        std::ignore = einc_proxy_->EventIncStatus.UnsetReceiveHandler();
        einc_proxy_.reset();
    }
}

bool SecEincClient::InitEincService() {
    bool ret = true;
    if (einc_proxy_) {
        SECM_LOG_I() << "service has found, not need initiation";
        return ret;
    }

    const ara::com::InstanceIdentifier instance_id(INST_IDENTIFIER_SECURITY);
    const auto handle_ret =
        com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(
            instance_id);
    if (handle_ret.HasValue()) {
        auto service_handles = handle_ret.Value();
        if (0 != service_handles.size()) {
            einc_proxy_ = std::make_unique<
                com::bosch::wave3::einc::proxy::EincInterfaceProxy>(
                service_handles[0U]);

            std::ignore = einc_proxy_->EventIncData.Subscribe(1);
            std::ignore = einc_proxy_->EventIncData.SetReceiveHandler(
                static_cast<ara::com::EventReceiveHandler>(
                    std::bind(&SecEincClient::ReceiveIncMsg, this)));
            ret = true;
            SECM_LOG_I() << "bind einc server";
        } else {
            ret = false;
            SECM_LOG_W() << "einc server list is 0";
        }
    } else {
        ret = false;
        SECM_LOG_W() << "einc server not found";
    }

    return ret;
}

uint32_t SecEincClient::SendSyncReqToEinc(uint8_t des, uint8_t msg_id,
                                          const std::vector<uint8_t> &req_data,
                                          std::vector<uint8_t> &resp_data) {
    uint32_t ret = 1;
    uint8_t operator_id = 0xff;
    uint8_t response_status = 1;
    std::unique_lock<std::mutex> msg_lock(mtx_);

    if (einc_proxy_ == nullptr) {
        std::ignore = InitEincService();
    }
    if (einc_proxy_) {
        SECM_LOG_I() << "send message to einc server, message id:(" << msg_id
                     << ") payload size (" << req_data.size() << ")";

        einc_proxy_->MethodSendIncDataAsync(des, SECURITY_CHANNEL, msg_id,
                                            req_data);

        if (cv_.wait_for(msg_lock, std::chrono::seconds(1)) !=
            std::cv_status::timeout) {

            std::vector<uint8_t> temp_vec;
            std::tie(operator_id, response_status, temp_vec) = response_data_;
            SECM_LOG_I() << "request operator id: (" << msg_id
                         << ") response operator id: (" << operator_id
                         << ") einc status: (" << response_status
                         << ") response status: ("
                         << ((temp_vec.size() != 0) ? temp_vec.at(0) : 0xff)
                         << ")";
            resp_data = temp_vec;
            ret = (msg_id + 1 == operator_id) ? 0 : 1;
        }
        msg_lock.unlock();

    } else {
        SECM_LOG_W() << "einc_proxy_ NULL";
    }
    SECM_LOG_I() << "einc_proxy_ return";
    return ret;
}

void SecEincClient::ReceiveIncMsg() {
    SECM_LOG_D() << "Receive message from EINC!";
    const auto result = einc_proxy_->EventIncData.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncData> &l_samples) {
            ProcessIncMsg(*l_samples);
        });

    if (!result.HasValue()) {
        SECM_LOG_W() << "No Inc data samples received!";
    }
}

void SecEincClient::ProcessIncMsg(const IncData &data) {
    {
        const std::lock_guard<std::mutex> guard(mtx_);
        SECM_LOG_W() << "processIncMsg channel =" << data.channel
                     << " msg_id =" << data.msg_id
                     << " msg size =" << data.msg_data.size()
                     << " msg_status = " << data.msg_status;
        if (data.msg_status != 0) {
            response_data_ = std::make_tuple(data.msg_id, data.msg_status,
                                             std::vector<uint8_t>{0xff});
            SECM_LOG_E() << "einc event error!";
        } else {
            response_data_ = std::make_tuple(data.msg_id, data.msg_status,
                                             data.msg_data);
        }
    }
    cv_.notify_one();
}

SecEincClient &SecEincClient::GetSecEincInstance() {
    static SecEincClient sec_einc_instance_;
    return sec_einc_instance_;
}
}  // namespace SecManager
