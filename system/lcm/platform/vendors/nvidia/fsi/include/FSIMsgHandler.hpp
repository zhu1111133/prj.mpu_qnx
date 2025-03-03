#ifndef MSG_HANDLER_FSI_HPP_
#define MSG_HANDLER_FSI_HPP_

#include "NvFsiCom.h"
#include "FSIMsgCfg.hpp"

namespace stm
{
namespace pm
{

class FSIHandler final
{
public:
    bool sendFSIMsg(uint8_t *buffer, uint32_t len);

    FSIHandler();
    ~FSIHandler();
    FSIHandler(FSIHandler const &) = delete;
    FSIHandler &operator=(FSIHandler const &) & = delete;
    FSIHandler(FSIHandler &&) = delete;
    FSIHandler &operator=(FSIHandler &&) & = delete;
private:
    int32_t init();

    const std::string m_compatibleApp;
    NvFsiComHandle_t _fsiComHandler;

    bool _bReady;
};

}  // namespace inc
}  // namespace stm

#endif
