#pragma once

#include "hbtl/Dispatch/Signature.h"
#include "hbtl/Dispatch/Variable.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"

#include <cstddef>
#include <iosfwd>
#include <type_traits>
#include <utility>
#include <vector>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {
  enum BackendType : size_t;
  } // namespace dispatch
  namespace dispatch {

  class Kernel;
  class Plan;

  class HBTL_EXPORTED Task {
  public:
    Task() = delete;

    /// launch the task. if verbose is true then dump the task info
    LogicalResult launch(bool verbose = false);

    friend Plan;

    HBTL_NODISCARD const Kernel &getKernel() const { return *kernel; }
    HBTL_NODISCARD std::vector<Variable> &getArguments() { return args; }
    HBTL_NODISCARD const std::vector<Variable> &getArguments() const { return args; }

  protected:
    Task(Kernel *kernel, std::vector<Variable> &args) : kernel(kernel), args(args) {}

    Kernel *kernel;
    std::vector<Variable> &args; // reference from Plan
  };

  class HBTL_EXPORTED Plan {
  public:
    Plan() = delete;

    template <typename... ArgTypes>
    Plan(const char *name, LogicalResult (*impl)(ArgTypes...), size_t outNum, std::decay_t<ArgTypes>... args)
        : sig(Signature(name, impl, outNum)), args({Variable(std::forward<std::decay_t<ArgTypes>>(args))...}) {}

    template <typename FuncType>
    Plan(const char *name, FuncType &&impl, std::vector<Variable> args, size_t outNum)
        : sig(Signature(name, impl, outNum)), args(std::move(args)) {}

    Plan(Signature &sig, std::vector<Variable> &args) : sig(sig), args(std::move(args)) {}

    HBTL_NODISCARD FailureOr<Task> createTask(BackendType type, bool enableFallback);

    HBTL_NODISCARD const std::vector<Variable> &getArguments() const { return args; }
    HBTL_NODISCARD const Signature &getSignature() const { return sig; };

  private:
    Signature sig;
    std::vector<Variable> args;
  };

  HBTL_EXPORTED std::ostream &operator<<(std::ostream &os, const Task &task);

  } // namespace dispatch
}
HBTL_NAMESPACE_END
