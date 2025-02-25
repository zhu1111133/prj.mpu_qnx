#ifndef XCALIB_TRANSFORM_UTILS_H
#define XCALIB_TRANSFORM_UTILS_H

#include "calibration_interface.hpp"
#include "camodocal/camera_models/camera.hpp"
#include "Eigen/Dense"

#define BATCH_PROCESS_TRANSHELPER_CAMERAS                                           \
    TRANSHELPER_FUNC1("front_wide", FRONT_WIDE, SI_SIDE_VIEW_CAMERA_FRONT_WIDE)     \
    TRANSHELPER_FUNC1("nrcs_front", NRCS_FRONT, SI_SURROUND_VIEW_CAMERA_FRONT)      \
    TRANSHELPER_FUNC1("nrcs_left", NRCS_LEFT, SI_SURROUND_VIEW_CAMERA_LEFT)         \
    TRANSHELPER_FUNC1("nrcs_right", NRCS_RIGHT, SI_SURROUND_VIEW_CAMERA_RIGHT)      \
    TRANSHELPER_FUNC1("nrcs_rear", NRCS_REAR, SI_SURROUND_VIEW_CAMERA_REAR)         \
    TRANSHELPER_FUNC1("front_tele", FRONT_TELE, SI_SIDE_VIEW_CAMERA_FRONT_TELE)     \
    TRANSHELPER_FUNC1("front_left", FRONT_LEFT, SI_SIDE_VIEW_CAMERA_FRONT_LEFT)     \
    TRANSHELPER_FUNC1("front_right", FRONT_RIGHT, SI_SIDE_VIEW_CAMERA_FRONT_RIGHT)  \
    TRANSHELPER_FUNC1("rear_left", REAR_LEFT, SI_SIDE_VIEW_CAMERA_REAR_LEFT)        \
    TRANSHELPER_FUNC1("rear_right", REAR_RIGHT, SI_SIDE_VIEW_CAMERA_REAR_RIGHT)     \
    TRANSHELPER_FUNC1("rear", REAR, SI_SIDE_VIEW_CAMERA_REAR)                       \
    TRANSHELPER_FUNC1("roof_front_left", ROOF_FRONT_LEFT, SI_MAX)                   \
    TRANSHELPER_FUNC1("roof_front_right", ROOF_FRONT_RIGHT, SI_MAX)                 \
    TRANSHELPER_FUNC1("add_rear", ADD_REAR, SI_MAX)            \
    TRANSHELPER_FUNC1("bev", BEV, SI_MAX)                      \
    TRANSHELPER_FUNC1("user_define_0", USER_DEFINE_0, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_1", USER_DEFINE_1, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_2", USER_DEFINE_2, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_3", USER_DEFINE_3, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_4", USER_DEFINE_4, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_5", USER_DEFINE_5, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_6", USER_DEFINE_6, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_7", USER_DEFINE_7, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_8", USER_DEFINE_8, SI_MAX)  \
    TRANSHELPER_FUNC1("user_define_9", USER_DEFINE_9, SI_MAX)  \
    

#define BATCH_PROCESS_TRANSHELPER_LIDARS        \
    TRANSHELPER_FUNC2("main_lidar", MAIN, "T_v_l0", SI_MAX)             \
    TRANSHELPER_FUNC2("front_lidar", FRONT, "T_v_l1", SI_FRONT_LIDAR)   \
    TRANSHELPER_FUNC2("left_lidar", LEFT, "T_v_l2", SI_LEFT_LIDAR)      \
    TRANSHELPER_FUNC2("right_lidar", RIGHT, "T_v_l3", SI_RIGHT_LIDAR)

namespace xcalib
{
    /**
     * @brief Enum the types of reference systems. The format and order of type names are as follows
     * 11 cameras coordinate, CAMERA_** (e.g. CAMERA_FRONT_WIDE)
     * 5 lidars coordinate, LIDAR_** (e.g. CAMERA_MAIN)
     * 1 body coordinate, BODY
     * 1 bev pixel coordinate, BEV
     * 11 cameras pixel coordinate, CAMERA_PIXEL_** (e.g. CAMERA_PIXEL_FRONT_WIDE)
     */
    enum class EReferenceFrame: vfc::int32_t
    {
#define TRANSHELPER_FUNC1(a, b, c) CAMERA_##b,          // PRQA S 1034 # can only define here
        BATCH_PROCESS_TRANSHELPER_CAMERAS
#undef TRANSHELPER_FUNC1                                // PRQA S 1035 # can only undefine here
#define TRANSHELPER_FUNC2(a, b, c, d) LIDAR_##b,        // PRQA S 1034 # can only define here
            BATCH_PROCESS_TRANSHELPER_LIDARS
#undef TRANSHELPER_FUNC2                                // PRQA S 1035 # can only undefine here
                BODY,
        BEV,
#define TRANSHELPER_FUNC1(a, b, c) CAMERA_PIXEL_##b,    // PRQA S 1034 # can only define here
        BATCH_PROCESS_TRANSHELPER_CAMERAS
#undef TRANSHELPER_FUNC1                                // PRQA S 1035 # can only undefine here
        UNKNOWN
    };

    constexpr std::uint8_t MAX_POSE_BUFFER_SIZE = 20;
    template <typename T, vfc::int32_t N>
    using Vector = vfc::TFixedVector<T, N>;

    struct CXCalibPoint3f
    {
        CXCalibPoint3f() : m_x(0), m_y(0), m_z(0) {}
        CXCalibPoint3f(vfc::float32_t f_x, vfc::float32_t f_y, vfc::float32_t f_z) : m_x(f_x), m_y(f_y), m_z(f_z) {}
        vfc::float32_t m_x;
        vfc::float32_t m_y;
        vfc::float32_t m_z;
    };

    struct CXCalibQuaternion
    {
        CXCalibQuaternion() : m_x(0.), m_y(0.), m_z(0.), m_w(1.f) {}
        CXCalibQuaternion(vfc::float32_t f_x, vfc::float32_t f_y, vfc::float32_t f_z, vfc::float32_t f_w) : m_x(f_x), m_y(f_y), m_z(f_z), m_w(f_w) {}
        vfc::float32_t m_x;
        vfc::float32_t m_y;
        vfc::float32_t m_z;
        vfc::float32_t m_w;
    };

    struct CXCalibPose
    {
        vfc::uint64_t m_timestamp;
        CXCalibPoint3f m_position;
        CXCalibQuaternion m_orientation;
    };
    using PoseBuffer = Vector<CXCalibPose, MAX_POSE_BUFFER_SIZE>;

    enum class EEULER_ORDER: vfc::int32_t
    {
        XYZ,
        XZY,
        YXZ,
        YZX,
        ZXY,
        ZYX,
    };

    enum class EINTRINSIC_TYPE: vfc::int32_t
    {
        UNKNOWN = -1,
        PINHOLE,
        FISHEYE,
        OCAM,
        MEI,
    };

    std::string getReferenceFrameName(EReferenceFrame f_frame);
    ara_com_gw::SensorId sensorName2SensorId(const char* f_sensor_name);

    xcamodocal::Camera::ModelType getModelTypeInCameraIntrinsic(calibration::CameraIntrinsic f_camera_intrinsic);
    Vector<double, 32> getIntrinsicInCameraIntrinsic(calibration::CameraIntrinsic f_camera_intrinsic);
    Eigen::Matrix4d getExtrinsicInSensorExtrinsic(calibration::SensorExtrinsic f_sensor_extrinsic);

    calibration::CameraIntrinsic getCameraIntrinsicFromCamera(xcamodocal::CameraPtr f_camera);
    calibration::SensorExtrinsic getExtrinsicFromEigen(Eigen::Matrix4d f_body_sensor);
    std::string SensorXxtrinsic2Str(const calibration::SensorXxtrinsic& sensor_xxtrinsic);
    std::string SensorId2Str(const ara_com_gw::SensorId &id);
    std::string CameraModel2Str(const calibration::CameraModel &camera_model);
}
#endif
