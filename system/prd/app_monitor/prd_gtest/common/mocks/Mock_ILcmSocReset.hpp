#ifndef _IMOCKISOCRESET_HPP_INCLUDED
#define _IMOCKISOCRESET_HPP_INCLUDED

#include "gmock/gmock.h"
#include "ILcmStateReceiver.hpp"

namespace prd
{
namespace testing
{
class Mock_ILcmSocReset : public lcm::ILcmSocReset{
public:
    MOCK_METHOD1(do_socreset,void(const std::string &name));
};
}
}

#endif