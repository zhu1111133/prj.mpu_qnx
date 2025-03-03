//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/qnx/Channel.hpp"

#include "pipc/logger/Logger.hpp"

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
// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Function receive() of the Channel class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
/* RULECHECKER_comment(1, 1, check_member_function_missing_const, "qnx system is called", true_no_defect) */
bool Channel::receive(Message<void>& msg, size_t size, struct _msg_info& info, int& replyToken)
{
    // Go into blocking mode until a message is received on this channel
    // or it is closed

    bool ret{true};
    bool isRecv{true};
    do
    {
        // Low-level QNX callback with parameters:
        // - 0: The channel id from name_attach
        // - 1: Pointer to the message buffer
        // - 2: Size of the buffer
        // - 3: info struct with some info about the sender
        int recvid = static_cast<int>(MsgReceive_r(attach_->chid, &msg, size, &info));
	// int recvid  = 0;
        replyToken = recvid;
        // Handle message
        if (recvid > 0)
        {
            // Check for unexpected (system) message
            // We ignore it like in the QNX example
            // (http://www.qnx.com/developers/docs/qnxcar2/index.jsp?topic=%2Fcom.qnx.doc.neutrino.technotes%2Ftopic%2Fasync_messaging_Example6.html)
            if ((msg.pulse.type > static_cast<uint16_t>(_IO_BASE)) && (msg.pulse.type <= static_cast<uint16_t>(_IO_MAX)))
            {
                PIPC_LOG_WARN() << "Received incompatible qnx msg header.";
                ::MsgError(recvid, ENOSYS);
            }
            // Handle connect request, if gns is enabled
            // TODO: Not sure if this is required only for networks...
            else if (msg.pulse.type == static_cast<uint16_t>(_IO_CONNECT))
            {
                // PIPC_LOG_DEBUG() << "Gns enabled, sending ack..." ;
                ::MsgReply(recvid, EOK, NULL, 0UL);
            }
            // Normal message received
            else
            {
                isRecv = false;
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
                isRecv = false;
                break;
            }
            case _PULSE_CODE_COIDDEATH:
            {
                PIPC_LOG_WARN() << "Received unexpected qnx pulse COIDDEATH, coid: " << msg.pulse.value.sival_int;
                break;
            }
            default:
            {
                PIPC_LOG_WARN() << "Received unexpected qnx pulse with unknown code: " << msg.pulse.code;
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
                ret    = false;
                isRecv = false;
            }
            // Some error
            if (-recvid != EINTR)
            {
                PIPC_LOG_WARN() << "Unknown error from qnx MsgReceive_r: " << -recvid;
            }
        }
    } while (isRecv);

    return ret;
}

} // namespace qnx
} // namespace pipc
