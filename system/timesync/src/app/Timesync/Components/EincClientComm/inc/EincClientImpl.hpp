/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef EINCCLIENTIMPL_HPP
#define EINCCLIENTIMPL_HPP

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Winterference-size"
#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#pragma GCC diagnostic pop

#include <vector>
#include <functional>

namespace com{
namespace bosch{
namespace timesync{

/*
EINC method: arguments as follow
dest:
    0 - Self
    1 - MasterSoc
    2 - MasterMcu
    3 - SlaveSoc
    4 - SlaveMcu
msg_id:
    Distinguish messages in one service. Different services may have same msg_id.
    The communication parts(orin APP and TC397 APP) from both sides define the msg_id. EINC knows nothing about it.
*/
constexpr uint8_t DESTINATION_TO_MASTERMCU = 0x02;
constexpr uint8_t DESTINATION_TO_SLAVEMCU = 0x04;

const std::string TIMESYNC_CHANNEL = "TimingSync";
const std::string INST_IDENTIFIER_TIMESYNC = "113";

class EincClientImpl
{
public:
    EincClientImpl();
    ~EincClientImpl()=default;

    /**
     * @description: send cameraprovider info to MCU
     * @param {uint8_t} des:master or slave
     * @param {uint8_t} msgId:distinguish different messages in one service
     * @param {vector<uint8_t>} vecData:payload
     * @return {bool} request success(true) or failure
     */
    bool sendReqToEinc(uint8_t des, uint8_t msgId, const std::vector<uint8_t>& vecData = std::vector<uint8_t>{0});

    void setOnHandleDataCb(const std::function<void(const std::vector<uint8_t>&)>& cb);

    bool stop() const;

private:
    /**
     * @description : FindService and proxy instantiation
     * @return       {bool} true:success false:fail
     */
    bool initEincService();


    /**
     * @description: wrapper einc method
     */
    bool callEincToMcu(uint8_t des, uint8_t msgId, const std::vector<uint8_t>& vecData);

     /**
     * @description : receive einc msg subscribed
     * @return       {void}
     */
    void receiveIncMsg();

    /**
     * @description: handle einc data from msg subscribed
     * @param {IncData} data : as below struct
     * struct IncData {
            uint8_t origin; // 0 - Invalid  1- MasterSoc   2 - MasterMcu   3 - SlaveSoc   4 - SlaveMcu
            string channel;
            int32_t msg_status;
            uint8_t msg_id;
            vector_uint8_t msg_data;
        };
     * @return {void}
     */
    void processIncMsg(const IncData& data);

private:
    ara::log::Logger& mLogger;
    // proxy
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;
    std::function<void(const std::vector<uint8_t>&)> m_handleDataCb;

};

}
}
}

#endif
