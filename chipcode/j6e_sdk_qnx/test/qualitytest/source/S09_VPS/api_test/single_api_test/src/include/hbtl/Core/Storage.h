// HBTL Storage

#pragma once

#include "hbtl/ADT/ArrayRef.h"
#include "hbtl/Core/Memory.h"
#include "hbtl/Support/Compiler.h"
#include <cassert>
#include <cstddef>
#include <memory>

HBTL_NAMESPACE_BEGIN {

  class HBTL_EXPORTED Storage {

  public:
    Storage(std::unique_ptr<Memory> mem, bool writeable);

    Storage(Storage &) = delete;                // uncopyable
    Storage(const Storage &) = delete;          // uncopyable
    Storage &operator=(const Storage) = delete; // uncopyable

    ~Storage() = default;

    /// create uninitialized storage. ptr is owned by storage.
    static std::shared_ptr<Storage> createUninit(size_t len, DeviceType device = DeviceType::cpu);

    /// create from existing data.
    static std::shared_ptr<Storage> createExternal(ArrayRef<char> data, DeviceType device = DeviceType::cpu);

    /// create from existing mutable data.
    static std::shared_ptr<Storage> createExternal(MutableArrayRef<char> data, DeviceType device = DeviceType::cpu);

    HBTL_NODISCARD inline bool owned() const {
      bool owned = true;
      assert(hostMem || devMem);
      if (hostMem != nullptr) {
        owned &= hostMem->owned;
      }
      if (devMem != nullptr) {
        owned &= devMem->owned;
      }
      return owned;
    }

    template <typename T> HBTL_NODISCARD bool aligned() const {
      bool aligned = true;
      assert(hostMem || devMem);

      if (hostMem != nullptr) {
        aligned &= hostMem->aligned<T>();
      }
      if (devMem != nullptr) {
        aligned &= devMem->aligned<T>();
      }
      return aligned;
    }

    HBTL_NODISCARD inline bool readonly() const { return !writeable; }

    void synchronize(DeviceType device);

    template <typename T> ArrayRef<T> getData(DeviceType device = DeviceType::cpu) {
      synchronize(device);
      return (device == DeviceType::cpu) ? hostMem->getData<T>() : devMem->getData<T>();
    }

    template <typename T> MutableArrayRef<T> getMutData(DeviceType device = DeviceType::cpu) {
      synchronize(device);
      if (device == DeviceType::cpu) {
        if (devMem != nullptr) {
          devMem->dirty = true;
        }
        return hostMem->getMutData<T>();
      } else {
        if (hostMem != nullptr) {
          hostMem->dirty = true;
        }
        return devMem->getMutData<T>();
      }
    }

    HBTL_NODISCARD size_t byteSize() const {
      if (hostMem != nullptr) {
        return hostMem->len;
      } else {
        assert(devMem != nullptr);
        return devMem->len;
      }
    }

    /// holding cpu and cuda memory
    std::unique_ptr<Memory> hostMem = nullptr;
    std::unique_ptr<Memory> devMem = nullptr;

  private:
    bool writeable; /// indicate permissions for getMutData
  };
}
HBTL_NAMESPACE_END
