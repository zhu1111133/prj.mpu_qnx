#ifndef GET_PID_IPID_COLLECT_PROGRESSOR_HPP_
#define GET_PID_IPID_COLLECT_PROGRESSOR_HPP_
#include <stdint.h>
#include <sys/types.h>
#include <unistd.h>

#include <string>

#include "utils/AppInstId.hpp"

namespace prd
{

class IPidCollectProgressor
{
public:
    /// @brief used to notify the pair of app_id and pid
    /// @param app_id 
    /// @param pid 
    virtual void collect_data(AppInstId app_id, pid_t pid) = 0;
    virtual ~IPidCollectProgressor() noexcept = default;
};

}  // namespace prd

#endif /* GET_PID_IPID_COLLECT_PROGRESSOR_HPP_ */
