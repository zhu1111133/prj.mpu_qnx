#ifndef ARA_RUNTIME_HPP_INCLUDED
#define ARA_RUNTIME_HPP_INCLUDED

#include <string>

namespace ara
{
class Runtime
{
public:
    // forward declaration for runtime factories
    /// @note don't use them from whitin the ara component, since the factories are defined in a different component and
    /// would result in cyclic link dependencies
    static inline __attribute__((always_inline)) Runtime& GetInstance(const std::string& = "dummy")
    {
        Runtime* tmp = nullptr;
        return *tmp;
    }
    static inline __attribute__((always_inline)) Runtime& GetInstance(int, const char**)
    {
        Runtime* tmp = nullptr;
        return *tmp;
    }
};

} // namespace ara

#endif
