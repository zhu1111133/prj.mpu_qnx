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

#include "DiagUpdateClient.h"
#include "DiagLog.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
namespace diag {
namespace rbcommon {
namespace proxy {

using sw::update::interfaces::OutputReadDataById;
using sw::update::interfaces::OutputWriteDataById;
using sw::update::interfaces::OutputRoutineControl;
using sw::update::interfaces::OutputTransferDataRequest;
using sw::update::interfaces::OutputTransferData;
using sw::update::interfaces::OutputTransferExit;
std::unique_ptr<sw::update::interfaces::proxy::Swdl_InterfaceProxy> DiagUpdateClient::m_update_Proxy = nullptr;

DiagUpdateClient::DiagUpdateClient()
{
    
}

DiagUpdateClient::~DiagUpdateClient()
{
    if(m_update_Proxy != nullptr)
    {
        m_update_Proxy.reset();
    }
}

bool DiagUpdateClient::findAndSubscribeUpdate(void)
{
    bool ret{false};

    if (m_update_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            sw::update::interfaces::proxy::Swdl_InterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_update_Proxy = std::make_unique<sw::update::interfaces::proxy::Swdl_InterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
            }
        }
        else
        {
            ret = false;
        }
    }
    else
    {
        ret = true;
    }
    return ret;
}

bool DiagUpdateClient::ReadDataById(const uint16_t id, std::vector<uint8_t>& data)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] ReadDataById() could not find updateInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagUpdateClient]  ReadDataById()";
    auto dataFuture = m_update_Proxy->ReadDataById(id);
    OutputReadDataById output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
        }
        else
        {
            data.assign(output.data.cbegin(),output.data.cend());
            isSuccess = true;
        }

        DIAG_LOG_D << "ReadDataById res: " << static_cast<uint8_t>(status);
    }
    else
    {
        DIAG_LOG_E << "ReadDataById failed";
    }
    return isSuccess;
}

bool DiagUpdateClient::WriteDataById(const uint16_t id, const std::vector<uint8_t>& data)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] WriteDataById() could not find updateInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagUpdateClient]  WriteDataById()";
    auto dataFuture = m_update_Proxy->WriteDataById(id,std::move(data));
    OutputWriteDataById output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
        }
        else
        {
            isSuccess = true;
        }

        DIAG_LOG_D << "WriteDataById res: " << static_cast<uint8_t>(status);
    }
    else
    {
        DIAG_LOG_E << "WriteDataById failed";
    }
    return isSuccess;
}
bool DiagUpdateClient::RoutineControl(const uint16_t routineId,  const uint8_t ssid,  const std::vector<uint8_t>& indata, std::vector<uint8_t>& outdata)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] RoutineControl() could not find updateInterface";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagUpdateClient]  RoutineControl()";
    auto dataFuture = m_update_Proxy->RoutineControl(routineId,ssid,std::move(indata));
    OutputRoutineControl output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
        }
        else
        {
            outdata.assign(output.data.cbegin(),output.data.cend());
            isSuccess = true;
        }

        DIAG_LOG_D << "RoutineControl res: " << static_cast<uint8_t>(status);
    }
    else
    {
        DIAG_LOG_E << "RoutineControl failed";
    }
    return isSuccess;
}

bool DiagUpdateClient::TransferDataRequest(const uint8_t data_format,  const uint8_t address_and_length_format,  const std::vector<uint8_t>& data)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] TransferDataRequest() could not find updateInterface";
        return isSuccess;
    }
    auto dataFuture = m_update_Proxy->TransferDataRequest(data_format,address_and_length_format,std::move(data));
    OutputTransferDataRequest output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
            DIAG_LOG_E << "TransferDataRequest result is failed";
        }
        else
        {
            isSuccess = true;
        }
    }
    else
    {
        DIAG_LOG_E << "TransferDataRequest failed";
    }
    return isSuccess;
}

bool DiagUpdateClient::TransferData(const std::vector<uint8_t>& transfer_data, std::vector<uint8_t>& outdata)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] TransferData() could not find updateInterface";
        return isSuccess;
    }
    auto dataFuture = m_update_Proxy->TransferData(std::move(transfer_data));
    OutputTransferData output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
            DIAG_LOG_E << "TransferData result is failed";
        }
        else
        {
            outdata.assign(output.outdata.cbegin(),output.outdata.cend());
            isSuccess = true;
        }
    }
    else
    {
        DIAG_LOG_E << "TransferData failed";
    }
    return isSuccess;
}

bool DiagUpdateClient::TransferExit(std::vector<uint8_t>& outdata)
{
    bool isSuccess = false;
    if (!findAndSubscribeUpdate())
    {
        DIAG_LOG_E << "[DiagUpdateClient] TransferExit() could not find updateInterface";
        return isSuccess;
    }
    auto dataFuture = m_update_Proxy->TransferExit();
    OutputTransferExit output;
    if (getFutureResult(output, std::move(dataFuture), 20000)) /*PRQA S 3228 ++*/
    {
        const auto status = output.result;
        if(status != 0)
        {
            isSuccess = false;
            DIAG_LOG_E << "TransferExit result is failed";
        }
        else
        {
            outdata.assign(output.outdata.cbegin(),output.outdata.cend());
            isSuccess = true;
        }
    }
    else
    {
        DIAG_LOG_E << "TransferExit failed";
    }
    return isSuccess;
}

} //namespace proxy
} //namespace rbcommon
} //namespace diag
