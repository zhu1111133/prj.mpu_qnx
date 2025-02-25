/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef DIAGUPDATACLIENT_H__
#define DIAGUPDATACLIENT_H__
#include "sw/update/interfaces/swdl_interface_proxy.h"

namespace diag
{
namespace rbcommon
{
namespace proxy
{
class DiagUpdateClient
{
private:
    static std::unique_ptr<sw::update::interfaces::proxy::Swdl_InterfaceProxy> m_update_Proxy;
    DiagUpdateClient();
    ~DiagUpdateClient();
    DiagUpdateClient(const DiagUpdateClient &copy) = delete;
    DiagUpdateClient &operator=(const DiagUpdateClient &assign) = delete;
    bool findAndSubscribeUpdate(void);
public:
    static DiagUpdateClient& getInstance()
    {
        static DiagUpdateClient instance;
        return instance;
    }

    bool ReadDataById(const uint16_t id, std::vector<uint8_t>& data);
    bool WriteDataById(const uint16_t id, const std::vector<uint8_t>& data);
    bool RoutineControl(const uint16_t routineId,  const uint8_t ssid,  const std::vector<uint8_t>& indata, std::vector<uint8_t>& outdata);
    bool TransferDataRequest(const uint8_t data_format,  const uint8_t address_and_length_format,  const std::vector<uint8_t>& data);
    bool TransferData(const std::vector<uint8_t>& transfer_data, std::vector<uint8_t>& outdata);
    bool TransferExit(std::vector<uint8_t>& outdata);
};
} //namespace proxy
} //namespace rbcommon
} //namespace diag
#endif
