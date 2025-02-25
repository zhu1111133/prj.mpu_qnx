#include "CameraClientImpl.hpp"
#include <thread>

extern "C"{
     #include <nvgpio_lib.h>
}
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include<arpa/inet.h>
#define TCP_PULL

#define PORT 9999


CameraClientImpl::CameraClientImpl()
    :myLogger { ara::log::CreateLogger("DVDIAG", "CameraClient",
                                       ara::log::LogLevel::kVerbose) }
{
	for (size_t i = 0; i < CAMERA_PLATFORM_NUM; i++)
	{
		mCameraPlatform[i] = mCameraPlatformReal[i];
	}

}

bool CameraClientImpl::SetLedState(const uint32_t led_id, const uint32_t state)
{
	NvGpio_Handler gpio_handler;
    const char *devnode = "/dev/nvgpio/led_pwr_en";
    auto ret = NvGpioOpen(&gpio_handler, devnode);
	if(ret != NvGpio_Success)
	{
		return false;
	}

	if(state == 1)
	{
		ret = NvGpioSetLevel(&gpio_handler, NvGpioLevel_High);
	}
	else if(state == 0)
	{
		ret = NvGpioSetLevel(&gpio_handler, NvGpioLevel_Low);
	}

	ret = NvGpioClose(&gpio_handler);

	if(ret != NvGpio_Success)
	{
		return false;
	}

	NvGpio_Handler gpio_handler_trig;
	const char *devnode_trig = "/dev/nvgpio/led_pwr_trig";
	ret = NvGpioOpen(&gpio_handler_trig, devnode_trig);

	if(state == 1)
	{
	    ret = NvGpioSetLevel(&gpio_handler_trig, NvGpioLevel_High);
	}
	else if(state == 0)
	{
	    ret = NvGpioSetLevel(&gpio_handler_trig, NvGpioLevel_Low);
	}

	ret = NvGpioClose(&gpio_handler_trig);

	if(ret != NvGpio_Success)
	{
	    return false;
	}

	myLogger.LogInfo() << "SetLedState ret:" << ret;

	return true;
}

uint32_t CameraClientImpl::GetLedState(const uint32_t led_id)
{
	NvGpio_Handler gpio_handler;
	const char *devnode = "/dev/nvgpio/led_state";
	auto ret = NvGpioOpen(&gpio_handler, devnode);
	if(ret != NvGpio_Success)
	{
		return 0;
	}

	NvGpioLevel gpio_level;
	ret = NvGpioGetLevel(&gpio_handler, &gpio_level);
	if(ret != NvGpio_Success)
	{
		return 0;
	}

	ret = NvGpioClose(&gpio_handler);

	if(gpio_level == NvGpioLevel_High)
	{
		return 1;
	}
	else if(gpio_level == NvGpioLevel_Low)
	{
		return 0;
	}

	myLogger.LogInfo() << "GetLedState ret:" << ret;

	return 0;

}

bool CameraClientImpl::SlayCamera()
{
	std::string mCmd {"slay nvsipl_camera &"};
	return SystemCall(mCmd.c_str());

}

bool CameraClientImpl::SetCameraTestPattern(const uint32_t camera_id, const uint32_t state)
{

	if(state == 1)
	{
		for (size_t i = 0; i < CAMERA_PLATFORM_NUM; i++)
		{
			mCameraPlatform[i] = mCameraPlatformSimul[i];
		}

	}
	else
	{
		for (size_t i = 0; i < CAMERA_PLATFORM_NUM; i++)
		{
			mCameraPlatform[i] = mCameraPlatformReal[i];
		}
	}

	myLogger.LogInfo() << "SetCameraTestPattern: " << mCameraPlatform[0];


	return true;

}

bool CameraClientImpl::ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id)
{
	int retVal = EXIT_SUCCESS;
	std::string mCmd {"./nvsipl_camera -c "};
	uint32_t cameraId = camera_id;
	std::string mPlatform = mCameraPlatform[cameraId];
    if(cameraId == 12)
    {
        mPlatform = mCameraPlatform[0];
    }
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
    if(cameraId == 12)
    {
        mCmd.append("--enablePassive ");
    }
	mCmd.append("-d ");
	uint32_t displayId = display_id + 1;
	mCmd.append(std::to_string(displayId));
	mCmd.append(" &");
	return nvsiplCameraCall(mCmd.c_str());

}

bool CameraClientImpl::DumpCameraYuv(const uint32_t camera_id)
{
	if(camera_id == 12)
	{
		shouldPullFromSlave = true;
		return true;
	}
	if(camera_id > 12)
	{
        return false;
	}
	std::thread([&]{

	    bool ret = false;
	    uint32_t cameraId = camera_id;
	    m_dump_result[cameraId] = 1;
	    std::string mCmd {"./nvsipl_camera -c "};
	    std::string mPlatform = 	mCameraPlatform[cameraId];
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
	    mCmd.append("--writeFrames ");
	    mCmd.append(std::to_string(1));
	    mCmd.append(" -f /tmp/");
	    mCmd.append(std::to_string(cameraId));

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
	    }

	}).detach();

	return true;

}

bool CameraClientImpl::PullCameraYuv(const char* path, const char* user_name, const char* pass_word, const char* sftp_ip, const uint32_t sftp_port)
{

	if(shouldPullFromSlave)
	{
		PullCameraYuvSlave2Master();
		shouldPullFromSlave = false;
	}
	FILE* fp = NULL;
	if(mCameraPlatform[0] == CAMERA_SIMULATE)
	{
	    fp = popen("/usr/bin/zip -r /tmp/yuv.zip /tmp/*.raw", "r");
	}
	else
	{
	    fp = popen("/usr/bin/zip -r /tmp/yuv.zip /tmp/*.yuv", "r");
	}
    if(fp == NULL)
    {
        myLogger.LogError() << "PullCameraYuv popen fail";
		return false;
    }
	char data_buffer[1024];
    memset(data_buffer, ' ', 1024);
	while(fgets(data_buffer, 1024, fp) != NULL)
    {
		std::string data(data_buffer);
		myLogger.LogInfo() << "PullCameraYuv data: " << data;
		if(data.find("error") != std::string::npos)
		{
			pclose(fp);
			return false;
		}
		memset(data_buffer, ' ', 1024);
    }
	pclose(fp);

	if(serverHadCreated)
	{
		return true;
	}
	std::thread([&]{

		pullCameraYuvByTcp();

	}).detach();

	return true;

}

bool CameraClientImpl::DeleteCameraYuv()
{
	std::string mCmd {"rm -rf /tmp/*.yuv &"};
	SystemCall("rm -rf /tmp/yuv.zip &");
	SystemCall("rm -rf /tmp/*.raw &");
	return SystemCall(mCmd.c_str());
}

bool CameraClientImpl::CombineAllCamerasToDisplay(const uint32_t display_id)
{
	int retVal = EXIT_SUCCESS;
	std::string mCmd {"./nvsipl_camera -c "};
	uint32_t cameraId = 0;
	std::string mPlatform = 	mCameraPlatform[cameraId];
	mCmd.append(mPlatform);
	mCmd.append(" ");
	std::string mCameraIdStr{"\"0x1111 0x1111 0x1111 0x0000\""};
	mCameraIdStr.replace(cameraId + 3, 1, "1");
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
	mCmd.append("--enablePassive ");
	mCmd.append("--extend 1");
	if(display_id == 0)
	{
		//only for 96745 display
		mCmd.append(" -d ");
		uint32_t displayId = display_id + 1;
		mCmd.append(std::to_string(displayId));
	}
	mCmd.append(" &");

	bool ret = nvsiplCameraCall(mCmd.c_str());

	std::thread([&]{
            auto fp = popen("/bin/sh /opt/app/dvServer/bin/dv_file/display.sh 96717", "r");
            if(fp == NULL)
            {
                myLogger.LogError() << "InitDisplay popen fail";
		        return ret;
            }
	        char data_buffer0[1024];
            memset(data_buffer0, ' ', 1024);
	        while(fgets(data_buffer0, 1024, fp) != NULL)
            {
		        std::string data0(data_buffer0);
		        myLogger.LogInfo() << "InitDisplay data: " << data0;
		        memset(data_buffer0, ' ', 1024);
            }
	        pclose(fp);

		    //sleep(6);
		    //system("/bin/sh dv_file/display.sh 96717");

		    fp = popen("/bin/sh /opt/app/dvServer/bin/dv_file/PORT_A_96712-96717_OX08b40_0X03C10_SSC.sh -v", "r");
            if(fp == NULL)
            {
                myLogger.LogError() << "PORT_A_96712-96717 popen fail";
		        return ret;
            }
	        char data_buffer1[1024];
            memset(data_buffer1, ' ', 1024);
	        while(fgets(data_buffer1, 1024, fp) != NULL)
            {
		        std::string data1(data_buffer1);
		        myLogger.LogInfo() << "PORT_A_96712-96717 data: " << data1;
		        memset(data_buffer1, ' ', 1024);
            }
	        pclose(fp);

			fp = popen("/bin/sh /opt/app/dvServer/bin/dv_file/PORT_B_96712-96717_0X03C10_SSC.sh -v", "r");
            if(fp == NULL)
            {
                myLogger.LogError() << "PORT_B_96712-96717 popen fail";
		        return ret;
            }
	        char data_buffer2[1024];
            memset(data_buffer2, ' ', 1024);
	        while(fgets(data_buffer2, 1024, fp) != NULL)
            {
		        std::string data2(data_buffer2);
		        myLogger.LogInfo() << "PORT_B_96712-96717 data: " << data2;
		        memset(data_buffer2, ' ', 1024);
            }
	        pclose(fp);

			fp = popen("/bin/sh /opt/app/dvServer/bin/dv_file/PORT_C_96712-96717_0X03C10_SSC.sh -v", "r");
            if(fp == NULL)
            {
                myLogger.LogError() << "PORT_C_96712-96717 popen fail";
		        return ret;
            }
	        char data_buffer3[1024];
            memset(data_buffer3, ' ', 1024);
	        while(fgets(data_buffer3, 1024, fp) != NULL)
            {
		        std::string data3(data_buffer3);
		        myLogger.LogInfo() << "PORT_C_96712-96717 data: " << data3;
		        memset(data_buffer3, ' ', 1024);
            }
	        pclose(fp);

	}).detach();

	return ret;

}

bool CameraClientImpl::CombineCameraGroupToDisplay(const uint32_t camera_group_id, const uint32_t display_id)
{
	int retVal = EXIT_SUCCESS;
	std::string mCmd {"./nvsipl_camera -c "};
	uint32_t cameragroupid = camera_group_id;
	std::string mPlatform = mCameraPlatform[cameragroupid*4];
	mCmd.append(mPlatform);
	mCmd.append(" ");
	std::string mCameraIdStr{"\"0x0000 0x0000 0x0000 0x0000\""};
	int step = 7;
	{
		mCameraIdStr.replace(cameragroupid*step + 3, 4, "1111");
	}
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
	mCmd.append("--extend 0");
	if(display_id == 0)
	{
		//only for 96745 display
		mCmd.append(" -d ");
		uint32_t displayId = display_id + 1;
		mCmd.append(std::to_string(displayId));
	}

	mCmd.append(" &");

	bool ret = nvsiplCameraCall(mCmd.c_str());
	if(camera_group_id == 2)
	{
		std::thread([&]{
			sleep(6);
			system("sh dv_file/display.sh 96717 &");
		}).detach();

	}

	return ret;


}

bool CameraClientImpl::StopCameraPreview(void)
{
	myLogger.LogInfo() << "StopCameraPreview";

	if(CheckNvsiplCameraExit() == true)
	{
		return true;
	}

	if(SendMsgToCamera(EXIT_CAMERA) == false)
	{
		return false;
	}
	sleep(3);

	return true;

}

uint32_t CameraClientImpl::RequestDumpResult(const uint32_t camera_id)
{
	if(camera_id > 12)
	{
	    return 2;
	}
	myLogger.LogInfo() << "RequestDumpResult: " << m_dump_result[camera_id];
	return m_dump_result[camera_id];

}

bool CameraClientImpl::SendMsgToCamera(int data)
{
	camera_msg_t msg;
    int server_coid = -1;
    if ((server_coid = name_open(ATTACH_POINT, 0)) == -1) {
        return false;
    }
    msg.hdr.type = 0x00;
    msg.hdr.subtype = 0x00;
	msg.data = data;
    if (MsgSend(server_coid, &msg, sizeof(msg), NULL, 0) == -1) {
        return false;
    }
    name_close(server_coid);

	return true;

}

bool CameraClientImpl::SystemCall(const char* cmd)
{
	myLogger.LogInfo() << "SystemCall cmd: " << cmd;

	int retVal = system(cmd);

	if (EXIT_SUCCESS != retVal)
    {
		return false;
    }

	return true;

}

bool CameraClientImpl::nvsiplCameraCall(const char* cmd)
{
	int retry = 8;
	while (retry > 0 && CheckNvsiplCameraExit() != true)
	{
		retry--;
		sleep(1);
	}
	if(retry == 0)
	{
	    SlayCamera();
	    sleep(2);
	}

	return SystemCall(cmd);

}

bool CameraClientImpl::CheckNvsiplCameraExit()
{
	bool ret = true;
	std::string mCmd{"pidin | grep nvsipl_camera"};
	auto fp = popen(mCmd.c_str(), "r");
    if(fp == NULL)
    {
        return  false;
    }
	char data_buffer[1024];
    memset(data_buffer, ' ', 1024);
	while(fgets(data_buffer, 1024, fp) != NULL)
    {
		std::string data(data_buffer);
		if(data.find("nvsipl_camera") != std::string::npos)
		{
			ret = false;
			break;
		}
		memset(data_buffer, ' ', 1024);
    }
	pclose(fp);

	return ret;

}


bool CameraClientImpl::readFile(const char* fileName)
{

	FILE* read = fopen(fileName, "rb");
	if (!read)
	{
		myLogger.LogError() << "file open failed: " << strerror(errno);
		return false;
	}

	fseek(read, 0, SEEK_END);
	g_fileSzie = ftell(read);
	fseek(read, 0, SEEK_SET);
	myLogger.LogInfo() << "filesize:" << std::to_string(g_fileSzie);

	g_fileBuf = calloc(g_fileSzie, sizeof(char));
	if (!g_fileBuf)
	{
		myLogger.LogError() << "alloc error: " << strerror(errno);
		return false;
	}
	fread(g_fileBuf, sizeof(char), g_fileSzie, read);
	fclose(read);

	return true;
}


bool CameraClientImpl::sendFile(int s, const char* fileName)
{
	if(!readFile(fileName))
	{
		g_fileSzie = 0;
	}
	std::string size = std::to_string(g_fileSzie);
	const char * sizeToC = size.c_str();
	int ret = send(s, sizeToC, strlen(sizeToC), 0);
	if (ret == -1)
	{
		myLogger.LogError() << "sendFile size failed: " << strerror(errno);
		return false;
	}

	char receive[1024];
	ssize_t	response = recv(s, receive, 1024, 0);
	if(response <= 0 )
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

int CameraClientImpl::createServerSocket()
{
	int res = putenv("SOCK=/sock4");
	if(res != 0)
	{
		myLogger.LogError() << "putenv fail: " << strerror(errno);
		return -1;
	}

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

	const char* ifname = "vlan69";
	setsockopt(fd, SOL_SOCKET, SO_BINDTODEVICE, ifname, sizeof(ifname));

	if (-1 == bind(fd, (struct sockaddr *)&addr, sizeof(addr)))
	{
		myLogger.LogError() << "bind failed: " << strerror(errno);
		return -1 ;
	}
	listen(fd, 3);

	return fd;
}

bool CameraClientImpl::pullCameraYuvByTcp()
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
		myLogger.LogError() << "accept failed: " << strerror(errno);
		close(serfd);
		serverHadCreated = false;
		return false;
	}
	const char sFile[] = "/tmp/yuv.zip";
	bool ret = sendFile(clifd, sFile);

	if(!ret)
	{
		myLogger.LogError() << "send file failed";
		return false;
	}

	close(serfd);
	serverHadCreated = false;
	if(g_fileBuf)
	{
        free(g_fileBuf);
        g_fileBuf = NULL;
	}

	remove(sFile);
	return true;

}


bool CameraClientImpl::PullCameraYuvSlave2Master()
{
	const char ip[] = "10.43.0.29";
	int fd = createClientSocket(ip);
	if(fd != -1)
	{
	    if(mCameraPlatform[0] == CAMERA_SIMULATE)
	    {
	        const char file[] = "/tmp/12_cam_out.raw";
	        recvFile(fd, file);
	    }
	    else
	    {
	        const char file[] = "/tmp/12_cam_out.yuv";
	        recvFile(fd, file);
	    }
	}

	return true;
}


bool CameraClientImpl::recvFile(int s, const char* fileName)
{
	char temp[1024];
	ssize_t	res = recv(s, temp, 1024, 0);
	if(res <= 0)
	{
		return false;
	}
	g_fileSzie = atoi(temp);
	std::string size = std::to_string(g_fileSzie);

	int ret = send(s, size.c_str(), strlen(size.c_str()), 0);
	if (ret == -1)
	{
		myLogger.LogError() << "sendFile response failed";
		return false;
	}

	myLogger.LogInfo() << "g_fileSzie:" << std::to_string(g_fileSzie);

	int total = 0;

	FILE* file = fopen(fileName, "wb+");
	if (!file)
	{
		myLogger.LogError() << "file open failed";
		return false;
	}

	while(g_fileSzie > 0)
	{
		int reclen = recv(s, temp, 1024, 0);
		if(reclen > 0)
		{
			g_fileSzie = g_fileSzie - reclen;
			fwrite(temp, sizeof(char), reclen, file);
			total += reclen;
		}
		else
		{
			myLogger.LogError() << "recv error: " << strerror(errno);
			break;
		}
	}
	myLogger.LogInfo() << "total:" << std::to_string(total);
	fclose(file);

	if(g_fileSzie > 0)
	{
		return false;
	}
	return true;
}

int CameraClientImpl::createClientSocket(const char* ip)
{
	int res = putenv("SOCK=/sock4");
	if(res != 0)
	{
		myLogger.LogError() << "putenv fail: " << strerror(errno);
		return -1;
	}
	int fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (-1 == fd)
	{
		myLogger.LogError() << "socket create fail: " << strerror(errno);
		return -1;
	}
	int nNetTimeout = 5000;
	setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, (char *)&nNetTimeout, sizeof(int));
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(PORT);
	addr.sin_addr.s_addr = inet_addr(ip);
	if (-1 == connect(fd, (struct sockaddr*)&addr, sizeof(addr)))
	{
		myLogger.LogError() << "connect fail: "<< strerror(errno);
		return -1;
	}

	return fd;
}

bool CameraClientImpl::saveFile(const char* fileName)
{

	FILE* file = fopen(fileName, "wb+");
	if (!file)
	{
		myLogger.LogError() << "file open failed";
		return false;
	}
	fwrite(g_fileBuf, sizeof(char), g_fileSzie, file);
	fclose(file);

	free(g_fileBuf);
	g_fileBuf = NULL;

	return true;
}
