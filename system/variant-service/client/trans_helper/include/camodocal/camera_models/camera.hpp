#ifndef XCALIB_CAMERA_H
#define XCALIB_CAMERA_H

#include "Eigen/Dense"
#include "opencv2/core/core.hpp"
#include <iostream>
#include <vector>
#include <memory>
// #include "aos_logging/default_logging/logging.hpp"

/*! \file Camera.h */

// contrary to assert expression
#define TO_STRING(str) #str
#define ASSERT(expression)                                   \
        if (expression)                                      \
        {                                                    \
            exit(0);                                         \
        }

namespace xcamodocal
{

class Camera
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW // PRQA S 3124, 4632 # egein lib causing, not self developed code
    enum ModelType
    {
        PINHOLE = 0,
        SCARAMUZZA,
        KANNALA_BRANDT,
        MEI
    };

    class Parameters
    {
    public:
        EIGEN_MAKE_ALIGNED_OPERATOR_NEW // PRQA S 3124, 4632 # egein lib causing, not self developed code
        Parameters(ModelType modelType);

        Parameters(ModelType modelType, const std::string& cameraName,
                   int w, int h);

        ModelType& modelType(void);
        std::string& cameraName(void);
        int& imageWidth(void);
        int& imageHeight(void);

        ModelType modelType(void) const;
        const std::string& cameraName(void) const;
        int imageWidth(void) const;
        int imageHeight(void) const;

        virtual bool readFromYamlFile(const std::string& filename) = 0;
        virtual void writeToYamlFile(const std::string& filename) const = 0;

    protected:
        ModelType m_modelType;
        std::string m_cameraName;
        int m_imageWidth;
        int m_imageHeight;
    };
    /**
     * @brief project pixel point to normalized sphere
     * 
     * @param p pixel coordinate point
     * @param P point on normalized sphere in camera coordinate
     */
    virtual void liftSphere(const Eigen::Vector2d& p, Eigen::Vector3d& P) const = 0;

    /**
     * @brief project pixel point to normalized plane
     * 
     * @param p pixel coordinate point
     * @param P point on normalized plane in camera coordinate
     */
    virtual void liftProjective(const Eigen::Vector2d& p, Eigen::Vector3d& P) const = 0;
        /**
     * @brief project point from camera coordinate to pixel coordinate
     * 
     * @param P point in camera coordinate
     * @param p point in pixel coordinate
     */
    virtual void projectCameraPoint(const Eigen::Vector3d& P, Eigen::Vector2d& p) const = 0;
    /**
     * @brief convert intrinsic to string
     * 
     * @return string of intrinsic
     */
    virtual std::string parametersToString(void) const = 0;
    /**
     * @brief get camera model type
     * 
     * @return ModelType camera model type
     */
    virtual ModelType modelType(void) const = 0;
    /**
     * @brief get camera name
     * 
     * @return const std::string& camera_name
     */
    virtual const std::string& cameraName(void) const = 0;
    /**
     * @brief get image width
     * 
     * @return int 
     */
    virtual int imageWidth(void) const = 0;
    /**
     * @brief get image height
     * 
     * @return int 
     */
    virtual int imageHeight(void) const = 0;
    /**
     * @brief get number of intrinsic param
     * 
     * @return int 
     */
    virtual int parameterCount(void) const = 0;
    /**
     * @brief set intrinsic according to input
     * 
     * @param parameters 
     */
    virtual void readParameters(const std::vector<double>& parameters) = 0;
    /**
     * @brief get camera parameter
     * 
     * @param parameters 
     */
    virtual void writeParameters(double* parameters) const = 0;

public:
    /**
     * @brief camera pose in back axis coordinate
     * 
     */
    Eigen::Matrix4d T_body_camera = Eigen::Matrix4d::Zero();    
};

typedef std::shared_ptr<Camera> CameraPtr;
typedef std::shared_ptr<const Camera> CameraConstPtr;

class CameraFactory
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW // PRQA S 3124, 4632 # egein lib causing, not self developed code
    CameraFactory();

    static std::shared_ptr<CameraFactory> instance(void);

    /**
     * @brief construct camera according to yaml
     * 
     * @param filename file name of xxtrinsic
     * @return CameraPtr ptr to constructed camera
     */
    CameraPtr generateCameraFromYamlFile(const std::string& filename);
    /**
     * @brief construct camera according to input
     * 
     * @param f_extrinsic extrinsic
     * @param f_intrinsic intrinsic
     * @param f_model_type model type
     * @return CameraPtr ptr to constructed camera
     */
    CameraPtr generateCameraFromUserDefine(Camera::ModelType f_model_type,
                                            const double* f_intrinsic,
                                            const Eigen::Matrix4d f_extrinsic);

private:
    static std::shared_ptr<CameraFactory> m_instance;
};
}

#endif
