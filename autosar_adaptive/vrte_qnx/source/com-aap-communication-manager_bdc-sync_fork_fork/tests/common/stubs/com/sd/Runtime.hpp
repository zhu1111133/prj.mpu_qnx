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

    Result<void> registerSkeleton(const VersionedServiceId&, const VersionedInstanceIdentifier&) override
    {
        return Result<void>::FromValue();
    }

    void unregisterSkeleton(const VersionedServiceId&, const VersionedInstanceIdentifier&) override
    {
    }

    Result<void> registerProxy(const VersionedServiceId&, const VersionedInstanceIdentifier&) override
    {
        return Result<void>::FromValue();
    }

    void offerService(const VersionedServiceId&, const VersionedInstanceIdentifier&) override
    {
    }

    void stopOfferService(const VersionedServiceId&, const VersionedInstanceIdentifier&) override
    {
    }

    Result<ServiceHandleContainer> findService(const VersionedServiceId&,
                                                        const RequiredVersionedInstanceIdentifier&) override
    {
        return Result<ServiceHandleContainer>::FromValue();
    }

    Result<ServiceHandleContainer> findService(const VersionedServiceId&,
                                                        const RequiredVersionedInstanceIdentifierContainer&) override
    {
        return Result<ServiceHandleContainer>::FromValue();
    }

    Result<FindServiceHandle> startFindService(const FindServiceHandler&,
                                               const VersionedServiceId&,
                                               const RequiredVersionedInstanceIdentifier&) override
    {
        return Result<FindServiceHandle>::FromValue();
    }

    Result<FindServiceHandle> startFindService(const FindServiceHandler&,
                                               const VersionedServiceId&,
                                               const RequiredVersionedInstanceIdentifierContainer&) override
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
