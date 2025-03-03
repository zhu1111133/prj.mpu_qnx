#ifndef PRD_IEXECINFO_HPP_
#define PRD_IEXECINFO_HPP_
#include <vector>
#include <sys/types.h>
#include "utils/AppInstId.hpp"
#include "node_parser/node.hpp"

namespace prd
{
namespace pm
{

class IExecInfo
{
public:
    virtual ~IExecInfo() noexcept = default;

    virtual bool init(const node_parser::Nodes &root_nodes) = 0;

    virtual AppInstId get_appid(const pid_t pid) = 0;
    virtual pid_t get_pid(AppInstId app_id) = 0;
    virtual bool set_pid(AppInstId app_id, const pid_t pid) = 0;
    virtual bool reset_pid(AppInstId app_id) = 0;
};

} /* namespace pm */
} /* namespace prd */

#endif /* PRD_IEXECINFO_HPP_ */
