#ifndef SRC_LCM_CLIENT_INC_ILCM_SOC_RESET_HPP_
#define SRC_LCM_CLIENT_INC_ILCM_SOC_RESET_HPP_

#include <string>

namespace prd
{

namespace lcm
{

class ILcmSocReset
{
public:
    ILcmSocReset() = default;
    virtual ~ILcmSocReset() noexcept = default;
    virtual void do_socreset(const std::string &name) = 0;
};

}  // namespace lcm
}  // namespace prd

#endif /* SRC_LCM_CLIENT_INC_ILCM_SOC_RESET_HPP_ */
