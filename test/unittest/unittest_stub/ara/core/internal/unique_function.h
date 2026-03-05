//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file     unique_function.h
/// @brief    unique_function class supports a move-only version of std::function
//================================================================================

#ifndef ARA_CORE_INTERNAL_UNIQUE_FUNCTION_H_
#define ARA_CORE_INTERNAL_UNIQUE_FUNCTION_H_

#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

namespace ara {
namespace core {
namespace internal {

/// @brief Rebind Alloc to value_type T
/// @tparam Alloc Allocator type
/// @tparam T New value type
template <typename Alloc, typename T>
using Rebind = typename std::allocator_traits<Alloc>::template rebind_alloc<T>;

/// @brief Forward declaration of function wrapper
/// @tparam Signature Signature of wrapped function
template <typename Signature>
class AllocatorAwareFunction;

/// @brief Type-erasing function wrapper which takes custom allocator
/// @tparam Ret Return type of wrapped function
/// @tparam ...Args Argument types of wrapped function
template <typename Ret, typename... Args>
class AllocatorAwareFunction<Ret(Args...)> final {
   public:
    AllocatorAwareFunction() = default;
    AllocatorAwareFunction(const AllocatorAwareFunction&) = delete;
    AllocatorAwareFunction(AllocatorAwareFunction&&) = delete;
    AllocatorAwareFunction& operator=(const AllocatorAwareFunction&) = delete;
    AllocatorAwareFunction& operator=(AllocatorAwareFunction&&) = delete;

    ~AllocatorAwareFunction() = default;

    /// @brief Stores a callable using alloc
    /// @tparam Callable Type of callable
    /// @tparam Alloc Allocator type
    /// @param callable Callable to store
    /// @param alloc Allocator providing the storage
    template <typename Callable, typename Alloc,
              typename = std::enable_if_t<!std::is_same<std::decay_t<Callable>, AllocatorAwareFunction>::value>>
    void StoreFunction(Callable&& callable, const Alloc& alloc) {
        // Shared pointer because unique_ptr does not support custom allocators
        callable_ptr_ =
            std::allocate_shared<CallableWrapper<std::decay_t<Callable>>>(alloc, std::forward<Callable>(callable));
    }

    Ret operator()(Args... args) const {
        if (callable_ptr_ != nullptr) {
            return callable_ptr_->Call(std::forward<Args>(args)...);
        }
        Abort("[core-types][internal::AllocatorAwareFunction][FATAL] operator() - continuation was invoked before being initialized");
    }

    explicit operator bool() const {
        return callable_ptr_ != nullptr;
    }


   private:
    /// @brief Wrapper used to erase type of callable
    class ICallableWrapper {
       public:
        virtual ~ICallableWrapper() {
        }
        virtual Ret Call(Args... args) = 0;

       protected:
        ICallableWrapper() = default;
        ICallableWrapper(const ICallableWrapper&) = delete;
        ICallableWrapper(ICallableWrapper&&) = default;
        ICallableWrapper& operator=(const ICallableWrapper&) = delete;
        ICallableWrapper& operator=(ICallableWrapper&&) = default;
    };

    template <typename Callable>
    class CallableWrapper : public ICallableWrapper {
       public:
        Callable callable_;

        explicit CallableWrapper(Callable&& c) : ICallableWrapper{}, callable_(std::move(c)) {
        }

        Ret Call(Args... args) override {
            return callable_(std::forward<Args>(args)...);
        }
    };

    std::shared_ptr<ICallableWrapper> callable_ptr_{nullptr};
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_UNIQUE_FUNCTION_H_
