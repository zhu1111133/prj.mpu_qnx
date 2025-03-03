#ifndef CAMERA_CLIENTIMPL
#define CAMERA_CLIENTIMPL

#include <unistd.h>
#include <string>
#include <iostream>
#include <thread>
#include <sys/dispatch.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>

#include <ara/log/logger.h>

#define ATTACH_POINT "camera_service"
#define DV_CAMERA_CMD 0x0A01
#define EXIT_CAMERA 1
#define CAMERA_PLATFORM_NUM 13
#define CAMERA_SIMULATE "\"WAVE3_DV-B0\""
#define CAMERA_SIMULATE_S "\"WAVE3_DV-B0_S\""

class CameraClientImpl
{
private:

#ifdef A_SAMPLE
    std::string mCameraPlatformReal[CAMERA_PLATFORM_NUM]
    {
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_DPHY_x4\"",
        "\"MIXGROUP_BOSCH_DPHY_x4\"",
        "\"MIXGROUP_BOSCH_DPHY_x4\"",
        "\"MIXGROUP_BOSCH_DPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
        "\"MIXGROUP_BOSCH_CPHY_x4\"",
    };
#else
    std::string mCameraPlatformReal[CAMERA_PLATFORM_NUM]
    {
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0\"",
        "\"BOSCH_WAVE3_PF-B0_S\"",
    };
#endif

    std::string mCameraPlatformSimul[CAMERA_PLATFORM_NUM]
    {
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0\"",
        "\"WAVE3_DV-B0_S\"",
    };

    typedef struct _pulse msg_header_t;
    typedef struct _camera_msg {
        msg_header_t hdr;
        int data;
    } camera_msg_t;


protected: 
    virtual bool SystemCall(const char* cmd);
    virtual bool CheckNvsiplCameraExit();
    virtual bool nvsiplCameraCall(const char* cmd);
    virtual bool SendMsgToCamera(int data);
    virtual bool pullCameraYuvByTcp();
    virtual int  createServerSocket();
    virtual bool sendFile(int s, const char* fileName);
    virtual bool readFile(const char* fileName);
    virtual bool recvFile(int s, const char* fileName);
    virtual int createClientSocket(const char* ip);
    virtual bool saveFile(const char* fileName);

    ara::log::Logger &myLogger;
    int m_dump_result[CAMERA_PLATFORM_NUM]{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

    int g_fileSzie;
    void* g_fileBuf;
    std::string mCameraPlatform[CAMERA_PLATFORM_NUM];
    bool serverHadCreated = false;
    bool shouldPullFromSlave;

public:
    CameraClientImpl();
    /*methods*/
    virtual ~CameraClientImpl() = default;

    virtual bool SetLedState(const uint32_t led_id, const uint32_t state);
    virtual uint32_t GetLedState(const uint32_t led_id);
    virtual bool SlayCamera();
    virtual bool SetCameraTestPattern(const uint32_t camera_id, const uint32_t state);
    virtual bool ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id);
    virtual bool DumpCameraYuv(const uint32_t camera_id);
    virtual bool PullCameraYuv(const char* path, const char* user_name, const char* pass_word, const char* sftp_ip, const uint32_t sftp_port);
    virtual bool DeleteCameraYuv();
    virtual bool CombineAllCamerasToDisplay(const uint32_t display_id);
    virtual bool CombineCameraGroupToDisplay(const uint32_t camera_group_id, const uint32_t display_id);
    virtual bool StopCameraPreview(void);
    virtual uint32_t RequestDumpResult(const uint32_t camera_id);
    virtual bool PullCameraYuvSlave2Master();
    virtual void GetPocStatus(uint8_t* poc)
    {

    }
};

class CameraClientSlaveImpl :public CameraClientImpl
{

public:
    CameraClientSlaveImpl();
    /*methods*/
    virtual ~CameraClientSlaveImpl() = default;

    virtual bool SetLedState(const uint32_t led_id, const uint32_t state)
    {
        return false;
    }
    virtual uint32_t GetLedState(const uint32_t led_id)
    {
        return 0;
    }
    virtual bool ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id);
    virtual bool CombineAllCamerasToDisplay(const uint32_t display_id)
    {
        return false;
    }
    virtual bool CombineCameraGroupToDisplay(const uint32_t camera_group_id, const uint32_t display_id)
    {
        return false;
    }
    virtual bool PullCameraYuv(const char* path, const char* user_name, const char* pass_word, const char* sftp_ip, const uint32_t sftp_port)
    {
       return false;
    }
    virtual bool DumpCameraYuv(const uint32_t camera_id) override;
    virtual bool DeleteCameraYuv() override;
    virtual bool pullCameraYuvByTcp() override;
    virtual bool StopCameraPreview(void) override;

private:
    virtual int createServerSocket() override;
    virtual bool sendFile(int s, const char* fileName) override;
    virtual bool readFile(const char* fileName) override;

};


class CameraClientApiImpl :public CameraClientImpl
{

public:
    CameraClientApiImpl();
    /*methods*/
    virtual ~CameraClientApiImpl() = default;

    virtual bool ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id) override;
    virtual bool CombineAllCamerasToDisplay(const uint32_t display_id) override;
    virtual bool CombineCameraGroupToDisplay(const uint32_t camera_group_id, const uint32_t display_id) override;
    virtual bool DumpCameraYuv(const uint32_t camera_id) override;
    virtual bool StopCameraPreview(void) override;

};

class CameraClientSlaveApiImpl :public CameraClientSlaveImpl
{

public:
    CameraClientSlaveApiImpl();
    /*methods*/
    virtual ~CameraClientSlaveApiImpl() = default;

    virtual bool DumpCameraYuv(const uint32_t camera_id) override;

};

struct CameraClientEmc
{
    std::string cameraI2cDevice[CAMERA_PLATFORM_NUM]
                        {
                        "i2c0", "i2c0", "i2c0", "i2c0",
                        "i2c3", "i2c3", "i2c3", "i2c3",
                        "i2c2", "i2c2", "i2c2", "i2c2",
                        "i2c7"
                        };

    std::string cameraI2cAddress[CAMERA_PLATFORM_NUM]
                        {
                        "\"0x04\"", "\"0x05\"", "\"0x05\"", "\"0x04\"",
                        "\"0x04\"", "\"0x05\"", "\"0x05\"", "\"0x04\"",
                        "\"0x04\"", "\"0x05\"", "\"0x05\"", "\"0x04\"",
                        "\"0x04\""
                        };

};


class CameraClientEmcImpl :public CameraClientImpl, CameraClientEmc
{

public:
    CameraClientEmcImpl();
    /*methods*/
    virtual ~CameraClientEmcImpl() = default;
    virtual void GetPocStatus(uint8_t* poc) override;
private:
    uint8_t GetCameraPocStatus(uint8_t cameraId);

};

class CameraClientSlaveEmcImpl :public CameraClientSlaveImpl, CameraClientEmc
{

public:
    CameraClientSlaveEmcImpl();
    /*methods*/
    virtual ~CameraClientSlaveEmcImpl() = default;
    virtual void GetPocStatus(uint8_t* poc) override;
private:
    uint8_t GetCameraPocStatus(uint8_t cameraId);

};

#endif // CAMERA_CLIENTIMPL
