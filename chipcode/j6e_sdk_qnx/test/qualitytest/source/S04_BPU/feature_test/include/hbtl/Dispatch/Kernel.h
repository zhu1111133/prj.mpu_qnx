#pragma once

#include "hbtl/ADT/STLExtras.h"
#include "hbtl/Core/Tensor.h"      // IWYU pragma: keep
#include "hbtl/Core/TensorType.h"  // IWYU pragma: keep
#include "hbtl/Dispatch/Backend.h" // IWYU pragma: keep
#include "hbtl/Dispatch/Signature.h"
#include "hbtl/Dispatch/Variable.h" // IWYU pragma: keep
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"
#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {
  enum BackendType : size_t; // IWYU pragma: keep
  }                          // namespace dispatch
  namespace dispatch {

  class Library; // IWYU pragma: keep

  class HBTL_EXPORTED Kernel {
  public:
    Kernel(const Signature &sig, void *impl, void *infer, BackendType type, Library *lib)
        : sig(sig), impl(impl), infer(infer), type(type), lib(lib) {}
    virtual ~Kernel() = default;

    /// an implementation-specific infer function that takes arguments in pack.
    virtual LogicalResult inferPackedInternal(std::vector<Variable *> &args) = 0;

    /// an implementation-specific invoke function that takes arguments in pack.
    virtual LogicalResult invokePackedInternal(std::vector<Variable *> &args) = 0;

    LogicalResult invokePacked(std::vector<Variable> &args);
    LogicalResult invokePacked(std::vector<Variable> &outs, const std::vector<Variable> &ins);
    FailureOr<std::vector<Variable>> eagerInvokePacked(std::vector<Variable> &ins);

    LogicalResult inferPacked(std::vector<Variable> &args);
    LogicalResult inferPacked(std::vector<Variable> &outs, const std::vector<Variable> &ins);
    FailureOr<std::vector<Variable>> eagerInferPacked(std::vector<Variable> &ins);

    HBTL_NODISCARD const Signature &getSignature() const { return sig; };

    HBTL_NODISCARD BackendType getType() const { return type; }

    // NOTE:
    // LLVM code standard: Provide a Virtual Method Anchor for Classes in Headers
    // This prevent vtable symbol existing in all files that uses this header
    //
    // This also work around some strange bugs in static lib in ARM build (See MR2061)
    virtual void anchor();

    HBTL_NODISCARD Library *getLibrary() const { return this->lib; }

  protected:
    Signature sig;
    void *impl;  // impl function ptr
    void *infer; // infer function ptr
    BackendType type;
    Library *lib;
  };

  template <class ArgType, class... ArgTypes> struct UnpackArguments {
    auto operator()(Variable **args) {
      auto targ = std::forward_as_tuple(args[0]->getRef<ArgType>());
      return std::tuple_cat(targ, UnpackArguments<ArgTypes...>()(++args));
    }
  };

  template <class ArgType> struct UnpackArguments<ArgType> {
    auto operator()(Variable **args) {
      auto targ = std::forward_as_tuple(args[0]->getRef<ArgType>());
      return targ;
    }
  };

  template <typename T> struct TypeMapper {
    using type = T;
  };

  // Specialization for mapping "Tensor" to "TensorType"
  template <> struct TypeMapper<Tensor> {
    using type = TensorType;
  };
  template <> struct TypeMapper<const Tensor> {
    using type = const TensorType;
  };
  template <> struct TypeMapper<const Tensor &> {
    using type = const TensorType &;
  };
  template <> struct TypeMapper<Tensor &> {
    using type = TensorType &;
  };

  template <typename... ArgTypes> class KernelImpl : public Kernel {
  public:
    KernelImpl(const char *name, LogicalResult (*impl)(ArgTypes...),
               LogicalResult (*infer)(typename TypeMapper<ArgTypes>::type...), BackendType type, int64_t numOutputs = 0,
               Library *lib = nullptr)
        : Kernel(Signature(name, impl, numOutputs), reinterpret_cast<void *>(impl), reinterpret_cast<void *>(infer),
                 type, lib) {
      static_assert(std::is_same<LogicalResult, LogicalResult>::value, "kernel must return LogicalResult");
    };

    KernelImpl(const char *name, LogicalResult (*impl)(ArgTypes...), BackendType type, int64_t numOutputs = 0,
               Library *lib = nullptr)
        : Kernel(Signature(name, impl, numOutputs), reinterpret_cast<void *>(impl), nullptr, type, lib) {
      static_assert(std::is_same<LogicalResult, LogicalResult>::value, "kernel must return LogicalResult");
    };

    LogicalResult invokePackedInternal(std::vector<Variable *> &args) override {
      constexpr size_t numArgs = sizeof...(ArgTypes);
      if (args.size() != numArgs) {
        return LogicalResult::failure(true, "number of arguments is not " + std::to_string(numArgs));
      }
      auto unpacked = UnpackArguments<ArgTypes...>()(args.data());
      return std::move(apply_tuple(*reinterpret_cast<LogicalResult (*)(ArgTypes...)>(impl), unpacked));
    }

    LogicalResult inferPackedInternal(std::vector<Variable *> &args) override {
      if (infer == nullptr) {
        return LogicalResult::failure(true, "infer impl is not provided");
      }
      constexpr size_t numArgs = sizeof...(ArgTypes);
      if (args.size() != numArgs) {
        return LogicalResult::failure(true, "number of arguments is not " + std::to_string(numArgs));
      }
      auto unpacked = UnpackArguments<typename TypeMapper<ArgTypes>::type...>()(args.data());
      return std::move(
          apply_tuple(*reinterpret_cast<LogicalResult (*)(typename TypeMapper<ArgTypes>::type...)>(infer), unpacked));
    }
  };

#if HBTL_CPP17_OR_GREATER
  // deduction guide for kernel
  template <typename... T>
  KernelImpl(const char *name, LogicalResult (*impl)(T...), LogicalResult (*infer)(typename TypeMapper<T>::type...),
             BackendType type, int64_t numOutputs, Library *lib = nullptr) -> KernelImpl<T...>;
#endif

  HBTL_EXPORTED std::ostream &operator<<(std::ostream &os, const Kernel &kernel);

  } // namespace dispatch
}
HBTL_NAMESPACE_END
