/// Native kernels
#pragma once

#include "hbtl/Support/Compiler.h"
#include "hbtl/Tensor.h"

HBTL_NAMESPACE_BEGIN {
  namespace horizon {

  // image
  HBTL_EXPORTED LogicalResult Nv12ToYuv444Sub128(Tensor &yuv, const Tensor &y, const Tensor &uv);
  HBTL_EXPORTED LogicalResult Pyramid(Tensor &yuv, const Tensor &y);

  // postprocess series
  HBTL_EXPORTED LogicalResult
  DetectionPostProcessFloat(std::vector<Tensor> &outBoxes, std::vector<std::vector<float_t>> &outScores,
                            std::vector<std::vector<int64_t>> &outClsIndexes, const std::vector<Tensor> &fins,
                            const std::vector<Tensor> &anchors, const std::vector<int64_t> &clsOffsets,
                            float_t boxFilterThresh, float_t nmsIoUThresh, uint64_t nmsPreTopK, uint64_t nmsPostTopK);

  HBTL_EXPORTED LogicalResult DetectionPostProcessQuantized(
      Tensor &boxNum, Tensor &boxData, const std::vector<Tensor> &inputs, const std::vector<int64_t> &anchors,
      const std::vector<int64_t> &anchorNumVec, int64_t boxFilterThreshold, int64_t nmsThreshold, int64_t nmsMargin,
      const std::vector<int64_t> &clsIdxOffset, int64_t seed, const std::vector<int64_t> &useClipping,
      const std::vector<int64_t> &imageStrides, const std::vector<int64_t> &imageSize, int64_t inputShift);

  HBTL_EXPORTED LogicalResult FilterPostProcess(
      Tensor &boxNum, Tensor &boxData, const std::vector<Tensor> &inputs, const std::vector<int64_t> &anchors,
      const std::vector<int64_t> &anchorNumVec, int64_t boxFilterThreshold, int64_t nmsThreshold, int64_t nmsMargin,
      const std::vector<int64_t> &clsIdxOffset, int64_t seed, const std::vector<int64_t> &useClipping,
      const std::vector<int64_t> &imageStrides, const std::vector<int64_t> &imageSize, int64_t inputShift);

  HBTL_EXPORTED LogicalResult RoiAlign(Tensor &fout, const std::vector<Tensor> &fin, const std::vector<int64_t> &shape,
                                       const std::vector<int64_t> &featureStrides, int64_t samplingRation,
                                       const std::string &interpolateMode, int64_t canonicalBoxSize,
                                       int64_t canonicalLevel, const std::vector<double> &boxClipRatio);

  HBTL_EXPORTED LogicalResult Correlation(Tensor &fout, const Tensor &lhs, const Tensor &rhs, int64_t kernelSize = 1,
                                          int64_t padSize = 0, int64_t stride1 = 1, int64_t stride2 = 1,
                                          int64_t maxDisplacement = 1, bool isMultiply = true, int64_t rshift = 0,
                                          int64_t startw = 0, int64_t processDone = 0);

  } // namespace horizon
}
HBTL_NAMESPACE_END
