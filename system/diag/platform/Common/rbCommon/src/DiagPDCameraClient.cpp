#include "DiagPDCameraClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */

namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::pdcamera::OutputQueryPocStatus;
using com::bosch::wave3::pdcamera::OutputQueryGPIOStatus;
using com::bosch::wave3::pdcamera::OutputQueryDumpResult;
using com::bosch::wave3::pdcamera::OutputDumpCameraYuv;
using com::bosch::wave3::pdcamera::OutputDeleteCameraYuv;

std::unique_ptr<com::bosch::wave3::pdcamera::proxy::PdCameraItfProxy> DiagPDCameraClient::m_PdCameraIf_Proxy = nullptr;
std::unique_ptr<com::bosch::wave3::cameratest::proxy::CameraTestItfProxy> DiagPDCameraClient::m_CameraTestIf_Proxy = nullptr;
DiagPDCameraClient::DiagPDCameraClient()
    : DiagBaseClient{}
{
}

DiagPDCameraClient::~DiagPDCameraClient()
{
    if(m_PdCameraIf_Proxy != nullptr)
    {
        m_PdCameraIf_Proxy = nullptr;
    }

    if(m_CameraTestIf_Proxy != nullptr)
    {
        m_CameraTestIf_Proxy = nullptr;
    }
}

bool DiagPDCameraClient::findAndSubscribeToPdCamera() //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "[DiagPDCameraClient] enter findAndSubscribeToPdCamera";
    bool ret{false};

    if (nullptr == m_PdCameraIf_Proxy)
    {
        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("pdcamera");
        #endif
        const auto serviceHandlesResult =
            com::bosch::wave3::pdcamera::proxy::PdCameraItfProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToPdCamera(): Get proxy";
                m_PdCameraIf_Proxy = std::make_unique<com::bosch::wave3::pdcamera::proxy::PdCameraItfProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToPdCamera(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToPdCamera(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToPdCamera(): server has found, not need to find";
    }
    DIAG_LOG_I << "[DiagPDCameraClient] exit findAndSubscribeToPdCamera";
    return ret;
}

bool DiagPDCameraClient::queryPocStatus(PD_CAMERA_POWER_STATUS& status)
{
    bool isSuccess = false;
    if (!findAndSubscribeToPdCamera())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] queryPocStatus() could not find PDCameranterface";
        return isSuccess;
    }
    auto pdPocStatusFuture = m_PdCameraIf_Proxy->QueryPocStatus();
    OutputQueryPocStatus output{};
    if (getFutureResult(output, std::move(pdPocStatusFuture), 20000)) /*PRQA S 3228 ++*/
    {
        status = output.poc;
        isSuccess = true;
        DIAG_LOG_D << "[DiagPDCameraClient] QueryPocStatus res: "
                   << static_cast<uint8_t>(status.CAM_PWR_POC01)
                   << static_cast<uint8_t>(status.CAM_PWR_POC02)
                   << static_cast<uint8_t>(status.CAM_PWR_POC03)
                   << static_cast<uint8_t>(status.CAM_PWR_POC04)
                   << static_cast<uint8_t>(status.CAM_PWR_POC05)
                   << static_cast<uint8_t>(status.CAM_PWR_POC06)
                   << static_cast<uint8_t>(status.CAM_PWR_POC07)
                   << static_cast<uint8_t>(status.CAM_PWR_POC08)
                   << static_cast<uint8_t>(status.CAM_PWR_POC09)
                   << static_cast<uint8_t>(status.CAM_PWR_POC10)
                   << static_cast<uint8_t>(status.CAM_PWR_POC11)
                   << static_cast<uint8_t>(status.CAM_PWR_POC12);
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] PD QueryPocStatus failed";
    }
    return isSuccess;
}

bool DiagPDCameraClient::queryGPIOStatus(PD_CAMERA_GPIO_RESULT& gpioStatus)
{
    bool isSuccess = false;
    if (!findAndSubscribeToPdCamera())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] queryGPIOStatus() could not find PDCameranterface";
        return isSuccess;
    }
    auto gpioStatusFuture = m_PdCameraIf_Proxy->QueryGPIOStatus();
    OutputQueryGPIOStatus outputGpioStatus{};
    if (getFutureResult(outputGpioStatus, std::move(gpioStatusFuture), 20000)) /*PRQA S 3228 ++*/
    {
        gpioStatus = outputGpioStatus.result;
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] getPdCamGpioStatus() QueryGPIOStatus failed";
    }
    return isSuccess;
}

bool DiagPDCameraClient::queryDumpResult(PD_CAMERA_ID cameraId, PD_CAMERA_RESULT& result)
{
    bool isSuccess = false;
    if (!findAndSubscribeToPdCamera())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] queryDumpResult() could not find PDCameranterface";
        return isSuccess;
    }
    auto pdDumpResultFuture = m_PdCameraIf_Proxy->QueryDumpResult(cameraId);
    OutputQueryDumpResult output{};
    if (getFutureResult(output, std::move(pdDumpResultFuture), 20000)) /*PRQA S 3228 ++*/
    {
        result = (output.result);
        isSuccess = true;
        DIAG_LOG_D << "[DiagPDCameraClient] RequestResults() Eol RequestDumpResult res: " << static_cast<uint8_t>(result);
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient]RequestResults() QueryDumpResult failed";
    }
    return isSuccess;
}

bool DiagPDCameraClient::dumpCameraYuv(PD_CAMERA_ID cameraId, PD_CAMERA_RESULT& dump_result, string& path)
{
    bool isSuccess = false;
    if (!findAndSubscribeToPdCamera())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] dumpCameraYuv() could not find PDCameranterface";
        return isSuccess;
    }
    auto pdDumpMasterCameraFuture = m_PdCameraIf_Proxy->DumpCameraYuv(cameraId);
    OutputDumpCameraYuv output{};
    if (getFutureResult(output, std::move(pdDumpMasterCameraFuture), 20000)) /*PRQA S 3228 ++*/
    {
        dump_result = output.result;
        const uint8_t result = static_cast<uint8_t>(dump_result);
        path = static_cast<string>(output.path);
        isSuccess = true;
        DIAG_LOG_D << "[DiagPDCameraClient] DumpCameraInputPattern res: " << result;
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] DumpCameraYuv failed";
    }
    return isSuccess;
}

bool DiagPDCameraClient::deleteCameraYuv(string path, PD_CAMERA_RESULT& delResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeToPdCamera())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] deleteCameraYuv() could not find PDCameranterface";
        return isSuccess;
    }
    auto pdDelMasterCameraFuture = m_PdCameraIf_Proxy->DeleteCameraYuv(std::move(path));
    OutputDeleteCameraYuv output{};
    if (getFutureResult(output, std::move(pdDelMasterCameraFuture), 20000)) /*PRQA S 3228 ++*/
    {
        delResult = output.result;
        const uint8_t result = static_cast<uint8_t>(delResult);
        isSuccess = true;
        DIAG_LOG_D << "[DiagPDCameraClient] deleteCameraYuv res: " << result;
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] deleteCameraYuv failed";
    }
    return isSuccess;
}

bool DiagPDCameraClient::findAndSubscribeToCameraTest() //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "[DiagPDCameraClient] enter findAndSubscribeToCameraTest";
    bool ret{false};

    if (nullptr == m_CameraTestIf_Proxy)
    {
        #ifdef VRTE_R2408
        const ara::com::InstanceIdentifier insIden("1");
        #else
        const ara::com::InstanceIdentifier insIden("CameraTest");
        #endif
        const auto serviceHandlesResult =
            com::bosch::wave3::cameratest::proxy::CameraTestItfProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToCameraTest(): Get proxy";
                m_CameraTestIf_Proxy = std::make_unique<com::bosch::wave3::cameratest::proxy::CameraTestItfProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToCameraTest(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "[DiagPDCameraClient] findAndSubscribeToCameraTest(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "[DiagCameraTestClient] findAndSubscribeToCameraTest(): server has found, not need to find";
    }
    DIAG_LOG_I << "[DiagCameraTestClient] exit findAndSubscribeToCameraTest";
    return ret;
}

bool DiagPDCameraClient::dumpCameraYuv(CAMERA_TEST_ID cameraId, CAMERA_TEST_RESULT& dump_result, string& path)
{
    bool isSuccess = false;
    if (!findAndSubscribeToCameraTest())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] dumpCameraYuv() could not find CameraTestClient";
        return isSuccess;
    }
    auto DumpCameraFuture = m_CameraTestIf_Proxy->DumpCameraYuv(cameraId);
    com::bosch::wave3::cameratest::OutputDumpCameraYuv output{};
    if (getFutureResult(output, std::move(DumpCameraFuture), 20000)) /*PRQA S 3228 ++*/
    {
        dump_result = output.result;
        const uint8_t result = static_cast<uint8_t>(dump_result);
        path = static_cast<string>(output.path);
        isSuccess = true;
        DIAG_LOG_D << "[DiagPDCameraClient] DumpCameraInputPattern res: " << result;
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] DumpCameraYuv failed";
    }
    return isSuccess;
}

void DiagPDCameraClient::GetSerDesPinStatus(std::vector<uint8_t>& status)
{
    if (!findAndSubscribeToCameraTest())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetSerDesPinstatus() could not find CameraTest";
        return;
    }
    auto pinStatusFuture = m_CameraTestIf_Proxy->GetSerDesPinstatus();
    com::bosch::wave3::cameratest::OutputGetSerDesPinstatus output{};
    if (getFutureResult(output, std::move(pinStatusFuture), 20000))  /*PRQA S 3228 ++*/
    {
        status = output.result;
        DIAG_LOG_D << "[DiagPDCameraClient] GetSerDesPinstatus res: " << Diag::bin2hexstr(output.result, true);
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetSerDesPinstatus failed";
    }
}

void DiagPDCameraClient::GetFrameLostInfo(std::vector<CAMERA_TEST_RESULT>& result)
{
    result.clear();
    if (!findAndSubscribeToCameraTest())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetFrameLostInfo() could not find CameraTest";
        return;
    }
    auto resultFuture = m_CameraTestIf_Proxy->GetFrameLostInfo();
    com::bosch::wave3::cameratest::OutputGetFrameLostInfo output{};
    if (getFutureResult(output, std::move(resultFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "[DiagPDCameraClient] GetFrameLostInfo success";
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetFrameLostInfo failed";
    }
}

void DiagPDCameraClient::GetFrameRateInfo(std::vector<CAMERA_TEST_RESULT>& result)
{
    result.clear();
    if (!findAndSubscribeToCameraTest())
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetFrameRateInfo() could not find CameraTest";
        return;
    }
    auto resultFuture = m_CameraTestIf_Proxy->GetFrameRateInfo();
    com::bosch::wave3::cameratest::OutputGetFrameRateInfo output{};
    if (getFutureResult(output, std::move(resultFuture), 20000))  /*PRQA S 3228 ++*/
    {
        result = output.result;
        DIAG_LOG_D << "[DiagPDCameraClient] GetFrameRateInfo success";
    }
    else
    {
        DIAG_LOG_E << "[DiagPDCameraClient] GetFrameRateInfo failed";
    }
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
