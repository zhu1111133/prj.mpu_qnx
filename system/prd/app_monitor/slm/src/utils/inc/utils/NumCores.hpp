#ifndef UTILS_NUMCORES_HPP_INCLUDED
#define UTILS_NUMCORES_HPP_INCLUDED
#include <stdint.h>
#ifdef __QNX__
#include <sys/syspage.h>
#else
#include <sys/unistd.h>
#endif

namespace prd
{
namespace utils
{

class NumCores
{
public:
    static constexpr uint32_t MAX = 32U;

    NumCores() : n_cores_(MAX)
    {
#ifdef __QNX__
        int64_t value = static_cast<int64_t>(_syspage_ptr->num_cpu);
#else
        int64_t value = sysconf(_SC_NPROCESSORS_ONLN);
        if (value < 0) {
            value = static_cast<int64_t>(MAX);
        }
#endif // __QNX__

        if (value < 1) {
            value = 1;
        }

        if (value > static_cast<int64_t>(MAX)) {
            value = static_cast<int64_t>(MAX);
        }

        n_cores_ = static_cast<uint32_t>(value);
    }

    uint32_t to_mask() const
    {
        return static_cast<uint32_t>((static_cast<uint64_t>(1U) << n_cores_) - 1U);
    }

    bool validate_mask(uint32_t const mask) const
    {
        uint32_t const cores_as_mask = this->to_mask();
        if ((mask & cores_as_mask) != mask) {
            return false;
        }

        if (mask == 0U) {
            return false;
        }
        return true;
    }

private:
    uint32_t n_cores_;
};

} // namespace utils
} // namespace prd
#endif
