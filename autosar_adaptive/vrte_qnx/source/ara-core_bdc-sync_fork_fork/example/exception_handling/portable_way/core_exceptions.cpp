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

#include "../include/exception_mem_pool.h"
#include "../include/internal/constants.h"

namespace std {
#ifdef __QNX__
__libcpp_refstring::__libcpp_refstring(char const *msg) {
    char buf[ara::core::internal::MAX_MESSAGE_SZ];
    static const char kStrTruncatedMessage[] = "... <<Message truncated, too long>>";
    std::size_t str_truncated_msg_length = strlen(kStrTruncatedMessage) + 1U;
    std::size_t max_msg_len = sizeof(buf) - str_truncated_msg_length;

    std::size_t len{sizeof(buf) - 1UL};
    if (strlen(msg) > max_msg_len) {
        (void)std::memcpy(buf, msg, max_msg_len);
        (void)std::memcpy(buf + max_msg_len, kStrTruncatedMessage, str_truncated_msg_length - 1UL);
    } else {
        len = strlen(msg);
        std::memcpy(buf, msg, len);
    }

    buf[len] = '\0';

    __imp_ = const_cast<const char *>(reinterpret_cast<char *>(ara::core::g_exception_pool.allocate(len)));
    std::memcpy(static_cast<void *>(const_cast<char *>(__imp_)), buf, len);
}
__libcpp_refstring::~__libcpp_refstring() {
    ara::core::g_exception_pool.deallocate(static_cast<void *>(const_cast<char *>(__imp_)));
}

logic_error::logic_error(const char *msg) : __imp_(msg) {
}
runtime_error::runtime_error(const char *msg) : __imp_(msg) {
}
#else
__cow_string::__cow_string(const char *msg, size_t) {
    char buf[ara::core::internal::MAX_MESSAGE_SZ];
    static const char kStrTruncatedMessage[] = "... <<Message truncated, too long>>";
    std::size_t str_truncated_msg_length = strlen(kStrTruncatedMessage) + 1U;
    std::size_t max_msg_len = sizeof(buf) - str_truncated_msg_length;

    std::size_t len{sizeof(buf) - 1UL};
    if (strlen(msg) > max_msg_len) {
        (void)std::memcpy(buf, msg, max_msg_len);
        (void)std::memcpy(buf + max_msg_len, kStrTruncatedMessage, str_truncated_msg_length - 1UL);
    } else {
        len = strlen(msg);
        std::memcpy(buf, msg, len);
    }

    buf[len] = '\0';

    _M_p = reinterpret_cast<char *>(ara::core::g_exception_pool.allocate(len));
    std::memcpy(static_cast<void *>(const_cast<char *>(_M_p)), buf, len);
}
__cow_string::~__cow_string() {
    ara::core::g_exception_pool.deallocate(static_cast<void *>(const_cast<char *>(_M_p)));
}
logic_error::logic_error(const char *msg) : _M_msg(msg, strlen(msg)) {
}
runtime_error::runtime_error(const char *msg) : _M_msg(msg, strlen(msg)) {
}
#endif

logic_error::~logic_error() {
}
runtime_error::~runtime_error() {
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
}
}
