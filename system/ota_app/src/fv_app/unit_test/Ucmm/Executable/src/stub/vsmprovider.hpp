#ifndef UCMM_EXECUTABLE_VSMPROVIDER_STUB_HPP
#define UCMM_EXECUTABLE_VSMPROVIDER_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class VsmProvider
{
public:
    using Ptr = std::unique_ptr<VsmProvider>;
    virtual ~VsmProvider() = default;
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
