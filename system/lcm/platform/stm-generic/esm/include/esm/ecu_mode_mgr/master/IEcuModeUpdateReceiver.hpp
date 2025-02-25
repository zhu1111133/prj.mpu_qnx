#ifndef ESM_INCLUDE_ESM_IECU_MODE_UPDATE_RECEIVER_HPP
#define ESM_INCLUDE_ESM_IECU_MODE_UPDATE_RECEIVER_HPP

namespace stm
{
namespace ecu
{

class IEcuModeUpdateReceiver
{
public:
    /// @brief used to notify ecu modes updated
    virtual void EcuModesUpdated() = 0;

    virtual ~IEcuModeUpdateReceiver() noexcept = default;
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_IECU_MODE_UPDATE_RECEIVER_HPP
