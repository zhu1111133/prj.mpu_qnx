// HBTL Memory
#pragma once

#include "hbtl/ADT/ArrayRef.h"
#include "hbtl/Support/Compiler.h"
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>

HBTL_NAMESPACE_BEGIN {

  enum DeviceType : size_t {
    cpu = 0,
    cuda = 1,
  };

  class HBTL_EXPORTED Memory {
  public:
    Memory(void *ptr, size_t len, bool owned, DeviceType device, int64_t deviceId, bool pinned)
        : ptr(ptr), len(len), owned(owned), device(device), deviceId(deviceId), pinned(pinned) {
      assert(len > 0);
    }

    ~Memory();

    Memory(Memory &) = delete;
    Memory(const Memory &) = delete;
    Memory &operator=(const Memory) = delete;

    // moveable
    Memory(Memory &&rhs) = default;
    Memory &operator=(Memory &&) = default;

    template <typename T> HBTL_NODISCARD bool aligned() const {
      return (len % sizeof(T) == 0U); // address alignment is not guaranteed.
    }

    template <typename T> HBTL_NODISCARD inline size_t size() const {
      assert(aligned<T>() && "alignment violation");
      return len / sizeof(T);
    }

    template <typename T> inline const T *data() const {
      assert(aligned<T>() && "alignment violation");
      return reinterpret_cast<const T *>(ptr);
    }

    template <typename T> inline T *data() {
      assert(aligned<T>() && "alignment violation");
      return reinterpret_cast<T *>(ptr);
    }

    template <typename T> inline ArrayRef<T> getData() const {
      return ArrayRef<T>(data<T>(), size<T>());
    } // use initializer_list will cause bool type ambiguous

    template <typename T> inline MutableArrayRef<T> getMutData() { return {data<T>(), size<T>()}; }

    void *ptr = nullptr;
    size_t len = 0U;

    bool owned = true; // owned ptr, release ptr when deconstruct

    DeviceType device = DeviceType::cpu;
    int64_t deviceId = -1;
    bool pinned = false;
    bool dirty = false; // controlled by storage class
  };

  class HBTL_EXPORTED CpuMemory : public Memory {
  public:
    CpuMemory(void *ptr, size_t len, bool owned, bool pinned) : Memory(ptr, len, owned, DeviceType::cpu, -1, pinned) {}
    ~CpuMemory() = default;

    static std::unique_ptr<Memory> createUninit(size_t len, bool pinned);
    static std::unique_ptr<const Memory> createExternal(ArrayRef<char> data, bool pinned);
    static std::unique_ptr<Memory> createExternal(MutableArrayRef<char> data, bool pinned);
  };

  class HBTL_EXPORTED CudaMemory : public Memory {
  public:
    CudaMemory(void *ptr, size_t len, bool owned, int64_t deviceId)
        : Memory(ptr, len, owned, DeviceType::cuda, deviceId, false) {}

    static std::unique_ptr<Memory> createUninit(size_t len);
    static std::unique_ptr<const Memory> createExternal(ArrayRef<char> data);
    static std::unique_ptr<Memory> createExternal(MutableArrayRef<char> data);
  };
}
HBTL_NAMESPACE_END
