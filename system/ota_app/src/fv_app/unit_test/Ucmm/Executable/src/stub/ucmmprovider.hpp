#ifndef UCMM_EXECUTABLE_UCMMPROVIDER_STUB_HPP
#define UCMM_EXECUTABLE_UCMMPROVIDER_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class UCMMProvider
{
public:
    using Ptr = std::unique_ptr<UCMMProvider>;
    virtual ~UCMMProvider() = default;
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
