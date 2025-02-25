#ifndef XCALIB_PINHOLECAMERA_H
#define XCALIB_PINHOLECAMERA_H

#include "camera.hpp"
#include "opencv2/core/core.hpp"
#include <string>


namespace xcamodocal
{

class PinholeCamera: public Camera
{
public:
    class Parameters: public Camera::Parameters
    {
    public:
        Parameters();
        ~Parameters() = default;
        Parameters(const Parameters&) = default;
        Parameters(const std::string& cameraName,
                   int w, int h,
                   double k1, double k2, double k3,
                   double k4, double k5, double k6,
                   double p1, double p2,
                   double fx, double fy, double cx, double cy);

        double& k1(void);
        double& k2(void);
        double& k3(void);
        double& k4(void);
        double& k5(void);
        double& k6(void);
        double& p1(void);
        double& p2(void);
        double& fx(void);
        double& fy(void);
        double& cx(void);
        double& cy(void);

        double xi(void) const;
        double k1(void) const;
        double k2(void) const;
        double k3(void) const;
        double k4(void) const;
        double k5(void) const;
        double k6(void) const;
        double p1(void) const;
        double p2(void) const;
        double fx(void) const;
        double fy(void) const;
        double cx(void) const;
        double cy(void) const;

        bool readFromYamlFile(const std::string& filename);
        void writeToYamlFile(const std::string& filename) const;

        Parameters& operator=(const Parameters& other);
        friend std::ostream& operator<< (std::ostream& out, const Parameters& params);

    private:
        double m_k1;
        double m_k2;
        double m_k3;
        double m_k4;
        double m_k5;
        double m_k6;
        double m_p1;
        double m_p2;
        double m_fx;
        double m_fy;
        double m_cx;
        double m_cy;
    };

    PinholeCamera();

    /**
    * \brief Constructor from the projection model parameters
    */
    PinholeCamera(const std::string& cameraName,
                  int imageWidth, int imageHeight,
                  double k1, double k2, double k3,
                  double k4, double k5, double k6,
                  double p1, double p2,
                  double fx, double fy, double cx, double cy);
    /**
    * \brief Constructor from the projection model parameters
    */
    PinholeCamera(const Parameters& params);

    Camera::ModelType modelType(void) const;
    const std::string& cameraName(void) const;
    int imageWidth(void) const;
    int imageHeight(void) const;

    // Lift points from the image plane to the sphere
    virtual void liftSphere(const Eigen::Vector2d& p, Eigen::Vector3d& P) const;
    //%output P

    // Lift points from the image plane to the projective space
    void liftProjective(const Eigen::Vector2d& p, Eigen::Vector3d& P) const;
    //%output P

    // Projects 3D points to the image plane (Pi function)
    void projectCameraPoint(const Eigen::Vector3d& P, Eigen::Vector2d& p) const;

    void distortion(const Eigen::Vector2d& p_u, Eigen::Vector2d& d_u) const;

    int parameterCount(void) const;

    const Parameters& getParameters(void) const;
    void setParameters(const Parameters& parameters);

    void readParameters(const std::vector<double>& parameterVec);
    void writeParameters(double* parameters) const;

    std::string parametersToString(void) const;

private:
    Parameters mParameters;

    double m_inv_K11, m_inv_K13, m_inv_K22, m_inv_K23;
    bool m_noDistortion;
};

typedef std::shared_ptr<PinholeCamera> PinholeCameraPtr;
typedef std::shared_ptr<const PinholeCamera> PinholeCameraConstPtr;

}

#endif
