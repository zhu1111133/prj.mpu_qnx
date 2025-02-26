//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "example/testing/test_error_domain.h"

int main() {
    ara::core::ErrorDomain const& test = example::testing::GetTestErrorDomain();

    constexpr ara::core::ErrorCode ec =
        example::testing::MakeErrorCode(example::testing::TestErrc::kSomeExampleError, 0);

    example::testing::TestErrc err = example::testing::TestErrc::kSomeExampleError;
    ara::core::ErrorDomain::CodeType num = static_cast<example::testing::TestErrorDomain::CodeType>(err);

    std::cout << "Name: " << test.Name() << "\n";
    std::cout << "Message: " << test.Message(num) << "\n";
    std::cout << "SupportData: " << ec.SupportData() << "\n";
    std::cout << "Value: " << ec.Value() << "\n";
    std::cout << "Size of TestErrorDomain Identifier: " << 8 * sizeof(test.Id()) << " bits\n";
    std::cout << "Class TestErrorDomain is of literal type? "  //
              << (std::is_literal_type<example::testing::TestErrorDomain>::value ? "true" : "false") << "\n";

    try {
        test.ThrowAsException(ec);
    } catch (const example::testing::TestException& e) {
        std::cout << "Exception message: " << test.Message(e.Error().Value()) << "\n";
    } catch (...) {
        std::cout << "example::testing::TestException uncaught\n";
    }

    return 0;
}
