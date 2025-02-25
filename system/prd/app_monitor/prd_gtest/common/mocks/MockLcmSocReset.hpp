#ifndef COMMON_MOCKS_MOCK_LCM_SOC_RESET_HPP_
#define COMMON_MOCKS_MOCK_LCM_SOC_RESET_HPP_

#include "gmock/gmock.h"

#include "ILcmSocReset.hpp"

namespace prd
{
namespace testing
{
class MockLcmSocReset : public lcm::ILcmSocReset
{
public:
    MOCK_METHOD(void, do_socreset, (const std::string &name), (override));
};

}
}

#endif /* COMMON_MOCKS_MOCK_LCM_SOC_RESET_HPP_ */
