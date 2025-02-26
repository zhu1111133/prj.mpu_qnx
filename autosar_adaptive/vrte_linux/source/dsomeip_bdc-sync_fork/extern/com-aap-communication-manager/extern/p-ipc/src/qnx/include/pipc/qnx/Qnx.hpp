/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_QNX_QNX_HPP
#define PIPC_QNX_QNX_HPP

namespace pipc
{
namespace qnx
{
/** @brief Redirection to MsgReceive_r. */
static inline ssize_t MsgReceive_r(int chid, void* msg, int bytes, struct _msg_info* info)
{
    return ::MsgReceive_r(chid, msg, bytes, info);
}

} // namespace qnx
} // namespace pipc

#endif // PIPC_QNX_QNX_HPP
