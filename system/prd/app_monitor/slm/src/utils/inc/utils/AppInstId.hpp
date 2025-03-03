#ifndef UTILS_IAPPINSTID_HPP_INCLUDED
#define UTILS_IAPPINSTID_HPP_INCLUDED
#include <stdint.h>
#include <vector>
#include <limits>
#include "utils/PrimaryConfig.hpp"

namespace prd
{
enum class AppInstId : uint32_t
{
    INVALID = std::numeric_limits<uint32_t>::max(),
    FIRST_VALID_ID = 0
};

typedef std::vector<AppInstId> AppInstIds;

namespace app_inst_id
{

inline AppInstId FromId(uint32_t id)
{
    return static_cast<AppInstId>(id); /*PRQA S 4899 ++ #RB_DEVIATION_PJ-W3_qacpp_4899*/
}
}

} /* namespace prd */

#endif
