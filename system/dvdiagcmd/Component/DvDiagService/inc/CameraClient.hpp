#ifndef CAMERA_CLIENT
#define CAMERA_CLIENT

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
#include <iostream>
#include <string.h>
#include <unistd.h>
#include <memory>

class CameraClientImpl;

class CameraClient
{
private:

    std::shared_ptr<CameraClientImpl> mCameraClientImplPtr{nullptr};

public:
    CameraClient();
    /*methods*/

    RESULT SetLedState(const LED_ID led_id, const STATE_OF_LED state);
    STATE_OF_LED GetLedState(const LED_ID led_id);
    RESULT SlayCamera();
    RESULT SetCameraTestPattern(const CAMERA_ID camera_id, const TP_STATE state);
    RESULT ShowCameraOnDisplay(const CAMERA_ID camera_id, const DISPLAY_ID display_id);
    RESULT DumpCameraYuv(const CAMERA_ID camera_id);
    RESULT PullCameraYuv(const string path, const string user_name, const string pass_word, const string sftp_ip, const uint32_t sftp_port);
    RESULT DeleteCameraYuv();
    RESULT CombineAllCamerasToDisplay(const DISPLAY_ID display_id);
    RESULT CombineCameraGroupToDisplay(const CAMERA_GROUP_ID camera_group_id, const DISPLAY_ID display_id);
    RESULT StopCameraPreview(void);
    DUMP_RESULT RequestDumpResult(const CAMERA_ID camera_id);
    PocStatus GetPocStatus(void);
};


#endif // CAMERA_CLIENT
