/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#include "LogServerFSI.h"

namespace wave3 {
namespace log {

// msg id
const uint8_t READ_DID_REQUEST = 0;
const uint8_t READ_DID_RESPONSE = 1;
const uint8_t WRITE_DID_REQUEST = 2;
const uint8_t WRITE_DID_RESPONSE = 3;
const uint8_t ROUTINE_START_RESPONSE = 4;
const uint8_t ROUTINE_STOP_RESPONSE = 5;
const uint8_t ROUTINE_RESULT_RESPONSE = 6;
const uint8_t EVENT_STATUS_REPORT = 7;
const uint8_t FID_STATUS_REPORT = 8;

const uint8_t MASTER_FSI = 0;

LogServerFSI::LogServerFSI()
    : m_logger(ara::log::CreateLogger("LGSV", "LogServer FSI", ara::log::LogLevel::kVerbose))
	, m_fsiComHandler()
    , numChannel(1)
    , mIsStop(false)
    , m_grabFsiLog()
{

    int32_t err_code = 0;
	std::string loginfo;

    err_code = NvFsiComGetNodeInfo(&m_fsiComHandler, numChannel, m_compatibleApp.c_str());
    if( err_code < 0 )
    {
        m_logger.LogError() << "get FSi Node info failed: " << m_compatibleApp <<", error code is " << std::to_string(err_code);
    }else
    {
        m_logger.LogInfo() << "NvFsiComGetNodeInfo success";
    }

    err_code = NvFsiComInit(&m_fsiComHandler, 1);
    m_logger.LogInfo() << "err_code1 = " << err_code;
    if( err_code < 0 )
    {
        if (-EBUSY == err_code) {
            m_logger.LogInfo() << "FsiCom has been initialized already";
        } else {
            m_logger.LogError() << "Initializing FsiCom Channels failed, error code is " << std::to_string(err_code);
        }
    }
    m_logger.LogInfo() << "successful initializing Fsi Com!";
    m_bReady = true;
    m_p_unprocessedBytes = new uint8_t[FSI_FRAME_SIZE]; //new 4096, actually every frame is up to 502 bytes
    m_unprocessedBytes = 0;
}

LogServerFSI::~LogServerFSI()
{
	//NvFsiComDeinit(&this->m_fsiComHandler, numChannel);
    m_logger.LogInfo() << "LogServerFSI destructed";
    m_bReady = false;
    if(nullptr != m_p_unprocessedBytes)
    {
        delete[] m_p_unprocessedBytes;
    }
}

LogServerFSI &LogServerFSI::getInstance()
{
    static LogServerFSI instance;     /*PRQA S 2328 EOF*/
    return instance;
}

void LogServerFSI::stop()
{
    m_logger.LogInfo() << "LogServerFSI stop";
    mIsStop = true;
    if(m_grabFsiLog.joinable())
    {
        m_grabFsiLog.join();
    }
    std::ignore = NvFsiComDeinit(&m_fsiComHandler, 1);
}

bool LogServerFSI::start()
{
    mIsStop = false;
    m_logger.LogInfo() << "LogServerFSI::start!";

    m_grabFsiLog = std::thread(std::bind(&LogServerFSI::grabLog, this));
    std::thread th(&LogServerFSI::thread_tcpserver, this);
    th.detach();
	return true;
}

bool LogServerFSI::grabLog(){

    bool ret = false;
    while(!mIsStop.load())     /*PRQA S 3145 EOF*/
    {
        ret = receiveMsg();
        if(!ret)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
#if defined(__LOG_SERVER_UT__)
        break;
#endif
    }

	return true;

}

/************* Recv FSI Msg through NvIPC ************/
bool LogServerFSI::receiveMsg()
{
    uint32_t            retVal;
    NvFsiComChId_t      chId;
    uint8_t             buff[FSI_FRAME_SIZE] = { 0 };
    uint32_t            readSize = 0;
    int32_t             retScoketSend = 0;

    // Unused variable
    //uint16_t            start_index = 2;
    //std::string ecuid, apid, ctid, prefix;   /* PRQA S 4107 EOF #RB_DEVIATION_PJ-W3_qacpp_4107 */
    /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
    retVal = NvFsiComWaitForEvent(&chId); /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    if(retVal > 0)
    {
        m_logger.LogError() << "error while wating for fsi event";
        return false;
    }
    retVal = NvFsiComRead(&m_fsiComHandler,
                static_cast<void*>(buff),
                m_fsiComHandler.IvcQueue.FrameSize, &readSize);

    if(retVal > 0)
    {
        m_logger.LogError() << "error while reading fsi msg";
        return false;
    }
    else
    {
        const int32_t MSG_HEAD_SIZE = 28;
        if(readSize < MSG_HEAD_SIZE)
        {
            m_logger.LogError() << "get data too short";
            return false;
        }
        else
        {
            if(0 < m_fd)
            {
                retScoketSend = (int32_t)send(m_fd, buff+2, readSize-2,0);
                
                if (retScoketSend < 0) {
                    m_logger.LogError() << "send data to dlt fail";
                }
                else
                {
                    m_logger.LogInfo() << "send data to dlt sucess!";
                }
            }
        }
#if 0
        //DLT HEADER: {'D','L','S',0x01}
        //first 2 bytes indicates the payload size
        /*PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080*/
        uint16_t frame_len = *(uint16_t*)buff; /*PRQA S 3030, 3033 EOF*/
        uint16_t actual_len = std::min(static_cast<uint16_t>(frame_len+2), FSI_FRAME_SIZE);
        const int32_t MSG_HEAD_SIZE = 28;
        std::string str;
        uint8_t* data = buff;
        if(0 != m_unprocessedBytes)
        {
            //need combine the previous bytes and the received bytes
            //printf("inherit bytes are: \n");
            // for(int i = 0; i < m_unprocessedBytes; ++i)
            // {
            //     printf("%x ", m_p_unprocessedBytes[i]);
            // }
            // printf("\n");
            /* PRQA S 3705 EOF #RB_DEVIATION_PJ-W3_certcppcm_3705 */
            std::ignore = std::copy_n(buff+2, frame_len, m_p_unprocessedBytes+m_unprocessedBytes);
            // std::ignore = memcpy(m_p_unprocessedBytes+m_unprocessedBytes, buff+2, frame_len);   /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
            data = m_p_unprocessedBytes;
            start_index = 0;
            actual_len = static_cast<uint16_t>(m_unprocessedBytes + frame_len);
            //printf("after combined, the actual len is %d\n", actual_len);
        }
        ssize_t ret = 0;
        if(0 < m_fd)
        {
            ret = send(m_fd, data,std::min(frame_len,(uint16_t)4094),0);
            if (ret < 0) {
                printf("send data to dlt fail\n");
            }
            return ret;
        }
        //printf("actual len is %d\n", actual_len);
        // for(uint16_t i = 0; i < actual_len; ++i)
        // {
        //     printf("%x ", data[i]);
        // }
        //printf("\n");
        uint16_t payload_len = 0;
        uint16_t i = 0;
        for(i=start_index; i < actual_len; ++i)  /* PRQA S 4235, 4295 EOF #RB_DEVIATION_PJ-W3_qacpp_4235_4295 */
        {
            if(static_cast<char>(data[i]) == 'D' &&     /*PRQA S 3137 EOF*/
               static_cast<char>(data[i+1U]) == 'L' &&
               static_cast<char>(data[i+2U]) == 'S' &&
               data[i+3U] == 0x01)
            {
                //first 4 bytes are {'D','L','S',0x01}
                //get the start of dlt message: i+4
                //head size: 28
                //payload length: head[30,31]
                //printf("DLS  i is %d\n", i);
                if(i+3U+MSG_HEAD_SIZE > actual_len)
                {
                    //todo: store the least data and process in next loop
                    m_unprocessedBytes = static_cast<uint16_t>(actual_len -i);
                    /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
                    std::ignore = std::copy_n(data+i, m_unprocessedBytes, m_p_unprocessedBytes);
                    //printf("a, i is %d, data is [%x] double check[%x]\n", i, data[i], m_p_unprocessedBytes[i]);
                    std::ignore = std::fill_n(m_p_unprocessedBytes+m_unprocessedBytes, FSI_FRAME_SIZE-(m_unprocessedBytes), 0);
                    //printf("a the %d bytes are not processed\n", m_unprocessedBytes);
                    return true;
                }
                payload_len = *(uint16_t*)(data+i+3U+31U-4U);
                if(payload_len > 255U)
                {
                    //this should not happen, if happen, skip this frame
                    m_logger.LogError() << "some error happens. skip this frame";
                    std::ignore = std::fill_n(m_p_unprocessedBytes, FSI_FRAME_SIZE, 0);
                    m_unprocessedBytes = 0;
                    return false;
                }
                //printf("payload_len is %d\n", payload_len);
                if(i+3U+MSG_HEAD_SIZE+payload_len > actual_len)
                {
                    //todo: store the least data and process in next loop
                    m_unprocessedBytes = static_cast<uint16_t>(actual_len -i);

                    std::ignore = std::copy_n(data+i, m_unprocessedBytes, m_p_unprocessedBytes);
                    //printf("b, i is %d, data is [%x] double check[%x]\n", i, data[i], m_p_unprocessedBytes[i]);
                    std::ignore = std::fill_n(m_p_unprocessedBytes+m_unprocessedBytes, FSI_FRAME_SIZE-(m_unprocessedBytes), 0);
                    //printf("b the %d bytes are not processed\n", m_unprocessedBytes);
                    return true;
                }
                /*PRQA S 2427 EOF #RB_DEVIATION_PJ-W3_qacpp_2427*/
                for(uint32_t j = i+8U; j < i+8U+4U; ++j)
                {
                    if(data[j] != 0) {
                        ecuid += static_cast<char>(data[j]);      /*PRQA S 4060, 4061, 3001, 3715 EOF*/
                    } else{
                        break;
                    } 
                }
                for(uint32_t j = i+18U; j < i+18U+4U; ++j)
                {
                    if(data[j] != 0) {
                        apid += static_cast<char>(data[j]);
                    } else {
                        break;
                    }
                }
                for(uint32_t j = i+22U; j < i+22U+4U; ++j)
                {
                    if(data[j] != 0) {
                        ctid += static_cast<char>(data[j]);
                    } else {
                        break;
                    }
                }
                prefix = "[" + ecuid+ "][" + apid + "][" + ctid + "]["+std::to_string((uint32_t)data[i+5U])+"]";
                std::ignore = str.assign(data+i+3U+MSG_HEAD_SIZE+1U, data+i+3+MSG_HEAD_SIZE+1U+payload_len);
                m_logger.LogInfo() << prefix+str;
                ecuid.clear();
                apid.clear();
                ctid.clear();
                i=static_cast<uint16_t>(i+3U+MSG_HEAD_SIZE+payload_len-1U);
            }
        }
        std::ignore = memset(m_p_unprocessedBytes, 0, FSI_FRAME_SIZE);
        m_unprocessedBytes = 0;
#endif

#if 0
        for(int i = 0; i < (int)readSize; ++i)
        {
            printf("0x%02x, ", buff[i]);
        }
        printf("\n");
#endif
    }
	return true;
}


void LogServerFSI::thread_tcpserver()
{
    int32_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket: ");
        std::exit(EXIT_FAILURE); /*PRQA S 5024 EOF*/
    }
    else {
        std::ignore = printf("sock is %d\n", sock);
    }

    int32_t on = 1;
    if ((setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on))) < 0) {
        perror("setsockopt failed");
        std::exit(EXIT_FAILURE);
    }
    else {
        std::ignore = printf("set sock opt success\n");
    }

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(3492); /*PRQA S 3080 EOF*/
    std::ignore = inet_pton(AF_INET, "0.0.0.0", &addr.sin_addr);

    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) { /*PRQA S 3030 EOF*/
        perror("Failed to bind address of sock!");
        std::ignore = close(sock);
        std::exit(EXIT_FAILURE);
    }

    if (listen(sock, 100) < 0) {
        perror("Failed to listen on socket: ");
        std::ignore = close(sock);
        std::exit(EXIT_FAILURE);
    }

    while (true) {
        const int32_t BUFFER_SIZE = 1024 * 1024;
        char* buffer = new char[BUFFER_SIZE];
        sockaddr_in peerAddr;
        socklen_t sockLen = sizeof(peerAddr);
        m_fd = accept(sock, reinterpret_cast<sockaddr*>(&peerAddr), &sockLen); /*PRQA S 4126 EOF*/
        std::ignore = printf("New connection received: [%d]\n", m_fd);
        while (true) {
            if (recv(m_fd, buffer, BUFFER_SIZE, 0) <= 0) {
                perror("Failed to read data from client: ");
                std::cout << "Error: " << strerror(errno) << std::endl;
                std::ignore = close(m_fd);
                m_fd = 0;
                break;
            }
            //printf("data is %s\n", buffer);
        }
    }
}

}
}