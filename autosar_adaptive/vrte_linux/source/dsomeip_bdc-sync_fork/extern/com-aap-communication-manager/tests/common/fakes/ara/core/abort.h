#ifndef ARA_CORE_ABORT_H_
#define ARA_CORE_ABORT_H_

#include <iostream>

namespace ara
{
namespace core
{
inline namespace fake
{
[[noreturn]] static inline void Abort(char const* text) noexcept
{
    std::cerr << "ara::core abort message: " << text << std::endl;
    std::abort();
}

} // namespace fake
} // namespace core
} // namespace ara

#endif
