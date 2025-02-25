#ifndef APP_LAUNCHER_INC_APL_IPIDTRACER_HPP_INCLUDED
#define APP_LAUNCHER_INC_APL_IPIDTRACER_HPP_INCLUDED

#include "utils/AppInstId.hpp"

namespace prd
{
namespace apl
{

/// @brief trace pid
class IPidTracer
{
public:
    virtual ~IPidTracer() noexcept = default;

    virtual void set_running(AppInstId app_id) = 0;
    virtual void set_terminated(AppInstId app_id) = 0;    
};

}  // namespace apl
}  // namespace prd

#endif // APP_LAUNCHER_INC_APL_IPIDTRACER_HPP_INCLUDED
