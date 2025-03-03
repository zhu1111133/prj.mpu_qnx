//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMMAIN_H_INCLUDED
#define NMMAIN_H_INCLUDED

#include <NmConfig.h>
#include <NmStateMachine.h>
#include <UdpClient.h>
#include <UdpServer.h>
#include <ara/core/map.h>
#include <ara/core/vector.h>
#include <memory>
#include <thread>

namespace nm
{

/// @brief: Execute NM main function loop
class CNmMain
{
public:
    CNmMain();
    ~CNmMain();
    // rule of five
    CNmMain(const CNmMain&)            = delete;
    CNmMain(CNmMain&&)                 = delete;
    CNmMain& operator=(const CNmMain&) = delete;
    CNmMain& operator=(CNmMain&&)      = delete;

    /// execute NM main function loop
    void mainLoop();

private:
    /// create Vlan / PN state machine based on the NM configuration
    /// @param f_nmConfig configuration of NM
    static ara::core::Map<uint32_t, ara::core::Vector<std::shared_ptr<CNmStateMachine>>>
        createServiceInstanceIdStateMachineMap(CNmConfig& f_nmConfig);

    /// print log of the channel config
    /// @param f_nmConfig configuration of NM
    static void printLog(const CNmChannelConfig& f_config);

    /// print log of the partial network config
    /// @param f_nmConfig configuration of NM
    static void printLog(const CNmPartialStateMachineConfig& f_config);

    /// Creates UDP client and server threads for each channel.
    /// @param f_config Nm configuration instance
    /// @return result (true: success, false: failure)
    bool startUdpCommunication(CNmConfig& f_config);

    /// Clears and terminates UDP client and server threads for each channel.
    void stopUdpCommunication();

private:
    ara::core::Vector<std::unique_ptr<CUdpClient>> m_udpClients;
    ara::core::Vector<std::unique_ptr<CUdpServer>> m_udpServers;
};

} // namespace nm

#endif