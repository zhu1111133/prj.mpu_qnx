/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_RUNTIME_HPP
#define COM_SD_RUNTIME_HPP

#include "sd/IRuntime.hpp"

namespace com
{
namespace sd
{
inline namespace stub
{
class Runtime : public IRuntime
{
protected:
    Runtime()
    {
    }

public:
    /**
     * @brief Returns the runtime instance.
     */
    static Runtime& GetInstance(const char* = nullptr)
    {
        static Runtime runtime{};
        return runtime;
    }

    Result<void> registerSkeleton(ServiceId, const InstanceIdentifier&) override
    {
        return Result<void>::FromValue();
    }

    void unregisterSkeleton(ServiceId, const InstanceIdentifier&) override
    {
    }

    Result<void> registerProxy(ServiceId, const InstanceIdentifier&) override
    {
        return Result<void>::FromValue();
    }

    void offerService(ServiceId, const InstanceIdentifier&) override
    {
    }

    void stopOfferService(ServiceId, const InstanceIdentifier&) override
    {
    }

    Result<ServiceHandleContainer> findService(ServiceId, const InstanceIdentifier&) override
    {
        return Result<ServiceHandleContainer>::FromValue();
    }

    Result<ServiceHandleContainer> findService(ServiceId, const ara::core::InstanceSpecifier&) override
    {
        return Result<ServiceHandleContainer>::FromValue();
    }

    Result<FindServiceHandle> startFindService(const FindServiceHandler&, ServiceId, const InstanceIdentifier&) override
    {
        return Result<FindServiceHandle>::FromValue();
    }

    Result<FindServiceHandle> startFindService(const FindServiceHandler&,
                                               ServiceId,
                                               const ara::core::InstanceSpecifier&) override
    {
        return Result<FindServiceHandle>::FromValue();
    }

    void stopFindService(FindServiceHandle) override
    {
    }
};

} // namespace stub
} // namespace sd
} // namespace com

#endif // COM_SD_RUNTIME_HPP
