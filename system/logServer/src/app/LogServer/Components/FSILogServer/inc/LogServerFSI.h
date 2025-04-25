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


#ifndef LOG_SERVER_FSI_H
#define LOG_SERVER_FSI_H

//./driveos/safety/drive-qnx-safety/auto-safety/ccplex_sf/Fsi-ccplex-com/inc/NvFsiComTypes.h
//./driveos/standard/drive-qnx/auto-safety/ccplex_sf/Fsi-ccplex-com/inc/NvFsiComTypes.h
/* Include NvFsiCom-libs */
#include "NvFsiComTypes.h"
#include "NvFsiCom.h"
#include <csignal>     /*PRQA S 5187 EOF*/

#include <cstdio>     /*PRQA S 5188 EOF*/
#include <cstdlib>
#include <vector>
#include <string>
#include <iostream>
#include <cstdarg>
#include <initializer_list>
#include <map>
#include <arpa/inet.h>
#include <netinet/in.h>
// #include <sys/types.h>
#include <sys/socket.h>

#include "ara/core/initialization.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/log/logger.h"

//#include "Common.h"

namespace wave3 {
namespace log {

const uint8_t FSI_CHANNEL_ID = 3;
const uint16_t FSI_FRAME_SIZE = 4096;

typedef struct fsiData
{
    uint8_t src;
    uint8_t msg_id;
    std::vector<uint8_t> data;
} FsiData;

class LogServerFSI     /*PRQA S 2614, 2617 EOF*/
{
public:
	LogServerFSI(LogServerFSI const&) = delete;
    LogServerFSI(LogServerFSI&&) = delete;
    LogServerFSI& operator=(LogServerFSI const&) = delete;
    LogServerFSI& operator=(LogServerFSI &&) = delete;
    ~LogServerFSI();

	ara::log::Logger m_logger;

	static LogServerFSI &getInstance();

	virtual bool grabLog();

	bool start();

	bool receiveMsg();

	void stop();


//  void registerCallback(uint8_t src, uint8_t msg_id, uint16_t id, void *refPtr, std::function<bool(void *, uint8_t, std::vector<uint8_t>)> cbk);

protected:

private:

	LogServerFSI() ;
    const std::string 	m_compatibleApp = "nvidia,tegra-fsicom-dlt-app";
	//const std::string 	m_compatibleApp = "nvidia,tegra-fsicom-thermal-status-app"; //fine
	//const std::string 	m_compatibleApp = "nvidia,tegra-fsicom-ComGW-app-High-Priority"; //fine
	void initNvFsiCom();

	void thread_tcpserver();
    int m_fd;

    NvFsiComHandle_t 	m_fsiComHandler;
	uint8_t				numChannel;
	bool 				m_bReady;
    std::atomic_bool mIsStop;
	std::thread m_grabFsiLog;
	uint8_t* m_p_unprocessedBytes;
	uint16_t m_unprocessedBytes;
};

}
}

#endif /* LOG_SERVER_FSI_H */
