#ifndef UTILS_ISECURITYPOLICY_HPP_INCLUDED
#define UTILS_ISECURITYPOLICY_HPP_INCLUDED

namespace prd
{
namespace utils
{
class ISecurityPolicy
{
public:
    virtual ~ISecurityPolicy() noexcept = default;

    virtual bool get_qnx_secpol(const char *secpolname, uint32_t &type_id) = 0;
};

} /* namespace utils */
} /* namespace prd */
#endif
