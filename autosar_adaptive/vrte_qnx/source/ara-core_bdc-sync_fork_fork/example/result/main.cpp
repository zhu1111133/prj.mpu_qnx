// =============================================================================================
// C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
/// (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <tuple>
#include <utility>

#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "errorcodes.h"

using namespace ara::core;

/// @brief Result demonstration
///
/// This is a small example which demonstrates how to use the ara::core::Result type and error codes in general.
///
/// The expected output of the example looks as follows:
///
/// Half of 0 is 0
/// Error: number is not even
/// Half of 2 is 1
/// Error: number is not even
/// Half of 4 is 2
/// ValueOr(0) for is_even(2) yields: 1
/// ErrorOr("Even") for is_even(2) yields: this is a demo error
/// 
/// ValueOr(0) for is_even(3) yields: 0
/// ErrorOr("Even") for is_even(3) yields: number is not even

ara::core::Result<std::int32_t> is_even(std::int32_t x) {
    if (x % 2 == 0) {
        return ara::core::Result<std::int32_t>::FromValue(x / 2);
    } else {
        return ara::core::Result<std::int32_t>::FromError(MakeErrorCode(result_errc::is_not_even, 0));
    }
}

// Neither of the 2 Result instances below should fail the build due to a compiler warning when -Wmaybe-uninitialized
// & -Werror are set together with -Os optimization, complaining that the value of res1 or res2 may be uninitialized.
void is_uninitialized() {
    ara::core::Result<void> res1 {};

    ara::core::Promise<void> promise;
    promise.set_value();
    auto future = promise.get_future();

    res1 = future.GetResult();
    (void)res1.Value();

    ara::core::Result<void> res2;
    (void)res2.Value();
}

int main() {
    // Test function added for AZB #49290, only checks for compiler warnings
    is_uninitialized();

    for (std::int32_t i = 0; i < 5; i++) {
        auto res = is_even(i);
        if (res.HasValue()) {
            std::cout << "Half of " << i << " is " << res.Value() << std::endl;
        } else {
            std::cout << "Error: " << res.Error().Message() << std::endl;
        }
    }
    for (const std::int32_t& x : {2, 3}) {
        std::cout << "ValueOr(0) for is_even(" << x << ") yields: " << is_even(x).ValueOr(0) << std::endl;
        std::cout << "ErrorOr(<demonstration error>) for is_even(" << x
                  << ") yields: " << is_even(x).ErrorOr(MakeErrorCode(result_errc::demonstration, 1)).Message()
                  << std::endl
                  << std::endl;
    }
}
