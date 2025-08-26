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

// making sure that everything complies if compiler flag -fno-exceptions is set

#include "ara/core/abort.h"
#include "ara/core/array.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"
#include "ara/core/future.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/internal/result_storage.h"
#include "ara/core/internal/state.h"
#include "ara/core/internal/unique_function.h"
#include "ara/core/internal/variant_internal.hpp"
#include "ara/core/map.h"
#include "ara/core/optional.h"
#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "ara/core/span.h"
#include "ara/core/steady_clock.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"


/// @page UnitComponentBinaryGenericTestSpec
/// @{
/// @verbatim embed:rst:leading-slashes
///
///      **Test Design:**
///
///          GoogleTest Framework is used. There are no external dependencies that require mocking, this test only relies
///          on the Operating System and C++ library constructs. The tests are used for verification of MOCK EXPECT_CALLS
///          and API return values. In cases of non-recoverable errors where an exception is expected from the underlying
///          ``std::_`` type, the tests verify that the program aborts using the ASSERT_EXIT/DEATH GoogleTest macros.
///
///      **Test Environment & Preparation:**
///
///          A clean image of all supported Operating Systems is used as the base, onto which all tests that are expected
///          to be executed and their respective dependencies (in this case, the GoogleTest libraries) are copied onto.
///          For source-code instrumentation in order to generate code coverage reports, the CTC++ tool library is also 
///          deployed on the test image. The JSPL tooling scripts are used to achieve this, via the pytatoo framework.
///
///      **Test Execution:**
///
///          Once the test image is prepared, it is started on the respective target platforms. The pytatoo framework
///          offers a set of utilities that are used to remotely execute the tests on the target from the host, which
///          is followed by transferring the test results to the host via an ssh session. The test results are parsed
///          using python scripts from the pytatoo framework to classify results into their respective categories for
///          the standard reports in the documentation, and CTC++ provides utilities that help collect the instrumented
///          source-code object files and parse/render them into an HTML report that is included in the documentation.
///
///      **Expected Result:**
///
///          All the individual test-cases defined below must pass successfully, without reporting any errors.
///
/// @endverbatim
/// @}

int main() {
}
