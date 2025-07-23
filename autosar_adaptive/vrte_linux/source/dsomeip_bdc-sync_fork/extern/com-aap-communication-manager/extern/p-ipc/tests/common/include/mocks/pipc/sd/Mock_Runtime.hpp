/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_SD_MOCK_RUNTIME_HPP
#define PIPC_SD_MOCK_RUNTIME_HPP

#include "mocks/pipc/rte/Mock_IRuntime.hpp"
// TODO: Can we find a way to not include this? Template?
#include "pipc/network/Socket.hpp"

namespace pipc
{
namespace sd
{
namespace mock
{
class Mock_Runtime : public rte::mock::Mock_IRuntime
{
public:
    static Mock_Runtime& GetInstance(const char* = nullptr)
    {
        static Mock_Runtime instance;
        return instance;
    }

    MOCK_METHOD0(getProcessId, const char*());

    MOCK_METHOD0(getSdSocket, network::Socket&());

    MOCK_METHOD0(threadSync, void());

    MOCK_METHOD0(sdSync, void());
};
} // namespace mock
} // namespace sd
} // namespace pipc

#endif
