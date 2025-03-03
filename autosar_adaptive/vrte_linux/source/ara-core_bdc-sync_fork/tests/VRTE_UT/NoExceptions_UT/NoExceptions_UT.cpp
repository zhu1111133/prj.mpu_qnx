/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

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
#include "ara/core/optional_error.h"
#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "ara/core/set.h"
#include "ara/core/span.h"
#include "ara/core/steady_clock.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"
#include "ara/core/variant.h"
#include "ara/core/vector.h"

int main() {
}
