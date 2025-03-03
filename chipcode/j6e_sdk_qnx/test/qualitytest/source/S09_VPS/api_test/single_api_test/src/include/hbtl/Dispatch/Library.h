#pragma once

#include "hbtl/Dispatch/Kernel.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"

#include <cstddef>
#include <memory>
#include <vector>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {
  enum BackendType : size_t;
  } // namespace dispatch

  namespace dispatch {

  namespace detail {
  class HbtlLibraryInit;
  } // namespace detail

  class HBTL_EXPORTED Library {
  public:
    friend detail::HbtlLibraryInit;
    Library(const Library &) = delete;
    Library &operator=(const Library &) = delete;
    Library(Library &&) = default;
    Library &operator=(Library &&) = default;

    template <typename... ArgTypes>
    Library &def(const char *name, LogicalResult (*impl)(ArgTypes...), size_t numOutputs = 0) {
      return _def(new KernelImpl<ArgTypes...>(name, impl, backend, numOutputs, this));
    }

    template <typename... ArgTypes>
    Library &def(const char *name, LogicalResult (*impl)(ArgTypes...),
                 LogicalResult (*infer)(typename TypeMapper<ArgTypes>::type...), size_t numOutputs) {
      return _def(new KernelImpl<ArgTypes...>(name, impl, infer, backend, numOutputs, this));
    }

    HBTL_NODISCARD const std::vector<std::unique_ptr<Kernel>> &getKernels() const { return kernelsKeepAlive; };

  protected:
    Library(BackendType backend, const char *ns, const char *file, size_t line)
        : backend(backend), ns(ns), file(file), line(line) {}

    Library &_def(Kernel *kernel);

  public:
    BackendType backend;
    const char *ns;
    const char *file;
    size_t line;

  private:
    std::vector<std::unique_ptr<Kernel>> kernelsKeepAlive;
  };

  namespace detail {

  class HbtlLibraryInit {
  public:
    HbtlLibraryInit(void (*fn)(Library &), BackendType type, const char *ns, const char *file, size_t line) noexcept
        : lib(type, ns, file, line) {
      fn(lib);
    }
    Library lib;
  };

  } // namespace detail

#define HBTL_LIBRARY(ns, m, backend)                                                                                   \
  static void HBTL_LIBRARY_init_##ns(hbtl::dispatch::Library &m);                                                      \
  static const hbtl::dispatch::detail::HbtlLibraryInit HBTL_LIBRARY_static_init_##ns(&HBTL_LIBRARY_init_##ns, backend, \
                                                                                     #ns, __FILE__, __LINE__);         \
  void HBTL_LIBRARY_init_##ns(hbtl::dispatch::Library &m)

  } // namespace dispatch

  typedef void *libraryHandle;

  HBTL_EXPORTED libraryHandle hbtlLoadLibrary(const char *name); // WRONG IMPL DO NOT USE

  HBTL_EXPORTED void hbtlUnloadLibrary(libraryHandle handle); // WRONG IMPL DO NOT USE
}
HBTL_NAMESPACE_END
