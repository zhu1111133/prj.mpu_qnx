#ifndef OTACLIENT_CMDLINE_HPP_STUB
#define OTACLIENT_CMDLINE_HPP_STUB

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{

enum class CmdlineParseError : int32_t {
    Success = 0,
    OpenFailed = -1,
    CacheFailed = -2,
    OptionTooLong = -3,
    InvalidOption = -4,
    InvalidValue = -5,
    BufferTooSmall = -6
};

struct IsSecurebootResult {
    bool is_secureboot;
    CmdlineParseError error;
};

inline bool& stubSecurebootEnabledStorage()
{
    static bool value = false;
    return value;
}

inline CmdlineParseError& stubSecurebootErrorStorage()
{
    static CmdlineParseError value = CmdlineParseError::Success;
    return value;
}

inline void stubSetSecurebootResult(bool isSecureboot, CmdlineParseError error)
{
    stubSecurebootEnabledStorage() = isSecureboot;
    stubSecurebootErrorStorage() = error;
}

inline void stubResetSecurebootResult()
{
    stubSetSecurebootResult(false, CmdlineParseError::Success);
}

inline IsSecurebootResult ota_is_secureboot()
{
    return {stubSecurebootEnabledStorage(), stubSecurebootErrorStorage()};
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // OTACLIENT_CMDLINE_HPP_STUB