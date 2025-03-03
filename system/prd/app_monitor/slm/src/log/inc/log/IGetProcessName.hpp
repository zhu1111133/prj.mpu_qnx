#ifndef SRC_LOG_INC_LOG_IGETPROCESSNAME_HPP_
#define SRC_LOG_INC_LOG_IGETPROCESSNAME_HPP_

#include <stdint.h>
#include "utils/AppInstId.hpp"

namespace prd
{
namespace log
{
class IGetProcessName
{
public :
    /// @brief Destructor
    virtual ~IGetProcessName() noexcept = default;
    virtual bool get_process_name(AppInstId app_id, const char** process_name) const = 0;
};

}/* namespace log */
}/* namespace prd */
#endif /* SRC_LOG_INC_LOG_IGETPROCESSNAME_HPP_ */
