#include "CameraClientImpl.hpp"
#include <thread>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 9999

CameraClientSlaveImpl::CameraClientSlaveImpl()
{

}


bool CameraClientSlaveImpl::DumpCameraYuv(const uint32_t camera_id)
{
	if(camera_id != 12)
	{
		return true;
	}
	std::thread([&]{

		bool ret = false;
		uint32_t cameraId = camera_id;
		m_dump_result[cameraId] = 1;
		std::string mCmd {"./nvsipl_camera -c "};
		std::string mPlatform = mCameraPlatform[cameraId];
		mCmd.append(mPlatform);
		mCmd.append(" ");
		std::string mCameraIdStr{"\"0x0000 0x0000 0x0000 0x0001\""};
		mCmd.append("-m ");
		mCmd.append(mCameraIdStr);
		mCmd.append(" ");
		mCmd.append("--disableISP0Output ");
		mCmd.append("--disableISP2Output ");
		if(mPlatform == CAMERA_SIMULATE_S)
		{
			mCmd.append("--disableISP1Output ");
			mCmd.append("--enableRawOutput ");
		}
		mCmd.append("--camRecCfg 1 ");
		mCmd.append("--writeFrames ");
		mCmd.append(std::to_string(1));
		mCmd.append(" -f /tmp/");
		mCmd.append(std::to_string(12));
		myLogger.LogInfo() << "DumpCameraYuv mCmd: " << mCmd;
		auto fp = popen(mCmd.c_str(), "r");
		if(fp == NULL)
		{
			m_dump_result[cameraId] = 2;
			return;
		}
		char data_buffer[1024];
		memset(data_buffer, ' ', 1024);
		while(fgets(data_buffer, 1024, fp) != NULL)
		{
			std::string data(data_buffer);
			if(data.find("SUCCESS") != std::string::npos)
			{
				ret = true;
				myLogger.LogInfo() << "DumpCamera SUCCESS";
				break;
			}
			memset(data_buffer, ' ', 1024);
		}
		pclose(fp);
		myLogger.LogInfo() << "DumpCameraYuv mCmd: " << mCmd;

		if(ret)
		{
			m_dump_result[cameraId] = 0;
		}
		else
		{
			m_dump_result[cameraId] = 2;
			return;
		}

		if(!serverHadCreated)
	    {
		    int res = putenv("SOCK=/sock4");
		    myLogger.LogInfo() << "putenv: " << res;
		    char* sockEnv = getenv("SOCK");
		    myLogger.LogInfo() << "sockEnv: " << sockEnv;
	        pullCameraYuvByTcp();
	    }

	}).detach();
	return true;

}

bool CameraClientSlaveImpl::DeleteCameraYuv()
{
	SystemCall("rm -rf /tmp/*.raw &");
	std::string mCmd {"rm -rf /tmp/*.yuv &"};
	return SystemCall(mCmd.c_str());
}


bool CameraClientSlaveImpl::readFile(const char* fileName)
{

	FILE* read = fopen(fileName, "rb");
	if (!read)
	{
		myLogger.LogInfo() << "file open failed";
		return false;
	}

	fseek(read, 0, SEEK_END);
	g_fileSzie = ftell(read);
	fseek(read, 0, SEEK_SET);
	myLogger.LogInfo() << "filesize:" << std::to_string(g_fileSzie);

	g_fileBuf = calloc(g_fileSzie, sizeof(char));
	if (!g_fileBuf)
	{
		return false;
	}
	fread(g_fileBuf, sizeof(char), g_fileSzie, read);
	fclose(read);

	return true;
}

bool CameraClientSlaveImpl::sendFile(int s, const char* fileName)
{
	if(!readFile(fileName))
	{
		g_fileSzie = 0;
	}

	std::string zise = std::to_string(g_fileSzie);
	int ret = send(s, zise.c_str(), strlen(zise.c_str()), 0);
	if (ret == -1)
	{
		myLogger.LogError() << "sendFile size failed";
		return false;
	}

	char receive[1024];
	ssize_t	response = recv(s, receive, 1024, 0);
	if(response <= 0)
	{
		return false;
	}

	if(g_fileSzie == 0)
	{
		return false;
	}

	ret = send(s, g_fileBuf, g_fileSzie, 0);
	if (ret == -1)
	{
		myLogger.LogError() << "sendFile failed: " << strerror(errno);
		return false;
	}

	myLogger.LogInfo() << "sendFile success";
	return true;
}

int CameraClientSlaveImpl::createServerSocket()
{
	int fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (-1 == fd)
	{
		myLogger.LogError() << "create socket failed: " << strerror(errno);
		return -1 ;
	}
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(PORT);
	addr.sin_addr.s_addr = INADDR_ANY;

	if (-1 == bind(fd, (struct sockaddr *)&addr, sizeof(addr)))
	{
		myLogger.LogError() << "bind failed";
		return -1 ;
	}
	listen(fd, 10);

	return fd;
}

bool CameraClientSlaveImpl::pullCameraYuvByTcp()
{

	int serfd = createServerSocket();

	if(serfd == -1)
	{
		return false;
	}
	serverHadCreated = true;
	myLogger.LogInfo() << "server create successed, wait client connet....";

	int clifd = accept(serfd, NULL, NULL);
	if (clifd == -1)
	{
		myLogger.LogError() << "accept failed";
		close(serfd);
		serverHadCreated = false;
		return false;
	}

	const char* fileYuv = "/tmp/12_cam_out.yuv";
	const char* fileRaw = "/tmp/12_cam_out.raw";
	bool ret = false;
	if(!access(fileYuv, F_OK))
	{
	    ret = sendFile(clifd, fileYuv);
	}
	else if(!access(fileRaw, F_OK))
	{
	    ret = sendFile(clifd, fileRaw);
	}

	close(serfd);
	serverHadCreated = false;
	if (g_fileBuf)
	{
		free(g_fileBuf);
		g_fileBuf = NULL;
	}

	if(!ret)
	{
		myLogger.LogError() << "send file failed";
		return false;
	}

	return true;

}

bool CameraClientSlaveImpl::ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id)
{
    if(camera_id < 12)
    {
        return true;
    }
    int retVal = EXIT_SUCCESS;
    std::string mCmd {"./nvsipl_camera -c "};
    uint32_t cameraId = camera_id;
    std::string mPlatform = mCameraPlatform[cameraId];
    mCmd.append(mPlatform);
    mCmd.append(" ");
    std::string mCameraIdStr{"\"0x0000 0x0000 0x0000 0x0000\""};
    int groupIndex = cameraId/4;
    int step = 7;
    mCameraIdStr.replace(step*(groupIndex+1)-1-cameraId%4, 1, "1");
    mCmd.append("-m ");
    mCmd.append(mCameraIdStr);
    mCmd.append(" ");
    mCmd.append("--disableISP0Output ");
    mCmd.append("--disableISP2Output ");
    if(mPlatform == CAMERA_SIMULATE)
    {
        mCmd.append("--disableISP1Output ");
        mCmd.append("--enableRawOutput ");
    }
    mCmd.append("&");
    int ret = system(mCmd.c_str());
    if (EXIT_SUCCESS != ret)
    {
        return false;
    }
    return true;
}

bool CameraClientSlaveImpl::StopCameraPreview(void)
{
    int ret = system("slay nvsipl_camera &");
    if (EXIT_SUCCESS != ret)
    {
        return false;
    }
    return true;
}
