/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */
#ifndef PDCAMERACLIENT_H_INCLUDED
#define PDCAMERACLIENT_H_INCLUDED

#include <iostream>
#include <unistd.h>
#include <string>
#include <vector>
#include <atomic>
#include <chrono>
#include <csignal> /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <thread>

#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "ara/log/logger.h"
#include "ara/runtime.h"


#include "com/bosch/wave3/cameratest/cameratestitf_proxy.h"
namespace cm
{

class CameraClient
{

private:
    ara::log::Logger &myLogger;
    std::unique_ptr<com::bosch::wave3::cameratest::proxy::CameraTestItfProxy> m_camera_Proxy = nullptr;

public:
    CameraClient();
        /*methods*/
    uint8_t DumpCameraYuv(const CAMERA_TEST_ID camera_id);
    int32_t GetSerDesPinstatus();
    int32_t GetFrameLostInfo();
    int32_t GetFrameRateInfo();
};
}
#endif //PDCAMERACLIENT_H_INCLUDED
