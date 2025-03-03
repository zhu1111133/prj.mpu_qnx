#pragma once

#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"
#include <string>
#include <utility>

HBTL_NAMESPACE_BEGIN {
  class Tensor;

  /// return boolean where two tensors are element-wise equal within a tolerance.
  HBTL_EXPORTED LogicalResult allClose(const Tensor &a, const Tensor &b, float rtol = 1e-6, float atol = 1e-6,
                                       bool equalNaN = false);

  using AnalysisResult = std::pair<float, std::string>;

  /// return signal to quantization-noise ratio.
  HBTL_EXPORTED FailureOr<AnalysisResult> SignalQuantizationNoiseRatio(const Tensor &a, const Tensor &b);

  /// return cosine distance.
  HBTL_EXPORTED FailureOr<AnalysisResult> CosineDistance(const Tensor &a, const Tensor &b);

  /// return root-mean-square error
  HBTL_EXPORTED FailureOr<AnalysisResult> RootMeanSquareDeviation(const Tensor &a, const Tensor &b);

  /// return maximum quantization noise.
  HBTL_EXPORTED FailureOr<AnalysisResult> MaximumQuantizationNoise(const Tensor &a, const Tensor &b);
}
HBTL_NAMESPACE_END
