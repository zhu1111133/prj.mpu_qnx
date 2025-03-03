#include "DiagPDCameraHandlers.h"
#include "DiagLCMClient.h"
#include "DiagLog.h"
#include "DiagPDCameraClient.h"
#include "DiagType.h"
#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <csignal>
#include <cstdlib>

namespace Diag {
namespace MDiag {
namespace PDCamera {

using diag::rbcommon::proxy::DiagPDCameraClient;
using diag::rbcommon::proxy::DiagLCMClient;

class ShellExecutor {
private:
    FILE* pipe;       // Pointer to the pipe

    pid_t pid;        // Process ID of the shell command
public:
    ShellExecutor() : pipe{nullptr}, pid{0} {}

    // Delete copy constructor and copy assignment operator
    ShellExecutor(const ShellExecutor&) = delete;
    ShellExecutor& operator=(const ShellExecutor&) = delete;


    // Move constructor
    ShellExecutor(ShellExecutor&& other) noexcept : pipe{other.pipe}, pid{other.pid} {
        other.pipe = nullptr;  // Reset the source object
        other.pid = 0;
    }

    // Move assignment operator
    ShellExecutor& operator=(ShellExecutor&& other) noexcept {
        if (this != &other) {
            cleanup();          // Free existing resources
            pipe = other.pipe;  // Transfer ownership
            pid = other.pid;
            other.pipe = nullptr;
            other.pid = 0;
        }
        return *this;
    }

    // Function to execute the shell command
    bool runCommand(const std::string& cmd) {
        // Use popen() to run the shell command
        pipe = popen((cmd + " & echo $!").c_str(), "r");
        if (pipe == nullptr) {
            DIAG_LOG_E << "Failed to run shell command!";
            return false;
        }

        // Read the PID from the output
        char buffer[128];
        if (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            pid = std::stoi(std::string(buffer));  // Convert the string to pid_t
            DIAG_LOG_D << "Shell command is running with PID: " << pid;
            return true;
        } else {
            DIAG_LOG_E << "Failed to capture PID!";
            std::ignore = pclose(pipe);  // Close the pipe on failure
            pipe = nullptr;
            return false;
        }
    }

    // Function to kill the process
    void killProcess() {
        if (pid > 0) {
            if (kill(pid, SIGKILL) == 0) {
                DIAG_LOG_D << "Process killed successfully.";
            } else {
                DIAG_LOG_E << "Failed to kill the process.";
            }
        }
    }

    // Function to clean up by closing the pipe and reaping the process
    void cleanup() {
        if (nullptr != pipe) {
            std::ignore = pclose(pipe);
            pipe = nullptr;
            DIAG_LOG_E << "Pipe closed and cleaned up.";
        }
    }

    // Destructor to ensure proper cleanup
    ~ShellExecutor() {
        cleanup();
    }
};

static ShellExecutor shellExecutor;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartDumpCamera)
{
    int32_t retCode = eDiaResult::DIA_SUCCESS;
    DIAG_LOG_V << "----[DiagPDCameraHandlers] StartDumpCamera --";
    if (vendor_request.size() < 1)
    {
        retCode = eDiaResult::DIA_FAILED;
        DIAG_LOG_I << "[DiagPDCameraHandlers] StartDumpCamera failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }

    const CAMERA_TEST_ID l_CameraId = static_cast<CAMERA_TEST_ID>(vendor_request[0]);
    CAMERA_TEST_RESULT result = CAMERA_TEST_RESULT::SUCCESS;
    string path;
    const auto isSuccess = DiagPDCameraClient::getInstance().dumpCameraYuv(l_CameraId, result, path);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagPDCameraHandlers] StartDumpCamera failed";
        retCode = eDiaResult::DIA_FAILED;
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(result));
        std::ignore = vendor_response.insert(vendor_response.end(), path.cbegin(), path.cend());
        DIAG_LOG_I << "[DiagPDCameraHandlers] StartDumpCamera successfully";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(RequestDumpCameraResult)
{
    constexpr int32_t retCode = eDiaResult::DIA_SUCCESS;
    vendor_response.push_back(0x00);
    DIAG_LOG_V << "----[DiagPDCameraHandlers] RequestDumpCameraResult --";
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadCameraGPIOStatus)
{
    int32_t retCode = eDiaResult::DIA_SUCCESS;
    DIAG_LOG_V << "----[DiagPDCameraHandlers] ReadCameraGPIOStatus --";
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    bool isSuccess = DiagLCMClient::getInstance().getSystemMode(mode);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLCMClient] getSystemMode failed";
        retCode = eDiaResult::DIA_FAILED;
        return retCode;
    }
    if (static_cast<uint8_t>(ara::sm::SysModeType::kSysModeDV) == mode)
    {
        DIAG_LOG_E << "[DiagPDCameraHandlers] Read() cam gpio is not suppported in dv mode";
        retCode = eDiaResult::DIA_FAILED;
        return retCode;
    }
    PD_CAMERA_GPIO_RESULT gpioStatus;
    isSuccess = DiagPDCameraClient::getInstance().queryGPIOStatus(gpioStatus);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagPDCameraHandlers] ReadCameraGPIOStatus failed";
        retCode = eDiaResult::DIA_FAILED;
    }
    else
    {
        if ((PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_ser1_pd) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_ser2_pd) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des2_err_local0) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des2_err_local1) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des2_err_local2) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des2_err_local3) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des0_lock) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des1_lock) || (PD_GPIO_TYPE::UNDEFINED == gpioStatus.soc1_des2_lock))
        {
            DIAG_LOG_E << "[DiagPDCameraHandlers] ReadCameraGPIOStatus failed";
            retCode = eDiaResult::DIA_FAILED;
        }
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_ser1_pd));         // MAX96717_PD01
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_ser2_pd));         // MAX96717_PD02
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des2_err_local0)); // SOC1_C-PHY2_CTRL_1V8:ERRB_LOCAL0
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des2_err_local1)); // SOC1_C-PHY2_CTRL_1V8:ERRB_LOCAL1
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des2_err_local2)); // SOC1_C-PHY2_CTRL_1V8:ERRB_LOCAL2
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des2_err_local3)); // SOC1_C-PHY2_CTRL_1V8:ERRB_LOCAL3
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des0_lock));       // SOC1_C-PHY0-LOCK
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des1_lock));       // SOC1_C-PHY1_LOCK
        vendor_response.push_back(static_cast<uint8_t>(gpioStatus.soc1_des2_lock));       // SOC1_C-PHY2_LOCK
        DIAG_LOG_I << "[DiagPDCameraHandlers] ReadCameraGPIOStatus successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadCameraPowerStatus)
{
    int32_t retCode = eDiaResult::DIA_SUCCESS;
    DIAG_LOG_V << "----[DiagPDCameraHandlers] ReadCameraPowerStatus --";
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    bool isSuccess = DiagLCMClient::getInstance().getSystemMode(mode);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagLCMClient] getSystemMode failed";
        retCode = eDiaResult::DIA_FAILED;
        return retCode;
    }
    if (static_cast<uint8_t>(ara::sm::SysModeType::kSysModeDV) == mode)
    {
        DIAG_LOG_E << "[DiagPDCameraHandlers] Read() cam power status is not suppported in dv mode";
        retCode = eDiaResult::DIA_FAILED;
        return retCode;
    }
    PD_CAMERA_POWER_STATUS pocStatus;
    isSuccess = DiagPDCameraClient::getInstance().queryPocStatus(pocStatus);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagPDCameraHandlers] ReadCameraPowerStatus failed";
        retCode = eDiaResult::DIA_FAILED;
    }
    else
    {
        if ((PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC01) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC02) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC03) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC04) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC05) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC06) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC07) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC08) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC09) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC10) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC11) || (PD_POWER_TYPE::UNDEFINED == pocStatus.CAM_PWR_POC12))
        {
            DIAG_LOG_E << "[DiagPDCameraHandlers] ReadCameraPowerStatus failed";
            retCode = eDiaResult::DIA_FAILED;
        }
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC01));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC02));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC03));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC04));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC05));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC06));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC07));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC08));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC08));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC10));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC11));
        vendor_response.push_back(static_cast<uint8_t>(pocStatus.CAM_PWR_POC12));
        DIAG_LOG_I << "[DiagPDCameraHandlers] ReadCameraPowerStatus successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartRouteAllCameraToDisplay)
{
    int32_t retCode = eDiaResult::DIA_SUCCESS;

    if(vendor_request.size() < 2)
    {
        retCode = eDiaResult::DIA_FAILED;
        DIAG_LOG_I << "[DiagPDCameraHandlers] StartRouteAllCameraToDisplay failed for vendor_request invalid :size() < 2";
        return retCode;
    }

    const auto camera_group_id = vendor_request[0];
    const auto display_id = vendor_request[1];

    DIAG_LOG_D << "camera_group_id:" << camera_group_id;
    DIAG_LOG_D << "display_id:" << display_id;
    if(display_id == 0)
    {
        // Run the shell jetour cmd
        if (shellExecutor.runCommand("/bin/bash /opt/app/camera/bin/camera_test.sh -b 2 -s")) {
            // Sleep to simulate the script running
            DIAG_LOG_D << "run Command Success";
            std::ignore = sleep(5);

            vendor_response.push_back(0x00);
        }
        else
        {
            DIAG_LOG_E << "run Command Failed" ;
            retCode = eDiaResult::DIA_FAILED;
        }
    }
    else
    {
        // Run the shell platform cmd
        if (shellExecutor.runCommand("/bin/bash /opt/app/camera/bin/camera_test.sh -s")) {
            // Sleep to simulate the script running
            DIAG_LOG_D << "run Command Success";
            std::ignore = sleep(5);

            vendor_response.push_back(0x00);
        }
        else
        {
            DIAG_LOG_E << "run Command Failed" ;
            retCode = eDiaResult::DIA_FAILED;
        }
    }

    shellExecutor.killProcess();
    shellExecutor.cleanup();

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopRouteAllCameraToDisplay)
{
    int32_t retCode = eDiaResult::DIA_SUCCESS;

    if (shellExecutor.runCommand("/bin/bash /opt/app/camera/bin/camera_test.sh -k")) {
        // Sleep to simulate the script running
        DIAG_LOG_D << "run Command Success";
 
        std::ignore = sleep(5);

        vendor_response.push_back(0x00);
    }
    else
    {
        DIAG_LOG_E << "run Command Failed" ;
        retCode = eDiaResult::DIA_FAILED;
    }
   
    shellExecutor.killProcess();
    shellExecutor.cleanup();

    return retCode;
}

} // namespace PDCamera
} // namespace MDiag
} // namespace Diag
