#pragma once

#include "ude/public/Common.h"
#include "ude/public/Compiler.h"
#include "ude/public/Library.h"
#include "ude/public/Status.h"
#include <cstddef>
#include <dlfcn.h>
#include <string>

namespace ude {

class Module {
public:
  using dl_handle = void *;
  Module(const std::string &path) : path(path) { // NOLINT
  }

  Status load() {
    dl_handle handle = dlopen(path.c_str(), RTLD_LAZY);

    assert(handle != NULL && "dlopen path failed"); // NOLINT
    this->handle = handle;

    auto f = reinterpret_cast<UdeLibrary *(*)(uint64_t &, uint64_t &)>(dlsym(handle, "UDE_LIBRARY_MAIN"));

    assert(f != NULL && "can't find the UDE_LIBRARY_MAIN symbol"); // NOLINT
    uint64_t major;
    uint64_t minor;
    auto *lib = f(major, minor);

    if (UDE_VERSION_HEX(major, minor) < UDE_MIN_REQUIRED) {
      return Status::failure(true, ("Don't meet the minimum version library requirement." +
                                    std::string("The minimum required version is " + std::to_string(UDE_MIN_REQUIRED)))
                                       .c_str());
    }
    this->lib = lib;
    return Status::success();
  }

  // handle release by dispatcher
  ~Module() {
    if (handle != nullptr) {
      dlclose(handle);
    }
  }

  UDE_NODISCARD const UdeLibrary *accessLib() const { return lib; }

  UDE_NODISCARD const std::string &getPath() const { return path; }

  UDE_NODISCARD dl_handle getHandle() const { return handle; }

private:
  std::string path{};
  UdeLibrary *lib = nullptr;
  dl_handle handle = nullptr;
};

} // namespace ude
