#include "CameraClientImpl.hpp"

CameraClientEmcImpl::CameraClientEmcImpl()
{

}

void CameraClientEmcImpl::GetPocStatus(uint8_t* poc)
{
    myLogger.LogInfo() << "GetPocStatus";
    for(int i = 0; i < CAMERA_PLATFORM_NUM-1; i++)
    {
        int flag = i%4;
        uint8_t status = GetCameraPocStatus(i);
        if(status == 255)
        {
            poc[i] = 255;
            continue;
        }
        if(flag < 2)
        {
            poc[i] = (status & 0xff) >> 4;
        }
        else
        {
            poc[i] = status & 0x0f;
        }
    }
    poc[CAMERA_PLATFORM_NUM-1] = 255;
}

uint8_t CameraClientEmcImpl::GetCameraPocStatus(uint8_t cameraId)
{
	uint8_t pocStatus = 255;
    if(cameraId == CAMERA_PLATFORM_NUM)
    {
       return pocStatus;
    }
    std::string mCmd{"/opt/app/dvServer/bin/i2cmastercmd -d /dev/"};
    mCmd.append(cameraI2cDevice[cameraId]);
    mCmd.append(" -a 0x2c -o ");
    mCmd.append(cameraI2cAddress[cameraId]);
    mCmd.append(" -r");
    myLogger.LogInfo() << "GetCameraPocStatus mCmd: " << mCmd;
	auto fp = popen(mCmd.c_str(), "r");
    if(fp == NULL)
    {
        return pocStatus;
    }
	char data_buffer[1024];
    memset(data_buffer, ' ', 1024);
	while(fgets(data_buffer, 1024, fp) != NULL)
    {
		std::string data(data_buffer);
        myLogger.LogInfo() << "GetCameraPocStatus data: " << data;
        int pos = data.find(":");
		if(pos!= std::string::npos)
		{
			std::string subdata = data.substr(pos + 2);
            pocStatus = std::stoi(subdata.c_str(), nullptr, 16);
            break;
		}
		memset(data_buffer, ' ', 1024);
    }
	pclose(fp);
    return pocStatus;

}

