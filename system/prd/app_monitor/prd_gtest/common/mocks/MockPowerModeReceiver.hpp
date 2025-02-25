#ifndef COMMON_MOCKS_MOCK_POWER_MODE_RECEIVER_HPP_
#define COMMON_MOCKS_MOCK_POWER_MODE_RECEIVER_HPP_

#include "gmock/gmock.h"

#include "factory/PowerModeReceiver.hpp"
#include "lcm_client/LcmClientCb.hpp"
#include "utils/PrdFdbus.h"

namespace prd
{

namespace testing
{
class MockPowerModeReceiver : public lcm::PowerModeReceiver
{
public:
    MOCK_METHOD(void, SetCb, (std::shared_ptr<prd::lcm::LcmClientCb> &cb), (override));
    MOCK_METHOD(void, init, (CBaseWorker &worker), (override));
    MOCK_METHOD(void, start, (), (override));
    MOCK_METHOD(void, stop, (), (override));
    MOCK_METHOD(void, ResetSoc, (const std::string &name), (override));
    MOCK_METHOD(bool, Connected, (), (const override));
};

} // namespace lcm

namespace lcm
{

// static
PowerModeReceiver* PowerModeReceiver::Create()
{
    return new testing::MockPowerModeReceiver();
}

}  // namespace testing

} // namespace prd


#endif /* COMMON_MOCKS_MOCK_POWER_MODE_RECEIVER_HPP_ */
