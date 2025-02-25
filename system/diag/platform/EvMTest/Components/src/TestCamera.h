#ifndef TEST_CAMERA_H
#define TEST_CAMERA_H

#include "rb/camera/service/cameradiaginfo_skeleton.h"

using rb::camera::service::OutputcameraDiagInfo;

class TestCamera : public rb::camera::service::skeleton::CameraDiagInfoSkeleton
{
    private:
        TestCamera(const ara::com::InstanceIdentifier& f_instance);
        TestCamera(const TestCamera&) = delete;
        TestCamera& operator=(const TestCamera&) = delete;
    
    public:
        ~TestCamera();
        static TestCamera& getInstance();
        ara::core::Future<OutputcameraDiagInfo> cameraDiagInfo(const CameraDiagInfoRequest req) override;
};

#endif
