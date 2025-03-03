/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "ServiceEntrypoint.hpp"
#include "SyscallerImpl.hpp"

// clang-format off
// The body of the program root function "main(int, char **)" is not enclosed in a catch-all try-block
// coverity[autosar_cpp14_a15_3_3_violation:FALSE] -> False positive, we don't use exceptions for handling errors - PWI #58889
// coverity[autosar_cpp14_a15_5_2_violation:FALSE] -> False positive, we don't use exceptions for handling errors - PWI #53731
// coverity[autosar_cpp14_a15_5_3_violation:FALSE] -> False positive, we don't use exceptions for handling errors - PWI #53731
// coverity[exn_spec_violation:FALSE] - PWI #58889
int main(int argc, char** argv)
{
    ara::crypto::daemon::SyscallerImpl sys{};
    ara::crypto::daemon::ServiceEntrypoint s{sys};
    // coverity[fun_call_w_exception:FALSE]  - PWI #58889
    return s.Run(argc, argv);
    // clang-format on
}
