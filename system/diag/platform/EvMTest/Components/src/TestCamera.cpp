#include "TestCamera.h"
#include "DiagLog.h"

TestCamera::TestCamera(const ara::com::InstanceIdentifier& f_instance)
    : rb::camera::service::skeleton::CameraDiagInfoSkeleton(f_instance)
{
    DIAG_LOG_I << "TestCamera Construct called";
    try
    {
        this->OfferService();
    }
    catch(...)
    {
        DIAG_LOG_E << "TestCamera: offerService got an excepetion";
    }
}

TestCamera::~TestCamera()
{
    DIAG_LOG_I << "TestCamera Desconstruct called";
    this->StopOfferService();
}

TestCamera& TestCamera::getInstance()
{
    #ifdef VRTE_R2408
    ara::com::InstanceIdentifier cam("1");
    #else
    ara::com::InstanceIdentifier cam("camera");
    #endif
    static TestCamera s_Instance(cam);
    return s_Instance;
}

ara::core::Future<OutputcameraDiagInfo> TestCamera::cameraDiagInfo(const CameraDiagInfoRequest req)
{
    DIAG_LOG_D << "cameraDiagInfo()";
    ara::core::Promise<OutputcameraDiagInfo> promise;
    
    OutputcameraDiagInfo output;
    
    uint8_t request_type = static_cast<uint8_t>(req.type);

    DIAG_LOG_D << "cameraDiagInfo() req.type" << static_cast<uint8_t>(req.type);

    DIAG_LOG_D << "cameraDiagInfo() req.pipelineId" << static_cast<uint8_t>(req.pipelineId);

    DIAG_LOG_D << "cameraDiagInfo() req.pipelineId" << static_cast<uint8_t>(req.chipId);

    DIAG_LOG_D << "cameraDiagInfo() req.pipelineId" << static_cast<uint16_t>(req.address);

    DIAG_LOG_D << "cameraDiagInfo() req.pipelineId" << static_cast<uint8_t>(req.regValue);

    switch (request_type)
    {
    case 0:
        output.ret.assign(13,0x22);
        break;
    case 1:
        output.ret.assign(32,0x32);
        break;
    case 2:
        output.ret.assign(1,0x55);
        break;
    case 3:
        output.ret.assign(1,0xaa);
        break;
    default:
        break;
    }

    promise.set_value(output);
    return promise.get_future();
}
