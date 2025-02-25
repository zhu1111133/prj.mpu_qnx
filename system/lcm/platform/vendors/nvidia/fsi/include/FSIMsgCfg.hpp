
#ifndef LCM_FSI_MSG_DEFINE_H_
#define LCM_FSI_MSG_DEFINE_H_

namespace stm
{
namespace pm
{

// fsi shutdown user type, sync with FSI
constexpr const uint8_t  UNKNOWN_USER               = 0x00u;
constexpr const uint8_t  SHUTDOWN_USER              = 0x01u;
constexpr const uint8_t  SUSPEND_USER               = 0x02u;

constexpr const uint8_t  kMsgIdNotifyMissionMode    = 0x1Au;
constexpr const uint8_t  kMsgIdSignalShutdown       = 0x1Bu;

constexpr const uint8_t  kPayloadLenth              = 0x01u;
constexpr const uint8_t  kBufferSize                = 0x03u;

}  // namespace iPC
}  // namespace stm

#endif
