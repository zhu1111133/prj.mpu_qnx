#ifndef DELIVERABLES_SRC_APP_LAUNCHER_INC_APL_IPROCESS_HPP_
#define DELIVERABLES_SRC_APP_LAUNCHER_INC_APL_IPROCESS_HPP_

#include "utils/AppInstId.hpp"

namespace prd
{
namespace apl
{

class IProcess
{
public:
    enum class AppTermState : uint8_t
    {
        TERM_SUCCESS = 0,
        TERM_FAILURE,
        TERM_IGNORED
    };

    virtual ~IProcess() noexcept = default;

    virtual void running(AppInstId app_id) = 0;
    virtual void terminating(AppInstId app_id) = 0;
    virtual void terminated(AppInstId app_id, AppTermState status) = 0;
};
}
}

#endif
