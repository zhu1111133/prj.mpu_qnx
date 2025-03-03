#pragma once

#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"

HBTL_NAMESPACE_BEGIN {
  class Tensor;

  HBTL_EXPORTED hbtl::LogicalResult IdentityDiagnostic(const hbtl::Tensor &cal, const hbtl::Tensor &ref);
}
HBTL_NAMESPACE_END
