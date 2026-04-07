#ifndef UCMM_EXECUTABLE_FUNCTIONMANAGER_STUB_HPP
#define UCMM_EXECUTABLE_FUNCTIONMANAGER_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class FunctionManager
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;
    virtual ~FunctionManager() = default;
    virtual void start()
    {
        started = true;
    }
    virtual void stop()
    {
        stopped = true;
    }

    bool started{false};
    bool stopped{false};
};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
