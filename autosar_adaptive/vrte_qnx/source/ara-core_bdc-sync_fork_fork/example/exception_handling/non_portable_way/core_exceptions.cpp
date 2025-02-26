// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// @copyright (c) [2023] by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include <cstdarg>

#include "../include/internal/constants.h"
#include "../include/exception_mem_pool.h"
#include "../include/exception_types.h"

namespace std {

/* Not thrown by any standard library components */
// [[noreturn]] void __throw_logic_error(const char *buf) {
//     throw ara::core::LogicError(ara::core::exceptiontag, buf);
// }

/* Not thrown by any standard library components. However, can be thrown by boost math */
// [[noreturn]] void __throw_domain_error(const char *buf) {
//     throw ara::core::DomainError(ara::core::exceptiontag, buf);
// }

[[noreturn]] void __throw_invalid_argument(const char *buf) {
    throw ara::core::InvalidArgument(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_length_error(const char *buf) {
    throw ara::core::LengthError(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_out_of_range(const char *buf) {
    throw ara::core::OutOfRange(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_out_of_range_fmt(char const *fmt, ...) {
    va_list ap;
    char buf[ara::core::internal::MAX_MESSAGE_SZ];
    std::memset(buf, 0, sizeof(buf));

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    throw ara::core::OutOfRange(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_runtime_error(const char *buf) {
    throw ara::core::RuntimeError(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_range_error(const char *buf) {
    throw ara::core::RangeError(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_overflow_error(const char *buf) {
    throw ara::core::OverflowError(ara::core::exceptiontag, buf);
}

/* Not thrown by any standard library components. However, can be thrown by boost math */
// [[noreturn]] void __throw_underflow_error(const char *buf) {
//     throw ara::core::UnderflowError(ara::core::exceptiontag, buf);
// }

[[noreturn]] void __throw_ios_failure(const char *buf) {
    throw ara::core::IOSBaseFailure(ara::core::exceptiontag, buf);
}

[[noreturn]] void __throw_ios_failure(const char *buf, int code) {
    (void)code;
    throw ara::core::IOSBaseFailure(ara::core::exceptiontag, buf);
}
}  // namespace std

extern "C" void *__cxa_allocate_exception(size_t thrown_size) noexcept {
    thrown_size += ara::core::internal::refcounted_exception_size;
    auto ret = ara::core::g_exception_pool.allocate(thrown_size);
    std::memset(ret, 0, ara::core::internal::refcounted_exception_size);

    return static_cast<void *>(static_cast<std::uint8_t *>(ret) + ara::core::internal::refcounted_exception_size);
}

extern "C" void __cxa_free_exception(void *thrown_object) noexcept {
    std::uint8_t *ptr = static_cast<std::uint8_t *>(thrown_object) - ara::core::internal::refcounted_exception_size;
    ara::core::g_exception_pool.deallocate(ptr);
}

extern "C" void *__cxa_allocate_dependent_exception() noexcept {
    void *ret = ara::core::g_exception_pool.allocate(ara::core::internal::exception_size);
    std::memset(ret, 0, ara::core::internal::exception_size);
    return ret;
}

extern "C" void __cxa_free_dependent_exception(void *dependent_exception) noexcept {
    ara::core::g_exception_pool.deallocate(dependent_exception);
}

namespace ara {
namespace core {

std::size_t get_exception_pool_used_segments() {
    return ara::core::g_exception_pool.used_segments();
}
}  // namespace core
}  // namespace ara
