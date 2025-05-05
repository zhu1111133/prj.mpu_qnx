#include "DiagCameraClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
/* PRQA S 2976 EOF */
namespace diag {
namespace rbcommon {
namespace proxy {

using rb::camera::service::OutputcameraDiagInfo;

std::unique_ptr<rb::camera::service::proxy::CameraDiagInfoProxy> DiagCameraClient::m_CameraGw_Proxy = nullptr;

DiagCameraClient::DiagCameraClient() = default;

DiagCameraClient::~DiagCameraClient()
{
    if(m_CameraGw_Proxy!=nullptr)
    {
        m_CameraGw_Proxy = nullptr;
    }
}

bool DiagCameraClient::findAndSubscribeToCameraGw() //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "enter findAndSubscribeToCameraGw";
    bool ret{false};

    if (nullptr == m_CameraGw_Proxy)
    {

        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("camera");
        #endif

        const auto serviceHandlesResult =
            rb::camera::service::proxy::CameraDiagInfoProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                DIAG_LOG_I << "findAndSubscribeToCameraGw(): Get proxy";
                m_CameraGw_Proxy = std::make_unique<rb::camera::service::proxy::CameraDiagInfoProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "findAndSubscribeToCameraGw(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "findAndSubscribeToCameraGw(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "findAndSubscribeToCameraGw(): server has found, not need to find";
    }
    DIAG_LOG_I << "exit findAndSubscribeToCameraGw";
    return ret;
}

bool DiagCameraClient::cameraDiagInfo(const uint8_t& request_type, const std::vector<uint8_t>& Request, std::vector<uint8_t>& data)
{
    bool isSuccess{false};

    if(!findAndSubscribeToCameraGw())
    {
        DIAG_LOG_E << "[DiagCameraClient] can not find service : CameraInterface ";
        return isSuccess;
    }

    CameraDiagInfoRequest  camerarequest{};

    const Request_Type type = static_cast<Request_Type> (request_type);
    
    switch (type)
    {
        case Request_Type::CAMERA_LINK_STATUS:
        {
            camerarequest.type = type;
            break;
        }
        case Request_Type::CAMERA_FIRMWARE:
        {
            camerarequest.type = type;
            camerarequest.pipelineId = Request[0];
            break;
        }
        case Request_Type::READ_CAMERA_REG:
        {
            camerarequest.type = type;
            camerarequest.pipelineId = Request[0];
            camerarequest.chipId = static_cast<Chip_ID> (Request[1]);
            camerarequest.address = static_cast<uint16_t> (static_cast<uint16_t>(static_cast<uint16_t>(Request[2]) << 8u) | static_cast<uint16_t>(Request[3]));
            break;
        }
        case Request_Type::WRITE_CAMERA_REG:
        {
            camerarequest.type = type;
            camerarequest.pipelineId = Request[0];
            camerarequest.chipId = static_cast<Chip_ID> (Request[1]);
            camerarequest.address = static_cast<uint16_t> (static_cast<uint16_t>(static_cast<uint16_t>(Request[2]) << 8u) | static_cast<uint16_t>(Request[3]));
            camerarequest.regValue = Request[4];
            break;
        }
        default:
        {
            break;
        }
    }

    auto cameraGwFuture = m_CameraGw_Proxy->cameraDiagInfo(camerarequest);

    OutputcameraDiagInfo output{};

    if(getFutureResult(output, std::move(cameraGwFuture), 20000)) /*PRQA S 3228 ++*/
    {
        if(output.ret.size() == 0)
        {
            DIAG_LOG_E << "output.ret.size is 0"; 
        }
        else
        {
            DIAG_LOG_D << "cameraDiagInfo of res: " << Diag::bin2hexstr(output.ret, true);
            data.assign(output.ret.begin(), output.ret.end());
            isSuccess = true;
        }
    }
    else
    {
        DIAG_LOG_E << "Start() cameraDiagInfo timeout";
    }

    return isSuccess;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
