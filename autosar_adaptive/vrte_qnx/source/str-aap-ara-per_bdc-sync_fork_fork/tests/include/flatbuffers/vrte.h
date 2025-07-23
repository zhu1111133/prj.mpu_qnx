#ifndef TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_VRTE_H
#define TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_VRTE_H

#include <cstdint>

namespace flatbuffers
{
namespace vrte
{

/// @brief Base class for functional cluster info to be used via CRTP to generate
///        derived classes.
/// @note  This is the closest we can get to an abstract base class when our
///        functions are static constexpr.
template <typename T>
class FcBase
{
public:
    /// @brief Major version of functional cluster.
    static constexpr std::int32_t
    versionMajor() noexcept
    {
        return T::_versionMajor();
    }

    /// @brief Minor version of functional cluster.
    static constexpr std::int32_t
    versionMinor() noexcept
    {
        return T::_versionMinor();
    }

    /// @brief Name of functional cluster (identical to derived type's name).
    static constexpr const char *
    name() noexcept
    {
        return T::_name();
    }
};

}  // namespace vrte
}  // namespace flatbuffers

#endif  // TESTS_FLATC_FLATBUFFERS_FLATBUFFERS_VRTE_H
