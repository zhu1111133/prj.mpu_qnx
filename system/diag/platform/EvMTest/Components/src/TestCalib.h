#include "rb/aradiaggw/calibration_skeleton.h"

using rb::aradiaggw::Outputcalibration;
using rb::aradiaggw::DignoseRequest;

class TestCalib : public rb::aradiaggw::skeleton::CalibrationSkeleton
{
    private:
        TestCalib(const ara::com::InstanceIdentifier& f_instance);
        TestCalib(const TestCalib&) = delete;
        TestCalib& operator=(const TestCalib&) = delete;
    
    public:
        ~TestCalib();
        static TestCalib& getInstance();
        ara::core::Future<Outputcalibration> calibration(const DignoseRequest req) override;
};