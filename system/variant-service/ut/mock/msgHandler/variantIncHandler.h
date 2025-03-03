/*
 * @Date         : 2024-03-07 10:53:47
 * @LastEditors  : jiajian.yang@cn.bosch.com
 * @LastEditTime : 2024-03-07 11:27:15
 * @Description  :
 */
/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
#ifndef VARIANTINCHANDLER_H
#define VARIANTINCHANDLER_H

/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/einc/eincinterface_proxy.h"

/* Include ara-libs */
#include "einc_channel.h"
#include "VariantType.h"
#include <ara/log/logger.h> /*PRQA S 1012 EOF*/
#include <vector>
#include <string>
/*PRQA S 2400 EOF #RB_DEVIATION_PJ-W3_qacpp_2400*/
using eincDataCallback_t = std::function<void(IncData data)>;

class variantIncHandler
{
private:
    ara::log::Logger& m_logger;

    // proxy
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;
    /* data */
    int32_t m_incStatus;

    variantIncHandler();

    int32_t init();

    bool findAndSubscribeToEinc();
    void receiveIncMsg();
    void receiveIncStatus();

    void processIncMsg(IncData data);

public:
    ~variantIncHandler() = default;
    static variantIncHandler& getInstance();
    void registDataCallback(const eincDataCallback_t& cbk);

    bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, const std::string& channel = wave3::einc::CHAN_NAME_FM);
    std::vector<eincDataCallback_t> m_cbk_v;
};
#endif
