#ifndef UCM_EXECUTABLE_DRIVEUPDATERPROVIDER_STUB_HPP
#define UCM_EXECUTABLE_DRIVEUPDATERPROVIDER_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
class DriveUpdaterProvider
{
public:
    using Ptr = std::unique_ptr<DriveUpdaterProvider>;
    virtual ~DriveUpdaterProvider() = default;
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
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
