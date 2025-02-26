/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_RUNTIME_HPP
#define COM_SD_RUNTIME_HPP

#include "com/Types.hpp"
#include "sd/IRuntime.hpp"
#include "sd/Service.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace sd
{
inline namespace mockin
{
class Runtime : public IRuntime
{
public:
    static Runtime& GetInstance()
    {
        static Runtime runtime;
        return runtime;
    }

    MOCK_METHOD(Result<void>, registerSkeleton, (const com::config::ProvidedInstance&), (override));

    MOCK_METHOD(void, unregisterSkeleton, (const com::config::ProvidedInstance&), (override));

    MOCK_METHOD(Result<void>, registerProxy, (const com::config::RequiredInstance&), (override));

    MOCK_METHOD(void, offerService, (const com::config::ProvidedInstance&), (override));

    MOCK_METHOD(void, stopOfferService, (const com::config::ProvidedInstance&), (override));

    MOCK_METHOD(Result<ServiceHandleContainer>, findService, (const com::config::RequiredInstance&), (override));

    MOCK_METHOD(Result<ServiceHandleContainer>, findService, (const InstanceSpecifier&, const char*), (override));

    MOCK_METHOD(Result<FindServiceHandle>,
                startFindService,
                (const FindServiceHandler&, const com::config::RequiredInstance&),
                (override));

    MOCK_METHOD(Result<FindServiceHandle>,
                startFindService,
                (const FindServiceHandler&, const InstanceSpecifier&, const char*),
                (override));

    MOCK_METHOD(void, stopFindService, (FindServiceHandle), (override));

    MOCK_METHOD(Result<void>, checkProxyGrant, (const com::config::RequiredInstance&), (override));
};

} // namespace mockin
} // namespace sd
} // namespace com

#endif // COM_SD_RUNTIME_HPP
