/// \file
/// \ref Variable Module
///
/// \author Horizon Robotics, Inc
/// \copyright All rights reserved
/// \header_detail_c

// IWYU pragma: private, include "hbrt4-c/hbrt4-c.h"

#pragma once

#include "hbrt4-c/Detail/Compiler.h"

HBRT4_PRIV_C_EXTERN_C_BEGIN

/// \addtogroup Variable
/// @{

/// The operator enum to show the operator that defines the variable
/// \since \CURRENT_HBRT4_VERSION
enum Hbrt4OperatorEnum {

  /// Unknown operator. Only used when there is an error
  /// \since \CURRENT_HBRT4_VERSION
  HBRT4_OPERATOR_ENUM_UNKNOWN = 0,

  /// A operator not representable by this enum
  /// \since \CURRENT_HBRT4_VERSION
  HBRT4_OPERATOR_ENUM_CUSTOM = 1,

  /// A onnx "Conv" operator
  ///
  /// \see <https://onnx.ai/onnx/operators/onnx__Conv.html#l-onnx-doc-conv>
  /// \since \CURRENT_HBRT4_VERSION
  HBRT4_OPERATOR_ENUM_CONV = 2,
};
HBRT4_PRIV_TYPEDEF_ENUM(Hbrt4OperatorEnum);

/// @}

HBRT4_PRIV_C_EXTERN_C_END
