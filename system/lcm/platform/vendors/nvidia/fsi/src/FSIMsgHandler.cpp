#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "FSIMsgHandler.hpp"

#include <vector>

namespace stm
{
namespace pm
{

FSIHandler::FSIHandler()
  : m_compatibleApp("nvidia,tegra-fsicom-lcm-app")
  , _fsiComHandler{0,{}}
  , _bReady{false}
{
    // LOG_DEBUG;
    static_cast<void>(init());
}

FSIHandler::~FSIHandler()
{
    // LOG_DEBUG;

    static_cast<void>(NvFsiComDeinit(&this->_fsiComHandler, 1));
}

int32_t FSIHandler::init()
{
    int32_t err_code = 0;

    err_code = NvFsiComGetNodeInfo(&_fsiComHandler, 1, m_compatibleApp.c_str());
    if (err_code != 0) {
        LOG_ERROR << "Reading channel configuration failed" << m_compatibleApp << ":" << err_code;
        return -1;
    }

    err_code = NvFsiComInit(&_fsiComHandler, 1);
    if (err_code != 0) {
        //LOG_ERROR << ((-EBUSY == err_code) ? "FsiCom has been initialized already" : "Initializing FsiCom Channels failed");
        LOG_DEBUG << "NvFsi Com handler init failed ";
        return -1;
    } else {
        LOG_DEBUG << "NvFsi Com handler init ok ";
    }

    _bReady = true;

    return err_code;
}

bool FSIHandler::sendFSIMsg(uint8_t *buffer, uint32_t len)
{
    int32_t retVal = -1;
    uint32_t write_size = 0;

    if(false == _bReady)
    {
        LOG_ERROR << "write data failed due to fsi com is not ready ";
        return 0;
    }

    if (buffer == nullptr)
    {
        LOG_ERROR << "write data is null ";
        return 0;
    }

    retVal = NvFsiComWrite(&_fsiComHandler, static_cast<void*>(buffer), len, &write_size);

    if (retVal != 0) {
        LOG_ERROR << "send_fsi_msg - write failed";
        return 0;
    }

    if (len != write_size) {
        LOG_ERROR << "send_fsi_msg - len, write_size(" << len << "," << write_size << ") not matched";
        return 0; 
    }

    // if(retVal != 0)
    // {
    //     LOG_ERROR << "failed to write tx msg_payload:" << retVal;
    // }
    // else
    // {
    //     LOG_DEBUG<< "write " << write_size << " to " << m_compatibleApp << " successfully";
    // }

    return retVal;
}


}  // namespace inc
}  // namespace stm

