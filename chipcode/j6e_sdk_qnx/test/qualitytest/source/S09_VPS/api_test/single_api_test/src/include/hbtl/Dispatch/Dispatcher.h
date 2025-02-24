#pragma once

#include "hbtl/ADT/ArrayRef.h" // IWYU pragma: keep
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"
#include <memory>
#include <string>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {

  namespace detail {
  class DispatcherImpl;
  } // namespace detail

  class Kernel;

  /// process dependent
  class HBTL_EXPORTED Dispatcher {
  public:
    ~Dispatcher() = default;

    static Dispatcher *singleton();

    LogicalResult insert(Kernel *kernel);
    FailureOr<ArrayRef<Kernel *>> find(const std::string &sig);
    FailureOr<ArrayRef<Kernel *>> find(const std::string &ns, const std::string &sig);

    void dump() const;

  private:
    Dispatcher();
    std::unique_ptr<detail::DispatcherImpl> impl;
  };

  } // namespace dispatch
}
HBTL_NAMESPACE_END
