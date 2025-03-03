/// manage cuda stream
#pragma once

#include <cstdint>
#include <memory>

#include "hbtl/Support/Compiler.h"

#ifdef __cplusplus
using cudaStream_t = struct CUstream_st *;
#else
typedef struct CUstream_st *cudaStream_t;
#endif // __cplusplus

HBTL_NAMESPACE_BEGIN {

  namespace detail {
  class CudaContextImpl;
  } // namespace detail

  /// a thread local cuda context;
  class HBTL_EXPORTED CudaContext {
  public:
    ~CudaContext() = default;

    /// get the thread local cuda context
    static HBTL_EXPORTED CudaContext *get();

    int64_t getDeviceNum();
    int64_t getDevice();
    void setDevice(int64_t devId);

    cudaStream_t getStream();
    cudaStream_t *getStreamPtr();
    void synchronizeStream();

  private:
    CudaContext(); // singleton
    std::unique_ptr<detail::CudaContextImpl> impl;
  };
}
HBTL_NAMESPACE_END
