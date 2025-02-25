#ifndef COMMON_MOCKS_MOCK_GET_OPT_HELPER_HPP_
#define COMMON_MOCKS_MOCK_GET_OPT_HELPER_HPP_

#include "gmock/gmock.h"

#include "IGetOptHelper.hpp"

namespace prd
{
namespace testing
{

class MockGetOptHelper : public IGetOptHelper {
public:
    MOCK_METHOD5(getopt_long,
        int(int argc, char* const* argv, const char* optstring,
            const struct option* longopts, int* longindex));
};
}
}

#endif /* COMMON_MOCKS_MOCK_GET_OPT_HELPER_HPP_ */
