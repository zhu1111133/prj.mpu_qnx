//======================================================================================================================
//  C O P Y R I G H T
//----------------------------------------------------------------------------------------------------------------------
/// \copyright (C) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
//======================================================================================================================
//  P R O J E C T    I N F O R M A T I O N
//----------------------------------------------------------------------------------------------------------------------
//       Projectname: WAVE3
//  Target system(s):
//       Compiler(s): C++11 compliant
//======================================================================================================================
//  N O T E S
//----------------------------------------------------------------------------------------------------------------------
//  Notes:
//======================================================================================================================
//  I N I T I A L    A U T H O R    I D E N T I T Y
//----------------------------------------------------------------------------------------------------------------------
//        Name: XC-DX/PJ-W3-PER3 Developer
//  Department: XC-DX/PJ-W3-PER3
//======================================================================================================================
/// \swcomponent xloc
/// \file  transform_interface.hpp
/// \brief an interface to use calibration result
//======================================================================================================================
//  C H A N G E    L O G
//----------------------------------------------------------------------------------------------------------------------
//  Version    Author        Description
//  V0.1       Zhang Yichi   Inital version.
//======================================================================================================================

#ifndef XCALIB_TRANSFORM_INTERFACE_H
#define XCALIB_TRANSFORM_INTERFACE_H

// #include "vfc/container/vfc_fixedvector.hpp"
// #include "camodocal/camera_models/camera.hpp"
// #include "transform_utils/transform_utils.hpp"
#include "calibration_interface.hpp"
// #include "opencv2/core/core.hpp"
// #include "Eigen/Dense"

/*! \file transform_interface.h */

namespace xcalib
{
    /**
     * @brief Storage location of calibration files, generally contains all or part of the following calibration files
     * Camera calibration results
     * ------front_wide.yaml
     * ------nrcs_front.yaml
     * ------nrcs_left.yaml
     * ------nrcs_right.yaml
     * ------nrcs_rear.yaml
     * ------front_tele.yaml
     * ------front_left.yaml
     * ------front_right.yaml
     * ------rear_left.yaml
     * ------rear_right.yaml
     * ------rear.yaml
     * Lidar calibration results
     * ------lidar_to_vehicle_extrinsic.yaml
     */
    class CTransformInterface
    {
    public:
        /**
         * @brief Get unique instance object
         *
         * @return CTransformInterface&
         */
        static CTransformInterface &getInstance()
        {
            static CTransformInterface instance;
            return instance;
        }

        /**
         * @brief load param from f_folder_path
         *
         * @param f_folder_path
         */
        void initialize(const char *f_folder_path);

        /**
         * @brief Convert points from one reference system to another
         * support convertion:
         * 1. point in 3d coordinate (camera/lidar/body)
         * 2. point from 3d coordinate (camera/lidar/body) to camera pixel
         * 3. point from 3d coordinate (camera/lidar/body) to bev
         * 4. point from camera pixel to itself camera normalized sphere
         * 5. point from camera pixel to bev
         * 6. point from bev to 3d coordinate (camera/lidar/body)
         * 7. point from bev to camera pixel
         *
         * Be careful:
         * 1. if f_dst_frame is camera pixel, point back of camera may project to pixel
         * 2. if f_dst_frame is camera pixel or bev, don't judge if f_dst_point is on image
         * 3. if f_src_frame is 3d coordinate, f_dst_frame is bev, will get f_src_point vertical projection point
         *
         * @param f_src_frame Current reference of the point
         * @param f_dst_frame Target reference of the point
         * @param f_src_point point in f_src_frame
         * @param f_dst_point point in f_dst_frame
         * @return true success
         * @return false fail
         */
        // bool convertPoint(EReferenceFrame f_src_frame, EReferenceFrame f_dst_frame,
        //                     const Eigen::Vector3d &f_src_point, Eigen::Vector3d &f_dst_point);
        /**
         * @brief Batch form of ConvertPoint
         *
         * @param f_src_frame Current reference of the point
         * @param f_dst_frame Target reference of the point
         * @param f_src_points point in f_src_frame
         * @param f_dst_points point in f_dst_frame
         * @return true success
         * @return false fail
         */
        // template <vfc::int32_t N>
        // bool convertPoints(EReferenceFrame f_src_frame, EReferenceFrame f_dst_frame,
        //                     const Vector<Eigen::Vector3d, N> &f_src_points, Vector<Eigen::Vector3d, N> &f_dst_points)
        // {
        //     for (vfc::int32_t i = 0; i < N; i++)
        //     {
        //         convertPoint(f_src_frame, f_dst_frame, f_src_points[i], f_dst_points[i]);
        //     }
        //     return true;
        // }
        /**
         * @brief Get extrinsic from f_src_frame to f_dst_frame, dont support BEV and CAMERA_PIXEL type
         * 
         * @param f_src_frame Current reference
         * @param f_dst_frame Target reference
         * @param f_order euler angle order
         * @param f_euler in the order of f_order
         * @param f_translation in the order of trans_x, trans_y, trans_z
         * @return true success
         * @return false fail
         */
        // bool getTransform(EReferenceFrame f_src_frame, EReferenceFrame f_dst_frame, const EEULER_ORDER& f_order,
        //                     Eigen::Vector3d &f_euler, Eigen::Vector3d &f_translation);
        /**
         * @brief Get extrinsic from f_src_frame to f_dst_frame, dont support BEV and CAMERA_PIXEL type
         *
         * @param f_src_frame Current reference
         * @param f_dst_frame Target reference
         * @param f_transform extrinsic
         * @return true success
         * @return false fail
         */
        // bool getTransform(EReferenceFrame f_src_frame, EReferenceFrame f_dst_frame, Eigen::Matrix4d &f_transform);
        /**
         * @brief According to localization buffer, compute at f_time_stamp, f_dst_frame's pose in local
         *
         * @param f_local_pose localization buffer
         * @param f_time_stamp target time
         * @param f_dst_frame target coordinate
         * @param f_transform target pose in local
         * @return true success
         * @return false fail
         */
        // bool getSensorPose(PoseBuffer f_local_pose, vfc::uint64_t f_time_stamp, EReferenceFrame f_dst_frame, Eigen::Matrix4d &f_transform);
        /**
         * @brief Get the Camera Intrinsic object
         * 
         * @param f_frame camera coordinate
         * @param f_intrinsic fixed length = 32, parameters are sorted by convention
         * @return EINTRINSIC_TYPE return UNKNOWN means fail
         */
        // EINTRINSIC_TYPE getCameraIntrinsic(EReferenceFrame f_frame, Vector<double, 32> &f_intrinsic);
        /**
         * @brief create user define camera
         * 
         * @param f_model_type user camera intrinsic type
         * @param f_intrinsic user camera intrinsic
         * @param f_T_base_camera transform from base_frame to current_camera
         * @param f_extrin_base_frame extrinsic base_frame
         * @param f_camera_frame new camera frame
         * @param f_pixel_frame new camera_pixel frame
         * @param f_is_bev don't need to set, default false
         * @return true 
         * @return false 
        //  */
        // bool addUserCamera(xcamodocal::Camera::ModelType f_model_type,
        //                 const Vector<double, 32> &f_intrinsic, const Eigen::Matrix4d &f_T_base_camera, 
        //                 EReferenceFrame f_extrin_base_frame, EReferenceFrame& f_camera_frame,
        //                 EReferenceFrame& f_pixel_frame);
        /**
         * @brief turn origin pixel to undistort point
         * 
         * @param f_frame camera frame
         * @param f_dist_point input
         * @param f_undist_fx virtual camera fx
         * @param f_undist_fy virtual camera fy
         * @param f_undist_cx virtual camera cx
         * @param f_undist_cy virtual camera cy
         * @param f_undist_point output
         * @return true success
         * @return false fail
         */
        // bool undistortPixel(EReferenceFrame f_frame, const Eigen::Vector2d& f_dist_point,
        //                     const double& f_undist_fx, const double& f_undist_fy,
        //                     const double& f_undist_cx, const double& f_undist_cy,
        //                     Eigen::Vector2d& f_undist_point);
        /**
         * @brief 
         * 
         * @param f_frame camera frame
         * @param f_undist_point input
         * @param f_undist_fx virtual camera fx
         * @param f_undist_fy virtual camera fy
         * @param f_undist_cx virtual camera cx
         * @param f_undist_cy virtual camera cy
         * @param f_dist_point output
         * @return true success
         * @return false fail
         */
        // bool distortPixel(EReferenceFrame f_frame, const Eigen::Vector2d& f_undist_point,
        //                     const double& f_undist_fx, const double& f_undist_fy,
        //                     const double& f_undist_cx, const double& f_undist_cy,
        //                     Eigen::Vector2d& f_dist_point);
        void setSensorXxtrinsic(const calibration::SensorXxtrinsic& f_sensor_xxtrinsic);
        void getSensorXxtrinsic(calibration::SensorXxtrinsic& f_sensor_xxtrinsic);
        // void getCameraIntrinsicSet(calibration::CameraIntrinsicSet& f_camera_intrinsic_set);
        // bool hasPrepared(EReferenceFrame f_frame);
        /**
         * @brief Set the Calibration Data Path object
         * 
         * @param f_path 
         */
        static void setCalibrationDataPath(const char *f_path);
        // static void setBevParam(vfc::int32_t f_atlas_width, vfc::int32_t f_atlas_height, double f_mm_per_pixel);
    protected:
        void readLidarExtrinsicFromYaml(const char *f_folder_name);
        void readCameraXxtrinsicFromYaml(const char *f_folder_name);
        // bool getExtrinsic(EReferenceFrame f_frame, Eigen::Matrix4d &f_t_body_frame);
        void prepareForBEV();

    private:
        CTransformInterface() { this->initialize(m_calibration_data_path); };
        CTransformInterface(const CTransformInterface &);
        CTransformInterface &operator=(const CTransformInterface &);
        ~CTransformInterface() = default;

        static const char *m_calibration_data_path;
    };
}

#endif
