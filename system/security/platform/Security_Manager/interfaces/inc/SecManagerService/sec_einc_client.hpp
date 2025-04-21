/************************************************************************
 * FILE         : sec_einc_client.hpp
 * SW-COMPONENT : EINC
 * DESCRIPTION  : einc client for security
 * AUTHOR       : hu.zhang5@cn.bosch.com
 *
 * COPYRIGHT    : (c)2024 Robert Bosch GmbH, Hildesheim
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 ***********************************************************************/

#ifndef SECURITY_MANAGER_SEC_EINC_CLIENT
#define SECURITY_MANAGER_SEC_EINC_CLIENT

#include "SecMLog.h"

#include "com/bosch/wave3/einc/eincinterface_proxy.h"

#include <cstdint>
#include <vector>
#include <mutex>
#include <memory>
#include <future>
#include <chrono>
#include <condition_variable>

namespace SecManager {

/*
EINC method: arguments as follow
dest:
0 - INVALID
1 - MasterSoc
2 - MasterMcu

msg_id:
Distinguish messages in one service. Different services may have same msg_id.
The communication parts(orin APP and TC397 APP) from both sides define the
msg_id. EINC knows nothing about it.
*/

constexpr uint8_t DESTINATION_TO_MASTERMCU = 0x02;
constexpr uint8_t DESTINATION_TO_TC377 = 0x03;

const std::string SECURITY_CHANNEL = "LifeCycle";
const std::string INST_IDENTIFIER_SECURITY = "109";

enum class SecServiceIncOperatorTypeId : uint8_t {
    SECSERVICE_INC_LIFECYCLE_READ_REQUEST = 0,
    SECSERVICE_INC_LIFECYCLE_READ_RESPONSE,
    SECSERVICE_INC_LIFECYCLE_WRITE_REQUEST,
    SECSERVICE_INC_LIFECYCLE_WRITE_RESPONSE,
    SECSERVICE_INC_RB_SA_SEED_REQUEST,
    SECSERVICE_INC_RB_SA_SEED_RESPONSE,
    SECSERVICE_INC_RB_SA_KEY_VERIFY_REQUEST,
    SECSERVICE_INC_RB_SA_KEY_VERIFY_RESPONSE,
    SECSERVICE_INC_CUSTOMER_SA_SEED_REQUEST,
    SECSERVICE_INC_CUSTOMER_SA_SEED_RESPONSE,
    SECSERVICE_INC_CUSTOMER_SA_KEY_VERIFY_REQUEST,
    SECSERVICE_INC_CUSTOMER_SA_KEY_VERIFY_RESPONSE,
    SECSERVICE_INC_KEY_STORE_KEY_INJECT_REQUEST,
    SECSERVICE_INC_KEY_STORE_KEY_INJECT_RESPONSE,
    SECSERVICE_INC_GET_KEY_STORE_STATUS_REQUEST,
    SECSERVICE_INC_GET_KEY_STORE_STATUS_RESPONSE,
    SECSERVICE_INC_TC377_LIFECYCLE_WRITE_REQUEST = 0x60,
    SECSERVICE_INC_TC377_LIFECYCLE_WRITE_RESPONSE,
    SECSERVICE_INC_TC377_LIFECYCLE_READ_REQUEST,
    SECSERVICE_INC_TC377_LIFECYCLE_READ_RESPONSE,
    SECSERVICE_INC_SET_RPA_KEY_REQUEST,
    SECSERVICE_INC_SET_RPA_KEY_RESPONSE,
    SECSERVICE_INC_GET_RPA_KEY_STATUS_REQUEST,
    SECSERVICE_INC_GET_RPA_KEY_STATUS_RESPONSE,
    SECSERVICE_INC_SET_JTAG_PFLASH_PASSWORD_REQUEST,
    SECSERVICE_INC_SET_JTAG_PFLASH_PASSWORD_RESPONSE,
    SECSERVICE_INC_GET_JTAG_PFLASH_STATUS_REQUEST,
    SECSERVICE_INC_GET_JTAG_PFLASH_STATUS_RESPONSE,
    SECSERVICE_INC_CHECK_HSM_STATUS_REQUEST,
    SECSERVICE_INC_CHECK_HSM_STATUS_RESPONSE,
    SECSERVICE_INC_OPERATOR_NUMBER = 0xFF,
};

class SecEincClient {
 public:
    SecEincClient();
    ~SecEincClient() = default;

    SecEincClient(const SecEincClient &) = delete;
    SecEincClient &operator=(const SecEincClient &) = delete;
    SecEincClient(SecEincClient &&) = delete;
    SecEincClient &operator=(SecEincClient &&) = delete;
    /**
     * @brief: send request to MCU
     * @param des:mcu or soc
     * @param msg_id:distinguish different messages in one service
     * @param req_data:payload
     * @return request success(0) or failure
     */
    uint32_t SendSyncReqToEinc(uint8_t des, uint8_t msg_id,
                               const std::vector<uint8_t> &req_data,
                               std::vector<uint8_t> &resp_data);

    /**
     * @brief : FindService and proxy instantiation
     * @return  true:success false:fail
     */
    bool InitEincService();

    /**
     * @brief : receive einc msg subscribed
     */
    void ReceiveIncMsg();

    /**
     * @brief: handle einc data from msg subscribed
     * @param data : as below struct
     * struct IncData {
            uint8_t origin; string channel; int32_t msg_status; uint8_t msg_id;
            vector_uint8_t msg_data;
        };
     */
    void ProcessIncMsg(const IncData &data);

    /**
     * @brief: Get Einc Singleton
     */
    static SecEincClient &GetSecEincInstance();

    /**
     * @brief: Stop Einc Connection
     */
    void Stop();

 private:
    // ara::log::Logger &sec_logger_;
    std::mutex mtx_;
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy>
        einc_proxy_;
    std::tuple<uint8_t, uint8_t, std::vector<uint8_t>> response_data_;
    std::condition_variable cv_;
};

}  // namespace SecManager
#endif
