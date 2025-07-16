#ifndef ARA_CORE_ABORT_H_
#define ARA_CORE_ABORT_H_

namespace ara
{
namespace core
{
[[noreturn]] static inline void Abort(char const*) noexcept
{
    std::abort();
}
} // namespace core
} // namespace ara

#endif
