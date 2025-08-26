/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/qnx/Channel.hpp"

#include "pipc/Logger.hpp"

namespace pipc
{
namespace qnx
{
Channel::~Channel()
{
    close();
}

void Channel::create()
{
    if (!isOpen_)
    {
        attach_ = name_attach(NULL, name_, 0U);
        isOpen_ = true;
    }
}

void Channel::close()
{
    if (isOpen_)
    {
        static_cast<void>(name_detach(attach_, 0U));
        isOpen_ = false;
    }
}

bool Channel::receive(Message<void>& msg, size_t size, struct _msg_info& info, int& replyToken)
{
    // Go into blocking mode until a message is received on this channel
    // or it is closed
    do
    {
        // Low-level QNX callback with parameters:
        // - 0: The channel id from name_attach
        // - 1: Pointer to the message buffer
        // - 2: Size of the buffer
        // - 3: info struct with some info about the sender
        int recvid = MsgReceive_r(attach_->chid, &msg, size, &info);
        replyToken = recvid;
        // Handle message
        if (recvid > 0)
        {
            // Check for unexpected (system) message
            // We ignore it like in the QNX example
            // (http://www.qnx.com/developers/docs/qnxcar2/index.jsp?topic=%2Fcom.qnx.doc.neutrino.technotes%2Ftopic%2Fasync_messaging_Example6.html)
            if ((msg.pulse.type > _IO_BASE) && (msg.pulse.type <= _IO_MAX))
            {
                PIPC_LOG_WARN() << "Received incompatible qnx msg header." << std::endl;
                ::MsgError(recvid, ENOSYS);
            }
            // Handle connect request, if gns is enabled
            // TODO: Not sure if this is required only for networks...
            else if (msg.pulse.type == _IO_CONNECT)
            {
                // std::cout << "Gns enabled, sending ack..." << std::endl;
                ::MsgReply(recvid, EOK, NULL, 0UL);
            }
            // Normal message received
            else
            {
                return true;
            }
        }
        // Handle pulse
        else if (recvid == 0)
        {
            switch (msg.pulse.code)
            {
            case _PULSE_CODE_DISCONNECT:
            {
                ConnectDetach(msg.pulse.scoid);
                return true;
                break;
            }
            case _PULSE_CODE_COIDDEATH:
            {
                PIPC_LOG_WARN() << "Received unexpected qnx pulse COIDDEATH, coid: " << msg.pulse.value.sival_int
                                << std::endl;
                break;
            }
            default:
            {
                PIPC_LOG_WARN() << "Received unexpected qnx pulse with unknown code: " << msg.pulse.code << std::endl;
                break;
            }
            }
        }
        // recvid contains a return code
        else
        {
            // Channel has been closed
            if (-recvid == ESRCH)
            {
                return false;
            }
            // Some error
            else if (-recvid != EINTR)
            {
                PIPC_LOG_WARN() << "Unknown error from qnx MsgReceive_r: " << -recvid << std::endl;
            }
        }
    } while (true);
}

} // namespace qnx
} // namespace pipc
