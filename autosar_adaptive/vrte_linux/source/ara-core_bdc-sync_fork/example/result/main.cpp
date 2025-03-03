//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "ara/core/result.h"
#include "errorcodes.h"
using namespace ara::core;

ara::core::Result<int> is_even(int x) {
    if (x % 2 == 0) {
        return ara::core::Result<int>::FromValue(x / 2);
    } else {
        return ara::core::Result<int>::FromError(MakeErrorCode(result_errc::is_not_even, 0));
    }
}

int main() {
    for (int i = 0; i < 5; i++) {
        auto res = is_even(i);
        if (res) {
            std::cout << "Half of " << i << " is " << res.Value() << std::endl;
            ;
        } else {
            std::cout << "Error: " << res.Error().Message() << std::endl;
        }
    }
    for (const int& x : {2, 3}) {
        std::cout << "ValueOr(0) for is_even(" << x << ") yields: " << is_even(x).ValueOr(0) << std::endl;
        std::cout << "ErrorOr(<demonstration error>) for is_even(" << x
                  << ") yields: " << is_even(x).ErrorOr(MakeErrorCode(result_errc::demonstration, 1)).Message()
                  << std::endl
                  << std::endl;
    }
}
